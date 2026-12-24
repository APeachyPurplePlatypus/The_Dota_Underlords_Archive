use std::collections::{HashMap, HashSet};

use iced_x86::{
    Decoder, DecoderOptions, FlowControl, Formatter, Instruction, IntelFormatter, Mnemonic, OpKind,
    Register,
};
use serde::Serialize;

use crate::coff::JumpTableEntry;

#[derive(Clone, Debug, Serialize)]
pub struct CompareResult {
    #[serde(rename = "match")]
    pub match_ok: bool,
    pub insn: usize,
    pub offset_s: Option<u64>,
    pub shipped: Option<String>,
    pub obj: Option<String>,
    pub first_byte: Option<usize>,
    pub n_s: usize,
    pub n_o: usize,
}

pub struct DecodedInsn {
    pub ip: u64,
    pub len: usize,
    pub text: String,
}

pub fn decode_with_text(code: &[u8], base_ip: u64) -> Vec<DecodedInsn> {
    let mut dec = Decoder::with_ip(64, code, base_ip, DecoderOptions::NONE);
    let mut fmt = IntelFormatter::new();
    fmt.options_mut().set_hex_prefix("0x");
    fmt.options_mut().set_hex_suffix("");
    fmt.options_mut().set_uppercase_hex(false);
    let mut out = Vec::new();
    let mut insn = Instruction::default();
    let mut text = String::new();
    while dec.can_decode() {
        dec.decode_out(&mut insn);
        text.clear();
        fmt.format(&insn, &mut text);
        out.push(DecodedInsn {
            ip: insn.ip(),
            len: insn.len(),
            text: text.clone(),
        });
    }
    out
}

fn decode_spans(code: &[u8], base_ip: u64) -> Vec<(u64, usize)> {
    let mut dec = Decoder::with_ip(64, code, base_ip, DecoderOptions::NONE);
    let mut insn = Instruction::default();
    let mut out = Vec::with_capacity(code.len() / 3 + 4);
    while dec.can_decode() {
        dec.decode_out(&mut insn);
        out.push((insn.ip(), insn.len()));
    }
    out
}

fn fmt_single(bytes: &[u8], ip: u64) -> String {
    let mut dec = Decoder::with_ip(64, bytes, ip, DecoderOptions::NONE);
    let mut fmt = IntelFormatter::new();
    fmt.options_mut().set_hex_prefix("0x");
    fmt.options_mut().set_hex_suffix("");
    fmt.options_mut().set_uppercase_hex(false);
    let mut insn = Instruction::default();
    dec.decode_out(&mut insn);
    let mut text = String::new();
    fmt.format(&insn, &mut text);
    format!("{}  {text}", hex_encode(bytes))
}

pub fn hex_encode(bytes: &[u8]) -> String {
    let mut s = String::with_capacity(bytes.len() * 2);
    for b in bytes {
        use std::fmt::Write;
        let _ = write!(&mut s, "{b:02x}");
    }
    s
}

/// Fast byte-identical comparison with relocation wildcarding.
/// Used by both `verify` and parallel `scan-obj`.
pub fn compare(shipped: &[u8], obj_code: &[u8], obj_relocs: &[usize]) -> CompareResult {
    let spans_s = decode_spans(shipped, 0x1000);
    let spans_o = decode_spans(obj_code, 0x2000);
    let n_s = spans_s.len();
    let n_o = spans_o.len();

    let mut off_s = 0usize;
    let mut off_o = 0usize;
    for n in 0..n_s.min(n_o) {
        let (ip_s, len_a) = spans_s[n];
        let (_ip_o, len_b) = spans_o[n];
        let ba = &shipped[off_s..off_s + len_a];
        let raw_b = &obj_code[off_o..off_o + len_b];

        let mut bb_stack = [0u8; 16];
        let bb = &mut bb_stack[..len_b];
        bb.copy_from_slice(raw_b);

        for &roff in obj_relocs {
            if roff >= off_o && roff < off_o + len_b {
                let start = roff - off_o;
                if start + 4 <= len_b {
                    if len_a == len_b && start + 4 <= len_a {
                        bb[start..start + 4].copy_from_slice(&ba[start..start + 4]);
                    } else {
                        bb[start..start + 4].fill(0);
                    }
                }
            }
        }

        if bb != ba {
            let idx = bb.iter().zip(ba.iter()).position(|(x, y)| x != y).unwrap_or(0);
            return CompareResult {
                match_ok: false,
                insn: n,
                offset_s: Some(ip_s - 0x1000),
                shipped: Some(fmt_single(ba, ip_s)),
                obj: Some(fmt_single(raw_b, 0x2000 + off_o as u64)),
                first_byte: Some(idx),
                n_s,
                n_o,
            };
        }

        off_s += len_a;
        off_o += len_b;
    }

    if n_s != n_o {
        let extra = if n_s.min(n_o) < n_o {
            let (_ip_o, len_b) = spans_o[n_s.min(n_o)];
            let pos = spans_o[..n_s.min(n_o)].iter().map(|s| s.1).sum::<usize>();
            fmt_single(&obj_code[pos..pos + len_b], 0x2000 + pos as u64)
        } else {
            "(end)".to_string()
        };
        return CompareResult {
            match_ok: false,
            insn: n_s.min(n_o),
            offset_s: None,
            shipped: Some("(end of shipped function)".to_string()),
            obj: Some(extra),
            first_byte: Some(0),
            n_s,
            n_o,
        };
    }

    CompareResult {
        match_ok: true,
        insn: n_s,
        offset_s: None,
        shipped: None,
        obj: None,
        first_byte: None,
        n_s,
        n_o,
    }
}

/// Byte-identical comparison that also verifies inline `.text` switch jump tables
/// (`IMAGE_REL_AMD64_ADDR32NB` entries) and trailing byte-index tables exactly.
pub fn compare_with_jtab(
    shipped: &[u8],
    shipped_rva: u32,
    obj_code: &[u8],
    obj_relocs: &[usize],
    jtab: &[JumpTableEntry],
) -> CompareResult {
    if jtab.is_empty() || shipped.len() != obj_code.len() {
        return compare(shipped, obj_code, obj_relocs);
    }
    let code_end = jtab[0].offset;
    if code_end > shipped.len() {
        return compare(shipped, obj_code, obj_relocs);
    }

    let code_res = compare(&shipped[..code_end], &obj_code[..code_end], obj_relocs);
    if !code_res.match_ok {
        return code_res;
    }

    let mut pos = code_end;
    let mut j_idx = 0usize;
    while pos < shipped.len() {
        if j_idx < jtab.len() && jtab[j_idx].offset == pos {
            let entry = jtab[j_idx];
            j_idx += 1;
            if pos + 4 > shipped.len() {
                return CompareResult {
                    match_ok: false,
                    insn: code_res.n_s,
                    offset_s: Some(pos as u64),
                    shipped: Some(format!("truncated jtab at +0x{pos:x}")),
                    obj: Some(format!("jtab target +0x{:x}", entry.target_offset)),
                    first_byte: Some(0),
                    n_s: code_res.n_s,
                    n_o: code_res.n_o,
                };
            }
            let ship_rva_entry = u32::from_le_bytes([
                shipped[pos],
                shipped[pos + 1],
                shipped[pos + 2],
                shipped[pos + 3],
            ]);
            let exp_rva = shipped_rva.wrapping_add(entry.target_offset as u32);
            if ship_rva_entry != exp_rva {
                return CompareResult {
                    match_ok: false,
                    insn: code_res.n_s,
                    offset_s: Some(pos as u64),
                    shipped: Some(format!(
                        "jtab[+0x{pos:x}] = 0x{ship_rva_entry:08x} (rel +0x{:x})",
                        ship_rva_entry.wrapping_sub(shipped_rva)
                    )),
                    obj: Some(format!(
                        "jtab[+0x{pos:x}] = 0x{exp_rva:08x} (rel +0x{:x})",
                        entry.target_offset
                    )),
                    first_byte: Some(0),
                    n_s: code_res.n_s,
                    n_o: code_res.n_o,
                };
            }
            pos += 4;
        } else {
            if shipped[pos] != obj_code[pos] {
                return CompareResult {
                    match_ok: false,
                    insn: code_res.n_s,
                    offset_s: Some(pos as u64),
                    shipped: Some(format!("tail[+0x{pos:x}] = 0x{:02x}", shipped[pos])),
                    obj: Some(format!("tail[+0x{pos:x}] = 0x{:02x}", obj_code[pos])),
                    first_byte: Some(0),
                    n_s: code_res.n_s,
                    n_o: code_res.n_o,
                };
            }
            pos += 1;
        }
    }

    if j_idx != jtab.len() {
        return CompareResult {
            match_ok: false,
            insn: code_res.n_s,
            offset_s: Some(jtab[j_idx].offset as u64),
            shipped: Some("unmatched jtab entry".to_string()),
            obj: Some(format!("jtab[+0x{:x}]", jtab[j_idx].offset)),
            first_byte: Some(0),
            n_s: code_res.n_s,
            n_o: code_res.n_o,
        };
    }

    code_res
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum PeRelocKind {
    RipDisp,
    ExtBranch,
    TlsSecRel,
    ImageBaseRva,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct PeReloc {
    pub offset: usize,
    pub kind: PeRelocKind,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct RvaFixup {
    pub offset: usize,
    pub rel_rva: u32,
}

#[derive(Clone, Debug)]
pub struct PeFuncRelocs {
    pub relocs: Vec<PeReloc>,
    pub rva_fixups: Vec<RvaFixup>,
    pub jtab: Vec<JumpTableEntry>,
    pub cmp_len: usize,
}

/// Strictly detect `IMAGE_REL_AMD64_SECREL` TLS static-guard operand byte offsets within a
/// single basic block: ONLY `mov reg, gs:[0x58]` -> `mov slot, [reg + idx*8]` ->
///   - direct `mem [slot + reg_imm32]` or `mem [slot + disp32]`, OR
///   - 2-instruction `add slot, reg_imm32` / `add reg_imm32, slot` / `lea ptr, [slot + reg_imm32]`
///     feeding a proven memory dereference `[ptr]`.
///
/// Ordinary `mov r32, imm32` instructions outside a proven `gs:[0x58]` TLS guard are NEVER returned.
pub fn find_tls_secrel_offsets(code: &[u8], base_ip: u64) -> HashSet<usize> {
    let mut out: HashSet<usize> = HashSet::new();
    let mut dec = Decoder::with_ip(64, code, base_ip, DecoderOptions::NONE);
    let mut insn = Instruction::default();
    let mut insn_idx: usize = 0;
    let mut tls_array: Option<(Register, usize)> = None;
    let mut tls_slot: Option<(Register, usize)> = None;
    let mut tls_ptr: Option<(Register, usize, usize)> = None; // (ptr_reg, imm_off, seen_idx)
    let mut tls_imm32_cands: HashMap<Register, (usize, usize)> = HashMap::new();

    while dec.can_decode() {
        dec.decode_out(&mut insn);
        let insn_off = (insn.ip() - base_ip) as usize;
        let co = dec.get_constant_offsets(&insn);

        // Expire stale TLS-guard tracking windows.
        if let Some((_, seen)) = tls_array {
            if insn_idx.saturating_sub(seen) > 16 {
                tls_array = None;
            }
        }
        if let Some((_, seen)) = tls_slot {
            if insn_idx.saturating_sub(seen) > 12 {
                tls_slot = None;
            }
        }
        if let Some((_, _, seen)) = tls_ptr {
            if insn_idx.saturating_sub(seen) > 12 {
                tls_ptr = None;
            }
        }
        tls_imm32_cands.retain(|_, &mut (_, seen)| insn_idx.saturating_sub(seen) <= 16);

        let mut set_array_reg: Option<Register> = None;
        let mut set_slot_reg: Option<Register> = None;
        let mut set_ptr_reg: Option<Register> = None;
        let mut set_imm_reg: Option<Register> = None;

        // Detect dereference of a proven 2-insn TLS pointer (`add slot, imm` / `lea ptr, [slot+imm]`).
        let has_mem_op = (0..insn.op_count()).any(|i| insn.op_kind(i) == OpKind::Memory);
        if let Some((ptr_reg, imm_off, _)) = tls_ptr {
            if has_mem_op
                && insn.mnemonic() != Mnemonic::Lea
                && !insn.is_ip_rel_memory_operand()
                && insn.memory_base() == ptr_reg
                && insn.memory_index() == Register::None
                && insn.memory_displacement64() == 0
            {
                out.insert(imm_off);
                tls_ptr = None;
            }
        }

        // Detect TLS static-guard SECREL consumption on active `tls_slot`.
        if let Some((slot_reg, _)) = tls_slot {
            if insn.mnemonic() == Mnemonic::Add
                && insn.op0_kind() == OpKind::Register
                && insn.op1_kind() == OpKind::Register
            {
                let r0 = insn.op0_register().full_register();
                let r1 = insn.op1_register().full_register();
                if r0 == slot_reg {
                    if let Some((imm_off, _)) = tls_imm32_cands.remove(&r1) {
                        tls_ptr = Some((r0, imm_off, insn_idx));
                        set_ptr_reg = Some(r0);
                    }
                } else if r1 == slot_reg {
                    if let Some((imm_off, _)) = tls_imm32_cands.remove(&r0) {
                        tls_ptr = Some((r0, imm_off, insn_idx));
                        set_ptr_reg = Some(r0);
                    }
                }
            } else if has_mem_op && !insn.is_ip_rel_memory_operand() {
                if insn.memory_index() != Register::None
                    && insn.memory_index_scale() == 1
                    && insn.memory_displacement64() == 0
                {
                    let other = if insn.memory_base() == slot_reg {
                        Some(insn.memory_index())
                    } else if insn.memory_index() == slot_reg {
                        Some(insn.memory_base())
                    } else {
                        None
                    };
                    if let Some(oreg) = other {
                        if let Some((imm_off, _)) = tls_imm32_cands.remove(&oreg.full_register()) {
                            if insn.mnemonic() == Mnemonic::Lea && insn.op0_kind() == OpKind::Register {
                                let dst = insn.op0_register().full_register();
                                tls_ptr = Some((dst, imm_off, insn_idx));
                                set_ptr_reg = Some(dst);
                            } else {
                                out.insert(imm_off);
                            }
                        }
                    }
                } else if insn.mnemonic() != Mnemonic::Lea
                    && insn.memory_base() == slot_reg
                    && insn.memory_index() == Register::None
                    && co.has_displacement()
                    && co.displacement_size() == 4
                {
                    out.insert(insn_off + co.displacement_offset());
                }
            }
        }

        // Step A: `mov reg, gs:[0x58]` (Windows x64 ThreadLocalStoragePointer).
        if insn.mnemonic() == Mnemonic::Mov
            && insn.segment_prefix() == Register::GS
            && insn.op0_kind() == OpKind::Register
            && insn.op1_kind() == OpKind::Memory
            && insn.memory_base() == Register::None
            && insn.memory_index() == Register::None
            && insn.memory_displacement64() == 0x58
        {
            let dst = insn.op0_register().full_register();
            tls_array = Some((dst, insn_idx));
            tls_slot = None;
            tls_imm32_cands.remove(&dst);
            set_array_reg = Some(dst);
        }
        // Step B: `mov slot_reg, [tls_array + tls_index*8]`.
        else if let Some((arr_reg, _)) = tls_array {
            if insn.mnemonic() == Mnemonic::Mov
                && insn.op0_kind() == OpKind::Register
                && insn.op1_kind() == OpKind::Memory
                && !insn.is_ip_rel_memory_operand()
                && insn.memory_base() == arr_reg
                && insn.memory_index() != Register::None
                && insn.memory_index_scale() == 8
                && insn.memory_displacement64() == 0
            {
                let dst = insn.op0_register().full_register();
                tls_slot = Some((dst, insn_idx));
                set_slot_reg = Some(dst);
            }
        }

        // Candidate SECREL immediate load within the current basic block: `mov r32, imm32`.
        // Emitted ONLY if later consumed on a verified `gs:[0x58]` `tls_slot`!
        if insn.mnemonic() == Mnemonic::Mov
            && insn.op0_kind() == OpKind::Register
            && matches!(insn.op1_kind(), OpKind::Immediate32 | OpKind::Immediate32to64)
            && co.has_immediate()
            && co.immediate_size() == 4
        {
            let dst = insn.op0_register().full_register();
            tls_imm32_cands.insert(dst, (insn_off + co.immediate_offset(), insn_idx));
            set_imm_reg = Some(dst);
        }

        // Invalidate tracked registers on control-flow boundaries or overwrites.
        if insn.flow_control() != FlowControl::Next {
            tls_array = None;
            tls_slot = None;
            tls_ptr = None;
            tls_imm32_cands.clear();
        } else if insn.op0_kind() == OpKind::Register
            && !matches!(insn.mnemonic(), Mnemonic::Cmp | Mnemonic::Test)
        {
            let wreg = insn.op0_register().full_register();
            if set_array_reg != Some(wreg) {
                if matches!(tls_array, Some((r, _)) if r == wreg) {
                    tls_array = None;
                }
            }
            if set_slot_reg != Some(wreg) {
                if matches!(tls_slot, Some((r, _)) if r == wreg) {
                    tls_slot = None;
                }
            }
            if set_ptr_reg != Some(wreg) {
                if matches!(tls_ptr, Some((r, _, _)) if r == wreg) {
                    tls_ptr = None;
                }
            }
            if set_imm_reg != Some(wreg) {
                tls_imm32_cands.remove(&wreg);
            }
        }

        insn_idx += 1;
    }
    out
}

const VOLATILE_GP_MASK: u16 =
    (1 << 0) | (1 << 1) | (1 << 2) | (1 << 8) | (1 << 9) | (1 << 10) | (1 << 11);

fn gp_reg_idx(r: Register) -> Option<u8> {
    match r.full_register() {
        Register::RAX => Some(0),
        Register::RCX => Some(1),
        Register::RDX => Some(2),
        Register::RBX => Some(3),
        Register::RSP => Some(4),
        Register::RBP => Some(5),
        Register::RSI => Some(6),
        Register::RDI => Some(7),
        Register::R8 => Some(8),
        Register::R9 => Some(9),
        Register::R10 => Some(10),
        Register::R11 => Some(11),
        Register::R12 => Some(12),
        Register::R13 => Some(13),
        Register::R14 => Some(14),
        Register::R15 => Some(15),
        _ => None,
    }
}

fn step_ib_mask(mask: u16, insn: &Instruction) -> u16 {
    if insn.mnemonic() == Mnemonic::Lea
        && insn.is_ip_rel_memory_operand()
        && insn.op0_kind() == OpKind::Register
    {
        if let Some(d) = gp_reg_idx(insn.op0_register()) {
            return if insn.ip_rel_memory_address() == 0 {
                mask | (1u16 << d)
            } else {
                mask & !(1u16 << d)
            };
        }
    }
    if insn.mnemonic() == Mnemonic::Mov
        && insn.op0_kind() == OpKind::Register
        && insn.op1_kind() == OpKind::Register
        && insn.op0_register().size() == 8
        && insn.op1_register().size() == 8
    {
        if let (Some(d), Some(s)) = (
            gp_reg_idx(insn.op0_register()),
            gp_reg_idx(insn.op1_register()),
        ) {
            return if ((mask >> s) & 1) != 0 {
                mask | (1u16 << d)
            } else {
                mask & !(1u16 << d)
            };
        }
    }
    if matches!(
        insn.flow_control(),
        FlowControl::Call | FlowControl::IndirectCall
    ) {
        return mask & !VOLATILE_GP_MASK;
    }
    let mut out = mask;
    match insn.mnemonic() {
        Mnemonic::Cmp | Mnemonic::Test | Mnemonic::Bt => {}
        Mnemonic::Xchg => {
            if insn.op0_kind() == OpKind::Register {
                if let Some(r) = gp_reg_idx(insn.op0_register()) {
                    out &= !(1u16 << r);
                }
            }
            if insn.op1_kind() == OpKind::Register {
                if let Some(r) = gp_reg_idx(insn.op1_register()) {
                    out &= !(1u16 << r);
                }
            }
        }
        Mnemonic::Cbw | Mnemonic::Cwde | Mnemonic::Cdqe => out &= !(1u16 << 0),
        Mnemonic::Cwd | Mnemonic::Cdq | Mnemonic::Cqo => out &= !(1u16 << 2),
        Mnemonic::Mul | Mnemonic::Div | Mnemonic::Idiv => out &= !((1u16 << 0) | (1u16 << 2)),
        Mnemonic::Imul if insn.op_count() == 1 => out &= !((1u16 << 0) | (1u16 << 2)),
        Mnemonic::Cmpxchg | Mnemonic::Cmpxchg8b | Mnemonic::Cmpxchg16b => {
            out &= !((1u16 << 0) | (1u16 << 2));
            if insn.op0_kind() == OpKind::Register {
                if let Some(r) = gp_reg_idx(insn.op0_register()) {
                    out &= !(1u16 << r);
                }
            }
        }
        Mnemonic::Cpuid => out &= !((1u16 << 0) | (1u16 << 1) | (1u16 << 2) | (1u16 << 3)),
        Mnemonic::Rdtsc | Mnemonic::Rdtscp => out &= !((1u16 << 0) | (1u16 << 1) | (1u16 << 2)),
        Mnemonic::Movsb
        | Mnemonic::Movsw
        | Mnemonic::Movsd
        | Mnemonic::Movsq
        | Mnemonic::Stosb
        | Mnemonic::Stosw
        | Mnemonic::Stosd
        | Mnemonic::Stosq
        | Mnemonic::Scasb
        | Mnemonic::Scasw
        | Mnemonic::Scasd
        | Mnemonic::Scasq
        | Mnemonic::Cmpsb
        | Mnemonic::Cmpsw
        | Mnemonic::Cmpsd
        | Mnemonic::Cmpsq
        | Mnemonic::Lodsb
        | Mnemonic::Lodsw
        | Mnemonic::Lodsd
        | Mnemonic::Lodsq => {
            out &= !((1u16 << 0) | (1u16 << 1) | (1u16 << 6) | (1u16 << 7));
        }
        _ => {
            if insn.op0_kind() == OpKind::Register {
                if let Some(r) = gp_reg_idx(insn.op0_register()) {
                    out &= !(1u16 << r);
                }
            }
        }
    }
    out
}

/// Forward CFG MUST-analysis computing the bitmask of GP registers guaranteed to hold
/// `__ImageBase` (`0` RVA) on ALL paths entering each instruction in `[func_start..code_end_rva)`.
fn compute_cfg_must_ib(
    insns: &[(usize, Instruction, usize)],
    func_start: u32,
    rva_fixups: &[RvaFixup],
    jtab: &[JumpTableEntry],
) -> Vec<u16> {
    let n = insns.len();
    if n == 0 {
        return Vec::new();
    }
    let mut off_to_idx: HashMap<usize, usize> = HashMap::with_capacity(n);
    for (i, &(off, _, _)) in insns.iter().enumerate() {
        off_to_idx.insert(off, i);
    }

    let jtab_offs: HashSet<usize> = jtab.iter().map(|j| j.offset).collect();
    let mut jt_starts: Vec<usize> = rva_fixups
        .iter()
        .map(|f| f.rel_rva as usize)
        .filter(|rel| jtab_offs.contains(rel))
        .collect();
    jt_starts.sort_unstable();
    jt_starts.dedup();

    let mut jt_by_start: HashMap<usize, Vec<usize>> = HashMap::new();
    let mut all_jtab_tgts_set: HashSet<usize> = HashSet::new();
    for (idx_s, &st) in jt_starts.iter().enumerate() {
        let nxt = jt_starts.get(idx_s + 1).copied().unwrap_or(usize::MAX);
        let mut tgts: Vec<usize> = jtab
            .iter()
            .filter(|j| j.offset >= st && j.offset < nxt)
            .filter_map(|j| off_to_idx.get(&j.target_offset).copied())
            .collect();
        tgts.sort_unstable();
        tgts.dedup();
        for &t in &tgts {
            all_jtab_tgts_set.insert(t);
        }
        jt_by_start.insert(st, tgts);
    }
    let mut all_jtab_tgts: Vec<usize> = all_jtab_tgts_set.into_iter().collect();
    all_jtab_tgts.sort_unstable();

    let mut ind_targets: HashMap<usize, Vec<usize>> = HashMap::new();
    for (i, &(_, insn, _)) in insns.iter().enumerate() {
        if insn.flow_control() == FlowControl::IndirectBranch {
            let mut found: Option<&Vec<usize>> = None;
            for back in 1..=12usize {
                if i < back {
                    break;
                }
                let (poff, pinsn, _) = insns[i - back];
                if pinsn.flow_control() != FlowControl::Next {
                    break;
                }
                let pend = poff + pinsn.len();
                for f in rva_fixups {
                    if f.offset >= poff && f.offset < pend {
                        if let Some(tgts) = jt_by_start.get(&(f.rel_rva as usize)) {
                            found = Some(tgts);
                            break;
                        }
                    }
                }
                if found.is_some() {
                    break;
                }
            }
            ind_targets.insert(
                i,
                found.cloned().unwrap_or_else(|| all_jtab_tgts.clone()),
            );
        }
    }

    let mut leaders_set: HashSet<usize> = HashSet::new();
    leaders_set.insert(0);
    for (i, &(_, insn, _)) in insns.iter().enumerate() {
        match insn.flow_control() {
            FlowControl::UnconditionalBranch | FlowControl::ConditionalBranch => {
                if matches!(
                    insn.op0_kind(),
                    OpKind::NearBranch64 | OpKind::NearBranch32 | OpKind::NearBranch16
                ) {
                    let tgt = insn.near_branch_target();
                    if tgt >= func_start as u64 {
                        let toff = (tgt - func_start as u64) as usize;
                        if let Some(&ti) = off_to_idx.get(&toff) {
                            leaders_set.insert(ti);
                        }
                    }
                }
                if i + 1 < n {
                    leaders_set.insert(i + 1);
                }
            }
            FlowControl::Return | FlowControl::IndirectBranch => {
                if i + 1 < n {
                    leaders_set.insert(i + 1);
                }
            }
            _ => {}
        }
    }
    for &ti in &all_jtab_tgts {
        leaders_set.insert(ti);
    }

    let mut leaders: Vec<usize> = leaders_set.into_iter().collect();
    leaders.sort_unstable();
    let nb = leaders.len();
    let mut blk_of: HashMap<usize, usize> = HashMap::with_capacity(nb);
    let mut blocks: Vec<(usize, usize)> = Vec::with_capacity(nb);
    for (bi, &s) in leaders.iter().enumerate() {
        let e = leaders.get(bi + 1).copied().unwrap_or(n);
        blk_of.insert(s, bi);
        blocks.push((s, e));
    }

    let mut preds: Vec<Vec<usize>> = vec![Vec::new(); nb];
    let mut add_edge = |u: usize, v: usize| {
        if !preds[v].contains(&u) {
            preds[v].push(u);
        }
    };
    for (bi, &(_s, e)) in blocks.iter().enumerate() {
        let (_, last, _) = insns[e - 1];
        match last.flow_control() {
            FlowControl::Return => {}
            FlowControl::UnconditionalBranch => {
                if matches!(
                    last.op0_kind(),
                    OpKind::NearBranch64 | OpKind::NearBranch32 | OpKind::NearBranch16
                ) {
                    let tgt = last.near_branch_target();
                    if tgt >= func_start as u64 {
                        let toff = (tgt - func_start as u64) as usize;
                        if let Some(&ti) = off_to_idx.get(&toff) {
                            if let Some(&tb) = blk_of.get(&ti) {
                                add_edge(bi, tb);
                            }
                        }
                    }
                }
            }
            FlowControl::ConditionalBranch => {
                if matches!(
                    last.op0_kind(),
                    OpKind::NearBranch64 | OpKind::NearBranch32 | OpKind::NearBranch16
                ) {
                    let tgt = last.near_branch_target();
                    if tgt >= func_start as u64 {
                        let toff = (tgt - func_start as u64) as usize;
                        if let Some(&ti) = off_to_idx.get(&toff) {
                            if let Some(&tb) = blk_of.get(&ti) {
                                add_edge(bi, tb);
                            }
                        }
                    }
                }
                if bi + 1 < nb {
                    add_edge(bi, bi + 1);
                }
            }
            FlowControl::IndirectBranch => {
                if let Some(tgts) = ind_targets.get(&(e - 1)) {
                    for &ti in tgts {
                        if let Some(&tb) = blk_of.get(&ti) {
                            add_edge(bi, tb);
                        }
                    }
                }
            }
            _ => {
                if bi + 1 < nb {
                    add_edge(bi, bi + 1);
                }
            }
        }
    }

    let mut in_m: Vec<Option<u16>> = vec![None; nb];
    let mut out_m: Vec<Option<u16>> = vec![None; nb];
    in_m[0] = Some(0);
    for _ in 0..64 {
        let mut changed = false;
        for (bi, &(s, e)) in blocks.iter().enumerate() {
            if bi > 0 {
                let mut acc: Option<u16> = None;
                for &p in &preds[bi] {
                    if let Some(pv) = out_m[p] {
                        acc = Some(match acc {
                            None => pv,
                            Some(cur) => cur & pv,
                        });
                    }
                }
                if let Some(nm) = acc {
                    if in_m[bi] != Some(nm) {
                        in_m[bi] = Some(nm);
                        changed = true;
                    }
                }
            }
            let Some(mut m) = in_m[bi] else {
                continue;
            };
            for &(_, ref insn, _) in &insns[s..e] {
                m = step_ib_mask(m, insn);
            }
            if out_m[bi] != Some(m) {
                out_m[bi] = Some(m);
                changed = true;
            }
        }
        if !changed {
            break;
        }
    }

    let mut insn_in = vec![0u16; n];
    for (bi, &(s, e)) in blocks.iter().enumerate() {
        let mut m = in_m[bi].unwrap_or(0);
        for i in s..e {
            insn_in[i] = m;
            m = step_ib_mask(m, &insns[i].1);
        }
    }
    insn_in
}

/// Strictly compute exact relocation byte offsets and optional inline `.text` switch jump tables
/// for a linked x64 PE function spanning `[func_start..func_end)` (with optional tail up to
/// `tail_end` for jump tables emitted immediately after `.pdata`).
///
/// Soundness invariants:
/// - ONLY RIP-relative memory displacements (`insn.is_ip_rel_memory_operand()`, 4-byte disp),
///   external/inter-function `call rel32` / `jmp rel32` (target outside `[func_start..func_end)`,
///   4-byte imm), proven `gs:[0x58]` TLS `SECREL` guards, and CFG-MUST-proven `__ImageBase`-relative
///   `ADDR32NB` RVAs into mapped PE sections (`sec_ranges`, outside `[func_start..eff_tail_end)`)
///   are placed in `relocs`.
/// - Intra-function branches, stack offsets, struct field offsets, and immediate constants are
///   NEVER masked.
/// - Validated inline `.text` switch jump-table base displacements (`[ImageBase + idx*4 + jt_rva]`)
///   and trailing byte-index table displacements (`[ImageBase + idx + bt_rva]`) are placed in
///   `rva_fixups` and verified for exact relative RVA equality (`shipped_rva + rel_rva`).
#[allow(dead_code)]
pub fn analyze_pe_func(
    pe_bytes: &[u8],
    func_start: u32,
    func_end: u32,
    tail_end: u32,
) -> PeFuncRelocs {
    analyze_pe_func_with_sections(pe_bytes, func_start, func_end, tail_end, &[])
}

pub fn analyze_pe_func_with_sections(
    pe_bytes: &[u8],
    func_start: u32,
    func_end: u32,
    tail_end: u32,
    sec_ranges: &[(u32, u32)],
) -> PeFuncRelocs {
    let pdata_len = func_end.saturating_sub(func_start) as usize;
    let avail_len = pe_bytes.len().min(tail_end.saturating_sub(func_start) as usize);
    let pdata_len = pdata_len.min(avail_len);
    let eff_func_end = func_start.saturating_add(pdata_len as u32);
    let eff_tail_end = func_start.saturating_add(avail_len as u32);

    if pdata_len == 0 {
        return PeFuncRelocs {
            relocs: Vec::new(),
            rva_fixups: Vec::new(),
            jtab: Vec::new(),
            cmp_len: 0,
        };
    }

    // Pass 1: decode [func_start..eff_func_end) to locate __ImageBase registers, instruction
    // boundaries, and any candidate inline `.text` switch jump-table / byte-index-table refs.
    let mut insn_starts: Vec<u32> = Vec::with_capacity(pdata_len / 3 + 4);
    let mut image_base_regs: HashSet<Register> = HashSet::new();
    let mut reg_moves: Vec<(Register, Register)> = Vec::new();
    let mut cand_mem_refs: Vec<(usize, Register, Register, u32, u32, bool)> = Vec::new();

    {
        let mut dec = Decoder::with_ip(
            64,
            &pe_bytes[..pdata_len],
            func_start as u64,
            DecoderOptions::NONE,
        );
        let mut insn = Instruction::default();
        while dec.can_decode() {
            dec.decode_out(&mut insn);
            let ip = insn.ip() as u32;
            insn_starts.push(ip);
            let insn_off = (ip - func_start) as usize;
            let co = dec.get_constant_offsets(&insn);

            if insn.mnemonic() == Mnemonic::Lea
                && insn.is_ip_rel_memory_operand()
                && insn.ip_rel_memory_address() == 0
                && insn.op0_kind() == OpKind::Register
            {
                image_base_regs.insert(insn.op0_register());
            } else if insn.mnemonic() == Mnemonic::Mov
                && insn.op0_kind() == OpKind::Register
                && insn.op1_kind() == OpKind::Register
            {
                reg_moves.push((insn.op0_register(), insn.op1_register()));
            }

            if !insn.is_ip_rel_memory_operand()
                && co.has_displacement()
                && co.displacement_size() == 4
                && insn.memory_base() != Register::None
                && insn.memory_base() != Register::RSP
            {
                let disp = insn.memory_displacement32();
                if disp > func_start && disp < eff_tail_end {
                    let mem_idx = insn.memory_index();
                    let is_lea_base = insn.mnemonic() == Mnemonic::Lea
                        && mem_idx == Register::None;
                    let scale = if mem_idx != Register::None {
                        insn.memory_index_scale()
                    } else {
                        0
                    };
                    if scale == 4 || scale == 1 || is_lea_base {
                        cand_mem_refs.push((
                            insn_off + co.displacement_offset(),
                            insn.memory_base(),
                            mem_idx,
                            disp,
                            scale,
                            is_lea_base,
                        ));
                    }
                }
            }
        }
    }

    // Propagate direct register copies of __ImageBase (e.g. `lea rbx, [0]; mov r14, rbx`).
    if !image_base_regs.is_empty() {
        for _ in 0..3 {
            let mut changed = false;
            for &(dst, src) in &reg_moves {
                if image_base_regs.contains(&src) && image_base_regs.insert(dst) {
                    changed = true;
                }
            }
            if !changed {
                break;
            }
        }
    }

    // Validate candidate inline `.text` 32-bit RVA switch jump tables.
    // Note: for `scale == 1` byte-index tables, x86-64 SIB encoding may place `__ImageBase` in
    // either `base` (`[r13 + rax + disp]`) or `index` (`[rax + r13 + disp]`).
    let mut jt_starts: Vec<u32> = Vec::new();
    let mut cand_bt_rvas: HashSet<u32> = HashSet::new();
    for &(_disp_off, base, index, disp, scale, is_lea_base) in &cand_mem_refs {
        if (scale == 4 || is_lea_base) && image_base_regs.contains(&base) {
            if (disp & 3) == 0 && !jt_starts.contains(&disp) {
                jt_starts.push(disp);
            }
        } else if scale == 1
            && (image_base_regs.contains(&base) || image_base_regs.contains(&index))
        {
            cand_bt_rvas.insert(disp);
        }
    }
    jt_starts.sort_unstable();

    let mut confirmed_jt_rvas: HashSet<u32> = HashSet::new();
    let mut jtab: Vec<JumpTableEntry> = Vec::new();
    let mut max_jt_end: u32 = 0;

    for jt_rva in jt_starts {
        let valid_targets: HashSet<u32> = insn_starts
            .iter()
            .copied()
            .take_while(|&r| r < jt_rva)
            .collect();
        if valid_targets.is_empty() {
            continue;
        }
        let mut pos = jt_rva;
        let mut local_entries: Vec<JumpTableEntry> = Vec::new();
        while pos.saturating_add(4) <= eff_tail_end {
            let off = (pos - func_start) as usize;
            let val = u32::from_le_bytes([
                pe_bytes[off],
                pe_bytes[off + 1],
                pe_bytes[off + 2],
                pe_bytes[off + 3],
            ]);
            if !valid_targets.contains(&val) {
                break;
            }
            local_entries.push(JumpTableEntry {
                offset: off,
                target_offset: (val - func_start) as usize,
            });
            pos += 4;
        }
        // Accept >= 2 entries, OR a 1-entry jump table immediately followed by a referenced
        // `__ImageBase`-relative byte-index table (MSVC indirect switch mapping N cases -> 1 body).
        if local_entries.len() >= 2
            || (local_entries.len() == 1 && cand_bt_rvas.contains(&(jt_rva.saturating_add(4))))
        {
            confirmed_jt_rvas.insert(jt_rva);
            max_jt_end = max_jt_end.max(pos);
            jtab.extend(local_entries);
        }
    }

    jtab.sort_by_key(|e| e.offset);
    jtab.dedup_by_key(|e| e.offset);

    let code_end_rva = if let Some(first) = jtab.first() {
        (func_start + first.offset as u32).min(eff_func_end)
    } else {
        eff_func_end
    };
    let code_end_len = (code_end_rva - func_start) as usize;

    let mut rva_fixups: Vec<RvaFixup> = Vec::new();
    let mut has_post_bt = false;
    let mut max_bt_start: u32 = 0;

    if !jtab.is_empty() {
        for &(disp_off, base, index, disp, scale, is_lea_base) in &cand_mem_refs {
            if disp_off >= code_end_len {
                continue;
            }
            if (scale == 4 || is_lea_base)
                && image_base_regs.contains(&base)
                && confirmed_jt_rvas.contains(&disp)
            {
                rva_fixups.push(RvaFixup {
                    offset: disp_off,
                    rel_rva: disp - func_start,
                });
            } else if scale == 1
                && (image_base_regs.contains(&base) || image_base_regs.contains(&index))
                && disp >= code_end_rva
                && disp < eff_tail_end
            {
                rva_fixups.push(RvaFixup {
                    offset: disp_off,
                    rel_rva: disp - func_start,
                });
                if disp >= max_jt_end {
                    has_post_bt = true;
                    max_bt_start = max_bt_start.max(disp);
                }
            }
        }
        rva_fixups.sort_by_key(|f| f.offset);
        rva_fixups.dedup_by_key(|f| f.offset);
    }

    let cmp_len = if jtab.is_empty() || max_jt_end <= eff_func_end {
        pdata_len
    } else if !has_post_bt {
        (max_jt_end - func_start) as usize
    } else {
        // Trailing byte-index table lives after `.pdata`: trim trailing 0xCC padding.
        let mut end = avail_len;
        let min_end = ((max_bt_start - func_start) as usize + 1).min(avail_len);
        while end > min_end && pe_bytes[end - 1] == 0xCC {
            end -= 1;
        }
        end
    };

    // Pass 2: compute exact relocation offsets on code bytes `[func_start..code_end_rva)` ONLY.
    // Soundness:
    //   - `RipDisp`: 4-byte RIP-relative memory displacement (`is_ip_rel_memory_operand`).
    //   - `ExtBranch`: 4-byte external `call rel32` / `jmp rel32` outside `[func_start..eff_func_end)`.
    //   - `TlsSecRel`: 4-byte `IMAGE_REL_AMD64_SECREL` TLS epoch offset ONLY within a proven
    //     single-basic-block `gs:[0x58]` -> `[tls_array + idx*8]` -> `[tls_slot + r64/disp32]` sequence.
    let mut relocs: Vec<PeReloc> = Vec::new();
    let mut code_insns: Vec<(usize, Instruction, usize)> = Vec::new();
    let need_ib_cfg = !sec_ranges.is_empty() && !image_base_regs.is_empty();
    {
        let mut dec = Decoder::with_ip(
            64,
            &pe_bytes[..code_end_len],
            func_start as u64,
            DecoderOptions::NONE,
        );
        let mut insn = Instruction::default();
        while dec.can_decode() {
            dec.decode_out(&mut insn);
            let insn_off = (insn.ip() - func_start as u64) as usize;
            let co = dec.get_constant_offsets(&insn);
            if need_ib_cfg {
                let doff = if co.has_displacement() && co.displacement_size() == 4 {
                    co.displacement_offset()
                } else {
                    usize::MAX
                };
                code_insns.push((insn_off, insn, doff));
            }

            if insn.is_ip_rel_memory_operand()
                && co.has_displacement()
                && co.displacement_size() == 4
            {
                relocs.push(PeReloc {
                    offset: insn_off + co.displacement_offset(),
                    kind: PeRelocKind::RipDisp,
                });
            }

            if matches!(
                insn.flow_control(),
                FlowControl::Call | FlowControl::UnconditionalBranch
            ) && matches!(
                insn.op0_kind(),
                OpKind::NearBranch64 | OpKind::NearBranch32
            ) && co.has_immediate()
                && co.immediate_size() == 4
            {
                let tgt = insn.near_branch_target();
                if tgt < func_start as u64 || tgt >= eff_func_end as u64 {
                    relocs.push(PeReloc {
                        offset: insn_off + co.immediate_offset(),
                        kind: PeRelocKind::ExtBranch,
                    });
                }
            }
        }
    }
    if need_ib_cfg {
        let fixup_offs: HashSet<usize> = rva_fixups.iter().map(|f| f.offset).collect();
        let insn_in = compute_cfg_must_ib(&code_insns, func_start, &rva_fixups, &jtab);
        for (i, &(ioff, insn, doff)) in code_insns.iter().enumerate() {
            let m = insn_in[i];
            if m == 0 || doff == usize::MAX || insn.is_ip_rel_memory_operand() {
                continue;
            }
            let ro = ioff + doff;
            if fixup_offs.contains(&ro) {
                continue;
            }
            let base_is_ib = gp_reg_idx(insn.memory_base())
                .map(|r| ((m >> r) & 1) != 0)
                .unwrap_or(false);
            let idx_is_ib = insn.memory_index() != Register::None
                && insn.memory_index_scale() == 1
                && gp_reg_idx(insn.memory_index())
                    .map(|r| ((m >> r) & 1) != 0)
                    .unwrap_or(false);
            if !base_is_ib && !idx_is_ib {
                continue;
            }
            let disp_u = insn.memory_displacement32();
            if disp_u >= func_start && disp_u < eff_tail_end {
                continue;
            }
            if sec_ranges.iter().any(|&(lo, hi)| disp_u >= lo && disp_u < hi) {
                relocs.push(PeReloc {
                    offset: ro,
                    kind: PeRelocKind::ImageBaseRva,
                });
            }
        }
    }
    for tls_off in find_tls_secrel_offsets(&pe_bytes[..code_end_len], func_start as u64) {
        relocs.push(PeReloc {
            offset: tls_off,
            kind: PeRelocKind::TlsSecRel,
        });
    }

    relocs.sort_by_key(|r| r.offset);
    relocs.dedup_by_key(|r| r.offset);

    PeFuncRelocs {
        relocs,
        rva_fixups,
        jtab,
        cmp_len,
    }
}

fn compare_pe_code(
    shipped: &[u8],
    shipped_rva: u32,
    shipped_func_len: usize,
    built: &[u8],
    relocs: &[PeReloc],
    rva_fixups: &[RvaFixup],
) -> CompareResult {
    let spans_s = decode_spans(shipped, shipped_rva as u64);
    let spans_o = decode_spans(built, 0x2000);
    let n_s = spans_s.len();
    let n_o = spans_o.len();

    let mut off_s = 0usize;
    let mut off_o = 0usize;
    let mut r_idx = 0usize;
    let mut f_idx = 0usize;
    let shipped_func_end = shipped_rva.wrapping_add(shipped_func_len as u32);

    for n in 0..n_s.min(n_o) {
        let (ip_s, len_a) = spans_s[n];
        let (_ip_o, len_b) = spans_o[n];
        let ba = &shipped[off_s..off_s + len_a];
        let raw_b = &built[off_o..off_o + len_b];

        let mut bb_stack = [0u8; 16];
        let bb = &mut bb_stack[..len_b];
        bb.copy_from_slice(raw_b);

        while r_idx < relocs.len() && relocs[r_idx].offset < off_o {
            r_idx += 1;
        }
        let mut r_scan = r_idx;
        let mut ext_mismatch = false;
        while r_scan < relocs.len() && relocs[r_scan].offset < off_o + len_b {
            let rel = relocs[r_scan];
            r_scan += 1;
            let start = rel.offset - off_o;
            if start + 4 <= len_b {
                if len_a == len_b && start + 4 <= len_a {
                    if rel.kind == PeRelocKind::ExtBranch {
                        let ship_rel = i32::from_le_bytes([
                            ba[start],
                            ba[start + 1],
                            ba[start + 2],
                            ba[start + 3],
                        ]);
                        let ship_next = shipped_rva.wrapping_add((off_s + len_a) as u32);
                        let ship_tgt = ship_next.wrapping_add(ship_rel as u32);
                        if ship_tgt >= shipped_rva && ship_tgt < shipped_func_end {
                            ext_mismatch = true;
                            continue;
                        }
                    }
                    bb[start..start + 4].copy_from_slice(&ba[start..start + 4]);
                } else {
                    bb[start..start + 4].fill(0);
                }
            }
        }

        while f_idx < rva_fixups.len() && rva_fixups[f_idx].offset < off_o {
            f_idx += 1;
        }
        let mut f_scan = f_idx;
        while f_scan < rva_fixups.len() && rva_fixups[f_scan].offset < off_o + len_b {
            let fix = rva_fixups[f_scan];
            f_scan += 1;
            let start = fix.offset - off_o;
            if start + 4 <= len_b {
                let exp = shipped_rva.wrapping_add(fix.rel_rva).to_le_bytes();
                bb[start..start + 4].copy_from_slice(&exp);
            }
        }

        if ext_mismatch || bb != ba {
            let idx = if ext_mismatch {
                relocs[r_idx].offset.saturating_sub(off_o)
            } else {
                bb.iter().zip(ba.iter()).position(|(x, y)| x != y).unwrap_or(0)
            };
            return CompareResult {
                match_ok: false,
                insn: n,
                offset_s: Some(ip_s - shipped_rva as u64),
                shipped: Some(fmt_single(ba, ip_s)),
                obj: Some(fmt_single(raw_b, 0x2000 + off_o as u64)),
                first_byte: Some(idx),
                n_s,
                n_o,
            };
        }

        off_s += len_a;
        off_o += len_b;
    }

    if n_s != n_o {
        let extra = if n_s.min(n_o) < n_o {
            let (_ip_o, len_b) = spans_o[n_s.min(n_o)];
            let pos = spans_o[..n_s.min(n_o)].iter().map(|s| s.1).sum::<usize>();
            fmt_single(&built[pos..pos + len_b], 0x2000 + pos as u64)
        } else {
            "(end)".to_string()
        };
        return CompareResult {
            match_ok: false,
            insn: n_s.min(n_o),
            offset_s: None,
            shipped: Some("(end of shipped function)".to_string()),
            obj: Some(extra),
            first_byte: Some(0),
            n_s,
            n_o,
        };
    }

    CompareResult {
        match_ok: true,
        insn: n_s,
        offset_s: None,
        shipped: None,
        obj: None,
        first_byte: None,
        n_s,
        n_o,
    }
}

/// Strict byte-identical comparison for LTCG-linked PE functions, including exact inline `.text`
/// switch jump-table verification (`shipped_rva + target_off`) and trailing byte-index tables.
pub fn compare_pe(
    shipped: &[u8],
    shipped_rva: u32,
    shipped_func_len: usize,
    built: &[u8],
    info: &PeFuncRelocs,
) -> CompareResult {
    if info.jtab.is_empty() || shipped.len() != built.len() {
        return compare_pe_code(
            shipped,
            shipped_rva,
            shipped_func_len,
            built,
            &info.relocs,
            &info.rva_fixups,
        );
    }

    let code_end = info.jtab[0].offset;
    if code_end > shipped.len() {
        return compare_pe_code(
            shipped,
            shipped_rva,
            shipped_func_len,
            built,
            &info.relocs,
            &info.rva_fixups,
        );
    }

    let code_res = compare_pe_code(
        &shipped[..code_end],
        shipped_rva,
        shipped_func_len,
        &built[..code_end],
        &info.relocs,
        &info.rva_fixups,
    );
    if !code_res.match_ok {
        return code_res;
    }

    let mut pos = code_end;
    let mut j_idx = 0usize;
    while pos < shipped.len() {
        if j_idx < info.jtab.len() && info.jtab[j_idx].offset == pos {
            let entry = info.jtab[j_idx];
            j_idx += 1;
            if pos + 4 > shipped.len() {
                return CompareResult {
                    match_ok: false,
                    insn: code_res.n_s,
                    offset_s: Some(pos as u64),
                    shipped: Some(format!("truncated jtab at +0x{pos:x}")),
                    obj: Some(format!("jtab target +0x{:x}", entry.target_offset)),
                    first_byte: Some(0),
                    n_s: code_res.n_s,
                    n_o: code_res.n_o,
                };
            }
            let ship_rva_entry = u32::from_le_bytes([
                shipped[pos],
                shipped[pos + 1],
                shipped[pos + 2],
                shipped[pos + 3],
            ]);
            let exp_rva = shipped_rva.wrapping_add(entry.target_offset as u32);
            if ship_rva_entry != exp_rva {
                return CompareResult {
                    match_ok: false,
                    insn: code_res.n_s,
                    offset_s: Some(pos as u64),
                    shipped: Some(format!(
                        "jtab[+0x{pos:x}] = 0x{ship_rva_entry:08x} (rel +0x{:x})",
                        ship_rva_entry.wrapping_sub(shipped_rva)
                    )),
                    obj: Some(format!(
                        "jtab[+0x{pos:x}] = 0x{exp_rva:08x} (rel +0x{:x})",
                        entry.target_offset
                    )),
                    first_byte: Some(0),
                    n_s: code_res.n_s,
                    n_o: code_res.n_o,
                };
            }
            pos += 4;
        } else {
            if shipped[pos] != built[pos] {
                return CompareResult {
                    match_ok: false,
                    insn: code_res.n_s,
                    offset_s: Some(pos as u64),
                    shipped: Some(format!("tail[+0x{pos:x}] = 0x{:02x}", shipped[pos])),
                    obj: Some(format!("tail[+0x{pos:x}] = 0x{:02x}", built[pos])),
                    first_byte: Some(0),
                    n_s: code_res.n_s,
                    n_o: code_res.n_o,
                };
            }
            pos += 1;
        }
    }

    if j_idx != info.jtab.len() {
        return CompareResult {
            match_ok: false,
            insn: code_res.n_s,
            offset_s: Some(info.jtab[j_idx].offset as u64),
            shipped: Some("unmatched jtab entry".to_string()),
            obj: Some(format!("jtab[+0x{:x}]", info.jtab[j_idx].offset)),
            first_byte: Some(0),
            n_s: code_res.n_s,
            n_o: code_res.n_o,
        };
    }

    code_res
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn rip_disp_masked_but_trailing_imm_is_strict() {
        // cmp qword ptr [rip + 0x1000], 0  -> 48 83 3d 00 10 00 00 00
        // ret                              -> c3
        let built = [0x48, 0x83, 0x3d, 0x00, 0x10, 0x00, 0x00, 0x00, 0xc3];
        let info = analyze_pe_func(&built, 0x1000, 0x1009, 0x1009);
        assert_eq!(info.relocs, vec![PeReloc { offset: 3, kind: PeRelocKind::RipDisp }]);

        // Different RIP displacement, same immediate 0 -> match
        let shipped_ok = [0x48, 0x83, 0x3d, 0x78, 0x56, 0x34, 0x12, 0x00, 0xc3];
        assert!(compare_pe(&shipped_ok, 0xa0000, 9, &built, &info).match_ok);

        // Different immediate (1 instead of 0) -> MUST FAIL
        let shipped_bad = [0x48, 0x83, 0x3d, 0x78, 0x56, 0x34, 0x12, 0x01, 0xc3];
        assert!(!compare_pe(&shipped_bad, 0xa0000, 9, &built, &info).match_ok);
    }

    #[test]
    fn external_vs_internal_branches_and_non_rip_offsets() {
        // 0x1000: mov [rsp+8], rbx          -> 48 89 5c 24 08       (5 B)
        // 0x1005: mov rax, [rcx+0x20]       -> 48 8b 41 20          (4 B)
        // 0x1009: mov r9d, 0x11a            -> 41 b9 1a 01 00 00    (6 B)
        // 0x100f: jmp +0x05 (to 0x1019)     -> e9 05 00 00 00       (5 B, INTRA -> NOT masked!)
        // 0x1014: call +0x1000 (to 0x2019)  -> e8 00 10 00 00       (5 B, EXT -> masked!)
        // 0x1019: jmp +0x2000 (to 0x301e)   -> e9 00 20 00 00       (5 B, EXT tail -> masked!)
        let built = [
            0x48, 0x89, 0x5c, 0x24, 0x08,
            0x48, 0x8b, 0x41, 0x20,
            0x41, 0xb9, 0x1a, 0x01, 0x00, 0x00,
            0xe9, 0x05, 0x00, 0x00, 0x00,
            0xe8, 0x00, 0x10, 0x00, 0x00,
            0xe9, 0x00, 0x20, 0x00, 0x00,
        ];
        let n = built.len() as u32;
        let info = analyze_pe_func(&built, 0x1000, 0x1000 + n, 0x1000 + n);
        assert_eq!(
            info.relocs,
            vec![
                PeReloc { offset: 21, kind: PeRelocKind::ExtBranch },
                PeReloc { offset: 26, kind: PeRelocKind::ExtBranch },
            ]
        );

        // External call/jmp to other external RVAs -> match
        let mut shipped = built;
        shipped[21..25].copy_from_slice(&0x0000_4444u32.to_le_bytes());
        shipped[26..30].copy_from_slice(&0x0000_5555u32.to_le_bytes());
        assert!(compare_pe(&shipped, 0x50000, built.len(), &built, &info).match_ok);

        // Mutate stack offset [rsp+8] -> [rsp+0x10] -> MUST FAIL
        let mut bad_stack = shipped;
        bad_stack[4] = 0x10;
        assert!(!compare_pe(&bad_stack, 0x50000, built.len(), &built, &info).match_ok);

        // Mutate struct field offset [rcx+0x20] -> [rcx+0x28] -> MUST FAIL
        let mut bad_field = shipped;
        bad_field[8] = 0x28;
        assert!(!compare_pe(&bad_field, 0x50000, built.len(), &built, &info).match_ok);

        // Mutate immediate 0x11a -> 0x11b -> MUST FAIL
        let mut bad_imm = shipped;
        bad_imm[11] = 0x1b;
        assert!(!compare_pe(&bad_imm, 0x50000, built.len(), &built, &info).match_ok);

        // Mutate intra-function jmp rel32 -> MUST FAIL
        let mut bad_intra = shipped;
        bad_intra[16] = 0x04;
        assert!(!compare_pe(&bad_intra, 0x50000, built.len(), &built, &info).match_ok);

        // External jmp in built matched against an INTERNAL jmp in shipped -> MUST FAIL
        let mut bad_ext_to_int = shipped;
        // At off 25 (next_ip = 0x5001e), rel = -30 jumps to 0x50000 (inside function!)
        bad_ext_to_int[26..30].copy_from_slice(&(-30i32).to_le_bytes());
        assert!(!compare_pe(&bad_ext_to_int, 0x50000, built.len(), &built, &info).match_ok);
    }

    #[test]
    fn inline_switch_jtab_verified_by_exact_relative_rva() {
        // Built at func_start = 0x1000:
        // +0x00 (0x1000): lea rbx, [rip - 0x1007]  -> 48 8d 1d f9 ef ff ff   (7 B, target=0x0)
        // +0x07 (0x1007): mov ecx, [rbx+rax*4+0x1018] -> 8b 8c 83 18 10 00 00 (7 B)
        // +0x0e (0x100e): add rcx, rbx             -> 48 03 cb               (3 B)
        // +0x11 (0x1011): jmp rcx                  -> ff e1                  (2 B)
        // +0x13 (0x1013): xor eax, eax; ret        -> 33 c0 c3               (3 B)
        // +0x16 (0x1016): inc eax; ret             -> ff c0                  (2 B)
        // +0x18 (0x1018): jtab[0] = 0x1013, jtab[1] = 0x1016                 (8 B)
        let mut built = vec![
            0x48, 0x8d, 0x1d, 0xf9, 0xef, 0xff, 0xff,
            0x8b, 0x8c, 0x83, 0x18, 0x10, 0x00, 0x00,
            0x48, 0x03, 0xcb,
            0xff, 0xe1,
            0x33, 0xc0, 0xc3,
            0xff, 0xc0,
        ];
        built.extend_from_slice(&0x0000_1013u32.to_le_bytes());
        built.extend_from_slice(&0x0000_1016u32.to_le_bytes());
        let len = built.len() as u32;

        let info = analyze_pe_func(&built, 0x1000, 0x1000 + len, 0x1000 + len);
        assert_eq!(info.jtab.len(), 2);
        assert_eq!(info.jtab[0].offset, 0x18);
        assert_eq!(info.jtab[0].target_offset, 0x13);
        assert_eq!(info.jtab[1].target_offset, 0x16);
        assert_eq!(info.rva_fixups, vec![RvaFixup { offset: 10, rel_rva: 0x18 }]);
        assert_eq!(info.relocs, vec![PeReloc { offset: 3, kind: PeRelocKind::RipDisp }]);

        // Shift to shipped_rva = 0x200000
        let srva = 0x0021_43f0u32;
        let mut shipped = built.clone();
        // Update lea rbx, [0] disp32 = -(srva + 7)
        shipped[3..7].copy_from_slice(&(-(srva as i32 + 7)).to_le_bytes());
        // Update jtab disp32 = srva + 0x18
        shipped[10..14].copy_from_slice(&(srva + 0x18).to_le_bytes());
        // Update jtab entries
        shipped[0x18..0x1c].copy_from_slice(&(srva + 0x13).to_le_bytes());
        shipped[0x1c..0x20].copy_from_slice(&(srva + 0x16).to_le_bytes());
        assert!(compare_pe(&shipped, srva, shipped.len(), &built, &info).match_ok);

        // Wrong jtab disp32 -> MUST FAIL
        let mut bad_disp = shipped.clone();
        bad_disp[10..14].copy_from_slice(&(srva + 0x1c).to_le_bytes());
        assert!(!compare_pe(&bad_disp, srva, shipped.len(), &built, &info).match_ok);

        // Wrong jtab target entry -> MUST FAIL
        let mut bad_ent = shipped.clone();
        bad_ent[0x1c..0x20].copy_from_slice(&(srva + 0x13).to_le_bytes());
        assert!(!compare_pe(&bad_ent, srva, shipped.len(), &built, &info).match_ok);
    }

    #[test]
    fn tls_secrel_masked_only_in_gs58_guard_sequence() {
        // Form 1 (/d2OptimizeMagicStatics-):
        //   mov ecx, [rip+0x100]       -> 8b 0d 00 01 00 00         (6 B, off 0..6, RipDisp @ 2)
        //   mov rax, gs:[0x58]         -> 65 48 8b 04 25 58 00 00 00 (9 B, off 6..15)
        //   mov edx, 0x0               -> ba 00 00 00 00            (5 B, off 15..20, TlsSecRel @ 16)
        //   mov rax, [rax+rcx*8]       -> 48 8b 04 c8               (4 B, off 20..24)
        //   mov ecx, [rdx+rax]         -> 8b 0c 02                  (3 B, off 24..27)
        //   mov r9d, 0x42              -> 41 b9 42 00 00 00         (6 B, off 27..33, ordinary imm32!)
        //   ret                        -> c3                        (1 B, off 33..34)
        let built1 = [
            0x8b, 0x0d, 0x00, 0x01, 0x00, 0x00,
            0x65, 0x48, 0x8b, 0x04, 0x25, 0x58, 0x00, 0x00, 0x00,
            0xba, 0x00, 0x00, 0x00, 0x00,
            0x48, 0x8b, 0x04, 0xc8,
            0x8b, 0x0c, 0x02,
            0x41, 0xb9, 0x42, 0x00, 0x00, 0x00,
            0xc3,
        ];
        let n1 = built1.len() as u32;
        let info1 = analyze_pe_func(&built1, 0x1000, 0x1000 + n1, 0x1000 + n1);
        assert_eq!(
            info1.relocs,
            vec![
                PeReloc { offset: 2, kind: PeRelocKind::RipDisp },
                PeReloc { offset: 16, kind: PeRelocKind::TlsSecRel },
            ]
        );

        // Shipped with different _tls_index disp and TLS epoch 0x18 -> match
        let mut shipped1 = built1;
        shipped1[2..6].copy_from_slice(&0x0125_b4cau32.to_le_bytes());
        shipped1[16..20].copy_from_slice(&0x0000_0018u32.to_le_bytes());
        assert!(compare_pe(&shipped1, 0x12c0, built1.len(), &built1, &info1).match_ok);

        // Ordinary mov r9d, 0x42 mutated to 0x43 -> MUST FAIL!
        let mut bad_imm1 = shipped1;
        bad_imm1[29] = 0x43;
        assert!(!compare_pe(&bad_imm1, 0x12c0, built1.len(), &built1, &info1).match_ok);

        // Form 2 (direct [tls_slot + disp32]):
        //   mov rax, gs:[0x58]         -> 65 48 8b 04 25 58 00 00 00 (9 B, off 0..9)
        //   mov rax, [rax+rcx*8]       -> 48 8b 04 c8               (4 B, off 9..13)
        //   mov ecx, [rax+0x104]       -> 8b 88 04 01 00 00         (6 B, off 13..19, TlsSecRel @ 15)
        //   mov eax, [rbx+0x200]       -> 8b 83 00 02 00 00         (6 B, off 19..25, struct field!)
        //   ret                        -> c3                        (1 B, off 25..26)
        let built2 = [
            0x65, 0x48, 0x8b, 0x04, 0x25, 0x58, 0x00, 0x00, 0x00,
            0x48, 0x8b, 0x04, 0xc8,
            0x8b, 0x88, 0x04, 0x01, 0x00, 0x00,
            0x8b, 0x83, 0x00, 0x02, 0x00, 0x00,
            0xc3,
        ];
        let n2 = built2.len() as u32;
        let info2 = analyze_pe_func(&built2, 0x1000, 0x1000 + n2, 0x1000 + n2);
        assert_eq!(
            info2.relocs,
            vec![PeReloc { offset: 15, kind: PeRelocKind::TlsSecRel }]
        );

        let mut shipped2 = built2;
        shipped2[15..19].copy_from_slice(&0x0000_0380u32.to_le_bytes());
        assert!(compare_pe(&shipped2, 0x5000, built2.len(), &built2, &info2).match_ok);

        // Mutate ordinary struct field offset [rbx+0x200] -> [rbx+0x208] -> MUST FAIL!
        let mut bad_field2 = shipped2;
        bad_field2[21] = 0x08;
        assert!(!compare_pe(&bad_field2, 0x5000, built2.len(), &built2, &info2).match_ok);

        // Ordinary mov edx, imm32 + [rdx+rax] WITHOUT gs:[0x58] -> ZERO relocs, MUST FAIL on diff!
        let no_gs = [
            0xba, 0x18, 0x00, 0x00, 0x00,
            0x8b, 0x0c, 0x02,
            0xc3,
        ];
        let info_no_gs = analyze_pe_func(&no_gs, 0x1000, 0x1009, 0x1009);
        assert!(info_no_gs.relocs.is_empty());
        let mut no_gs_diff = no_gs;
        no_gs_diff[1] = 0x1c;
        assert!(!compare_pe(&no_gs_diff, 0x5000, no_gs.len(), &no_gs, &info_no_gs).match_ok);

        // Form 3 (/d2OptimizeMagicStatics- 2-insn `add rbx, rdx; mov eax, [rbx]`):
        //   mov rax, gs:[0x58]    -> 65 48 8b 04 25 58 00 00 00 (off 0..9)
        //   mov ecx, [rip+0x100]  -> 8b 0d 00 01 00 00          (off 9..15, RipDisp @ 11)
        //   mov edx, 0x0          -> ba 00 00 00 00             (off 15..20, TlsSecRel @ 16)
        //   mov rbx, [rax+rcx*8]  -> 48 8b 1c c8                (off 20..24)
        //   add rbx, rdx          -> 48 03 da                   (off 24..27)
        //   mov eax, [rbx]        -> 8b 03                      (off 27..29)
        //   ret                   -> c3                         (off 29..30)
        let built3 = [
            0x65, 0x48, 0x8b, 0x04, 0x25, 0x58, 0x00, 0x00, 0x00,
            0x8b, 0x0d, 0x00, 0x01, 0x00, 0x00,
            0xba, 0x00, 0x00, 0x00, 0x00,
            0x48, 0x8b, 0x1c, 0xc8,
            0x48, 0x03, 0xda,
            0x8b, 0x03,
            0xc3,
        ];
        let info3 = analyze_pe_func(&built3, 0x1000, 0x1000 + built3.len() as u32, 0x1000 + built3.len() as u32);
        assert_eq!(
            info3.relocs,
            vec![
                PeReloc { offset: 11, kind: PeRelocKind::RipDisp },
                PeReloc { offset: 16, kind: PeRelocKind::TlsSecRel },
            ]
        );

        // Form 4 (`add rdx, rbx; mov eax, [rdx]` and `lea r8, [rbx+rdx]; mov eax, [r8]`):
        let built4a = [
            0x65, 0x48, 0x8b, 0x04, 0x25, 0x58, 0x00, 0x00, 0x00,
            0xba, 0x00, 0x00, 0x00, 0x00,
            0x48, 0x8b, 0x1c, 0xc8,
            0x48, 0x03, 0xd3, // add rdx, rbx
            0x8b, 0x02,       // mov eax, [rdx]
            0xc3,
        ];
        assert!(find_tls_secrel_offsets(&built4a, 0x1000).contains(&10));

        let built4b = [
            0x65, 0x48, 0x8b, 0x04, 0x25, 0x58, 0x00, 0x00, 0x00,
            0xba, 0x00, 0x00, 0x00, 0x00,
            0x48, 0x8b, 0x1c, 0xc8,
            0x4c, 0x8d, 0x04, 0x13, // lea r8, [rbx+rdx]
            0x41, 0x8b, 0x00,       // mov eax, [r8]
            0xc3,
        ];
        assert!(find_tls_secrel_offsets(&built4b, 0x1000).contains(&10));

        // Negative: `add rbx, rdx; mov eax, [rbx]` WITHOUT gs:[0x58] -> MUST NOT detect TlsSecRel!
        let bad_add_nogs = [
            0xba, 0x18, 0x00, 0x00, 0x00,
            0x48, 0x03, 0xda,
            0x8b, 0x03,
            0xc3,
        ];
        assert!(find_tls_secrel_offsets(&bad_add_nogs, 0x1000).is_empty());

        // Negative: `add rbx, rdx` with gs:[0x58] where rbx is overwritten before deref -> MUST NOT detect!
        let bad_add_clob = [
            0x65, 0x48, 0x8b, 0x04, 0x25, 0x58, 0x00, 0x00, 0x00,
            0xba, 0x18, 0x00, 0x00, 0x00,
            0x48, 0x8b, 0x1c, 0xc8,
            0x48, 0x03, 0xda, // add rbx, rdx
            0x33, 0xdb,       // xor ebx, ebx (clobbers rbx!)
            0x8b, 0x03,       // mov eax, [rbx]
            0xc3,
        ];
        assert!(find_tls_secrel_offsets(&bad_add_clob, 0x1000).is_empty());
    }

    #[test]
    fn inline_switch_swapped_sib_bt_and_single_entry_jtab() {
        // Built at func_start = 0x1000:
        // +0x00 (0x1000): lea r13, [rip - 0x1007]                -> 4c 8d 2d f9 ef ff ff       (7 B)
        // +0x07 (0x1007): movzx eax, byte ptr [rax+r13+0x1028]   -> 42 0f b6 84 28 28 10 00 00 (9 B, disp @ 12)
        // +0x10 (0x1010): mov ecx, [r13+rax*4+0x1024]            -> 41 8b 8c 85 24 10 00 00    (8 B, disp @ 20)
        // +0x18 (0x1018): add rcx, r13                           -> 49 03 cd                   (3 B)
        // +0x1b (0x101b): jmp rcx                                -> ff e1                      (2 B)
        // +0x1d (0x101d): xor eax, eax; ret                      -> 33 c0 c3                   (3 B)
        // +0x20 (0x1020): int3 * 4                               -> cc cc cc cc                (4 B)
        // +0x24 (0x1024): jtab[0] = 0x101d (single entry!)       -> 4 B
        // +0x28 (0x1028): byte-index table [0, 0, 0, 0]          -> 4 B
        let mut built = vec![
            0x4c, 0x8d, 0x2d, 0xf9, 0xef, 0xff, 0xff,
            0x42, 0x0f, 0xb6, 0x84, 0x28, 0x28, 0x10, 0x00, 0x00,
            0x41, 0x8b, 0x8c, 0x85, 0x24, 0x10, 0x00, 0x00,
            0x49, 0x03, 0xcd,
            0xff, 0xe1,
            0x33, 0xc0, 0xc3,
            0xcc, 0xcc, 0xcc, 0xcc,
        ];
        built.extend_from_slice(&0x0000_101du32.to_le_bytes());
        built.extend_from_slice(&[0u8; 4]);
        let len = built.len() as u32;

        let info = analyze_pe_func(&built, 0x1000, 0x1000 + len, 0x1000 + len);
        assert_eq!(info.jtab.len(), 1);
        assert_eq!(info.jtab[0].offset, 0x24);
        assert_eq!(info.jtab[0].target_offset, 0x1d);
        assert_eq!(
            info.rva_fixups,
            vec![
                RvaFixup { offset: 12, rel_rva: 0x28 },
                RvaFixup { offset: 20, rel_rva: 0x24 },
            ]
        );

        let srva = 0x0007_4710u32;
        let mut shipped = built.clone();
        shipped[3..7].copy_from_slice(&(-(srva as i32 + 7)).to_le_bytes());
        shipped[12..16].copy_from_slice(&(srva + 0x28).to_le_bytes());
        shipped[20..24].copy_from_slice(&(srva + 0x24).to_le_bytes());
        shipped[0x24..0x28].copy_from_slice(&(srva + 0x1d).to_le_bytes());
        assert!(compare_pe(&shipped, srva, shipped.len(), &built, &info).match_ok);

        // Wrong byte-index table disp -> MUST FAIL!
        let mut bad_bt = shipped.clone();
        bad_bt[12..16].copy_from_slice(&(srva + 0x29).to_le_bytes());
        assert!(!compare_pe(&bad_bt, srva, shipped.len(), &built, &info).match_ok);

        // Wrong byte-index table contents -> MUST FAIL!
        let mut bad_bt_val = shipped.clone();
        bad_bt_val[0x29] = 1;
        assert!(!compare_pe(&bad_bt_val, srva, shipped.len(), &built, &info).match_ok);
    }
}
