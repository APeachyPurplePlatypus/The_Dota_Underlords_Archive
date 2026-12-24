use std::collections::{HashMap, HashSet};
use std::fs;
use std::path::Path;

use iced_x86::{Decoder, DecoderOptions, FlowControl, Instruction, Mnemonic, OpKind};
use serde::Serialize;

use crate::coff::{is_rel32_like, Coff, CoffReloc, IMAGE_REL_AMD64_ADDR32NB};
use crate::compare::{
    analyze_pe_func_with_sections, compare_pe, compare_with_jtab, find_tls_secrel_offsets,
    PeFuncRelocs, PeRelocKind,
};
use crate::pe::{le_i32, le_u32, MsvcMap, Pe64};

const IMAGE_REL_AMD64_ADDR64: u16 = 1;
const IMAGE_REL_AMD64_SECREL: u16 = 11;
const IMAGE_SCN_MEM_EXECUTE: u32 = 0x2000_0000;
const IMAGE_SCN_MEM_WRITE: u32 = 0x8000_0000;

/// Minimal pure-Rust FIPS 180-4 SHA-256 implementation (zero external crate dependencies).
pub struct Sha256 {
    state: [u32; 8],
    buf: [u8; 64],
    buf_len: usize,
    total_len: u64,
}

const K: [u32; 64] = [
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
];

impl Sha256 {
    pub fn new() -> Self {
        Self {
            state: [
                0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab,
                0x5be0cd19,
            ],
            buf: [0u8; 64],
            buf_len: 0,
            total_len: 0,
        }
    }

    fn compress(state: &mut [u32; 8], block: &[u8; 64]) {
        let mut w = [0u32; 64];
        for i in 0..16 {
            w[i] = u32::from_be_bytes([
                block[i * 4],
                block[i * 4 + 1],
                block[i * 4 + 2],
                block[i * 4 + 3],
            ]);
        }
        for i in 16..64 {
            let s0 = w[i - 15].rotate_right(7) ^ w[i - 15].rotate_right(18) ^ (w[i - 15] >> 3);
            let s1 = w[i - 2].rotate_right(17) ^ w[i - 2].rotate_right(19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16]
                .wrapping_add(s0)
                .wrapping_add(w[i - 7])
                .wrapping_add(s1);
        }
        let [mut a, mut b, mut c, mut d, mut e, mut f, mut g, mut h] = *state;
        for i in 0..64 {
            let s1 = e.rotate_right(6) ^ e.rotate_right(11) ^ e.rotate_right(25);
            let ch = (e & f) ^ ((!e) & g);
            let t1 = h
                .wrapping_add(s1)
                .wrapping_add(ch)
                .wrapping_add(K[i])
                .wrapping_add(w[i]);
            let s0 = a.rotate_right(2) ^ a.rotate_right(13) ^ a.rotate_right(22);
            let maj = (a & b) ^ (a & c) ^ (b & c);
            let t2 = s0.wrapping_add(maj);
            h = g;
            g = f;
            f = e;
            e = d.wrapping_add(t1);
            d = c;
            c = b;
            b = a;
            a = t1.wrapping_add(t2);
        }
        state[0] = state[0].wrapping_add(a);
        state[1] = state[1].wrapping_add(b);
        state[2] = state[2].wrapping_add(c);
        state[3] = state[3].wrapping_add(d);
        state[4] = state[4].wrapping_add(e);
        state[5] = state[5].wrapping_add(f);
        state[6] = state[6].wrapping_add(g);
        state[7] = state[7].wrapping_add(h);
    }

    pub fn update(&mut self, mut data: &[u8]) {
        self.total_len = self.total_len.wrapping_add(data.len() as u64);
        if self.buf_len > 0 {
            let take = (64 - self.buf_len).min(data.len());
            self.buf[self.buf_len..self.buf_len + take].copy_from_slice(&data[..take]);
            self.buf_len += take;
            data = &data[take..];
            if self.buf_len == 64 {
                let blk = self.buf;
                Self::compress(&mut self.state, &blk);
                self.buf_len = 0;
            }
        }
        while data.len() >= 64 {
            let mut blk = [0u8; 64];
            blk.copy_from_slice(&data[..64]);
            Self::compress(&mut self.state, &blk);
            data = &data[64..];
        }
        if !data.is_empty() {
            self.buf[..data.len()].copy_from_slice(data);
            self.buf_len = data.len();
        }
    }

    pub fn finalize_hex(mut self) -> String {
        let bit_len = self.total_len.wrapping_mul(8);
        self.buf[self.buf_len] = 0x80;
        self.buf_len += 1;
        if self.buf_len > 56 {
            self.buf[self.buf_len..64].fill(0);
            let blk = self.buf;
            Self::compress(&mut self.state, &blk);
            self.buf_len = 0;
        }
        self.buf[self.buf_len..56].fill(0);
        self.buf[56..64].copy_from_slice(&bit_len.to_be_bytes());
        let blk = self.buf;
        Self::compress(&mut self.state, &blk);

        let mut out = String::with_capacity(64);
        for word in self.state {
            use std::fmt::Write;
            let _ = write!(&mut out, "{word:08x}");
        }
        out
    }
}

/// Compute `obj_code_sha256` for a COFF symbol (SHA-256 over its code and relocations).
pub fn coff_obj_code_sha256(coff: &Coff, sym_idx: usize) -> String {
    let sym = &coff.symbols[sym_idx];
    let secidx = sym.sec as usize - 1;
    let secdata = coff.section_data(secidx);
    let val = sym.value as usize;
    let end = coff
        .symbols
        .iter()
        .filter(|s| {
            !s.is_aux && s.sec == sym.sec && (s.value as usize) > val && (s.sym_type >> 4) == 2
        })
        .map(|s| s.value as usize)
        .min()
        .unwrap_or(secdata.len())
        .min(secdata.len());

    let mut code = if val <= end {
        secdata[val..end].to_vec()
    } else {
        Vec::new()
    };

    let raw_relocs = coff.relocs(secidx);
    let mut rel_entries: Vec<(usize, u16, String)> = Vec::new();
    for r in &raw_relocs {
        let vaddr = r.offset as usize;
        if vaddr < val || vaddr >= end {
            continue;
        }
        let tn = match coff.symbols.get(r.sym_idx as usize) {
            Some(s) if !s.is_aux => {
                if s.class == 3 && s.sec >= 1 && (s.sym_type >> 4) == 0 && s.name.starts_with('.') {
                    let sname = &coff.sections[s.sec as usize - 1].name;
                    if s.name == *sname {
                        sname.clone()
                    } else {
                        s.name.clone()
                    }
                } else {
                    s.name.clone()
                }
            }
            _ => format!("#{}", r.sym_idx),
        };
        let w = if coff.machine == 0x8664 && r.rel_type == IMAGE_REL_AMD64_ADDR64 {
            8
        } else {
            4
        };
        let lo = vaddr - val;
        let hi = (lo + w).min(code.len());
        if lo < hi {
            code[lo..hi].fill(0);
        }
        rel_entries.push((lo, r.rel_type, tn));
    }
    rel_entries.sort();

    let mut h = Sha256::new();
    h.update(&code);
    for (lo, typ, tn) in rel_entries {
        h.update(format!("|{lo}:{typ}:{tn}").as_bytes());
    }
    h.finalize_hex()
}

/// Compute deterministic `obj_code_sha256` for an LTCG-linked PE function slice.
pub fn pe_obj_code_sha256(
    built_code: &[u8],
    built_start: u32,
    info: &PeFuncRelocs,
    sym_map: &MsvcMap,
) -> String {
    let mut code = built_code.to_vec();
    let code_end = info
        .jtab
        .first()
        .map(|j| j.offset.min(built_code.len()))
        .unwrap_or(built_code.len());

    // Map reloc offset -> (kind_tag, built_target_rva_opt)
    let mut insn_targets: HashMap<usize, u32> = HashMap::new();
    {
        let mut dec = Decoder::with_ip(
            64,
            &built_code[..code_end],
            built_start as u64,
            DecoderOptions::NONE,
        );
        let mut insn = Instruction::default();
        while dec.can_decode() {
            dec.decode_out(&mut insn);
            let ioff = (insn.ip() - built_start as u64) as usize;
            let co = dec.get_constant_offsets(&insn);
            if insn.is_ip_rel_memory_operand()
                && co.has_displacement()
                && co.displacement_size() == 4
            {
                insn_targets.insert(
                    ioff + co.displacement_offset(),
                    insn.ip_rel_memory_address() as u32,
                );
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
                insn_targets.insert(
                    ioff + co.immediate_offset(),
                    insn.near_branch_target() as u32,
                );
            }
        }
    }

    let mut tags: Vec<(usize, &'static str, String)> = Vec::new();
    for r in &info.relocs {
        let hi = (r.offset + 4).min(code.len());
        if r.offset < hi {
            code[r.offset..hi].fill(0);
        }
        let k = match r.kind {
            PeRelocKind::RipDisp => "rip",
            PeRelocKind::ExtBranch => "ext",
            PeRelocKind::TlsSecRel => "tls",
            PeRelocKind::ImageBaseRva => "rva",
        };
        let nm = if r.kind == PeRelocKind::TlsSecRel {
            "tls_secrel".to_string()
        } else if r.kind == PeRelocKind::ImageBaseRva {
            let trva = le_u32(built_code, r.offset).unwrap_or(0);
            if trva == 0 {
                "__ImageBase".to_string()
            } else {
                sym_map
                    .primary_any_name_at_rva(trva)
                    .map(|s| s.to_string())
                    .unwrap_or_default()
            }
        } else if let Some(&trva) = insn_targets.get(&r.offset) {
            if trva == 0 {
                "__ImageBase".to_string()
            } else {
                sym_map
                    .primary_any_name_at_rva(trva)
                    .map(|s| s.to_string())
                    .unwrap_or_default()
            }
        } else {
            String::new()
        };
        tags.push((r.offset, k, nm));
    }
    for f in &info.rva_fixups {
        let hi = (f.offset + 4).min(code.len());
        if f.offset < hi {
            code[f.offset..hi].fill(0);
        }
        tags.push((f.offset, "fixup", format!("+0x{:x}", f.rel_rva)));
    }
    for j in &info.jtab {
        let hi = (j.offset + 4).min(code.len());
        if j.offset < hi {
            code[j.offset..hi].fill(0);
        }
        tags.push((j.offset, "jtab", format!("+0x{:x}", j.target_offset)));
    }
    tags.sort();

    let mut h = Sha256::new();
    h.update(&code);
    for (off, k, nm) in tags {
        h.update(format!("|{off}:{k}:{nm}").as_bytes());
    }
    h.finalize_hex()
}

#[derive(Clone, Debug)]
pub struct SymbolEntry {
    pub rva: u32,
    pub kind: String,
}

#[derive(Clone, Debug, Default)]
pub struct SymbolMap {
    pub by_name: HashMap<String, SymbolEntry>,
    pub by_rva: HashMap<u32, Vec<(String, String)>>,
}

impl SymbolMap {
    pub fn load<P: AsRef<Path>>(path: P) -> Result<Self, String> {
        let p = path.as_ref();
        let text = fs::read_to_string(p)
            .map_err(|e| format!("failed to read symbol map {}: {e}", p.display()))?;
        Self::parse_json(&text)
            .map_err(|e| format!("failed to parse symbol map {}: {e}", p.display()))
    }

    pub fn parse_json(text: &str) -> Result<Self, String> {
        let v: serde_json::Value =
            serde_json::from_str(text).map_err(|e| format!("invalid json: {e}"))?;
        let obj = v
            .as_object()
            .ok_or_else(|| "symbol map root must be a JSON object".to_string())?;
        let sym_obj = match obj.get("symbols").and_then(|s| s.as_object()) {
            Some(m) => m,
            None => obj,
        };

        let mut by_name: HashMap<String, SymbolEntry> = HashMap::with_capacity(sym_obj.len());
        let mut by_rva: HashMap<u32, Vec<(String, String)>> = HashMap::new();
        for (name, val) in sym_obj {
            let (rva, kind) = if let Some(n) = val.as_u64() {
                (n as u32, "unknown".to_string())
            } else if let Some(s) = val.as_str() {
                let parsed = if let Some(h) = s.strip_prefix("0x").or_else(|| s.strip_prefix("0X")) {
                    u32::from_str_radix(h, 16).ok()
                } else {
                    s.parse::<u32>().ok()
                };
                match parsed {
                    Some(r) => (r, "unknown".to_string()),
                    None => continue,
                }
            } else if let Some(entry) = val.as_object() {
                let rva_val = match entry.get("rva") {
                    Some(rv) if rv.is_u64() => rv.as_u64().unwrap() as u32,
                    Some(rv) if rv.is_string() => {
                        let s = rv.as_str().unwrap();
                        if let Some(h) = s.strip_prefix("0x").or_else(|| s.strip_prefix("0X")) {
                            match u32::from_str_radix(h, 16) {
                                Ok(x) => x,
                                Err(_) => continue,
                            }
                        } else {
                            match s.parse::<u32>() {
                                Ok(x) => x,
                                Err(_) => continue,
                            }
                        }
                    }
                    _ => continue,
                };
                let kind_val = entry
                    .get("kind")
                    .and_then(|k| k.as_str())
                    .unwrap_or("unknown")
                    .to_string();
                (rva_val, kind_val)
            } else {
                continue;
            };
            by_rva
                .entry(rva)
                .or_default()
                .push((name.clone(), kind.clone()));
            by_name.insert(name.clone(), SymbolEntry { rva, kind });
        }
        Ok(Self { by_name, by_rva })
    }

    pub fn lookup(&self, name: &str) -> Option<&SymbolEntry> {
        self.by_name.get(name)
    }

    pub fn rtti_at_rva(&self, rva: u32) -> Option<&str> {
        self.by_rva.get(&rva).and_then(|v| {
            v.iter()
                .find(|(_, k)| k.starts_with("rtti_"))
                .map(|(n, _)| n.as_str())
        })
    }
}

#[derive(Clone, Debug, Serialize)]
pub struct RefMismatchDetail {
    pub offset: usize,
    pub kind: &'static str,
    pub cand_sym: String,
    pub shipped_rva: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub expected_rva: Option<String>,
    pub reason: String,
}

#[derive(Clone, Debug)]
pub struct RefCheckSummary {
    pub ref_tier: &'static str,
    pub refs_total: usize,
    pub refs_resolved: usize,
    pub refs_unresolved: usize,
    pub refs_mismatched: usize,
    pub mismatches: Vec<RefMismatchDetail>,
}

impl RefCheckSummary {
    pub fn unstrict(reloc_count: usize) -> Self {
        Self {
            ref_tier: if reloc_count == 0 { "exact-refs" } else { "masked" },
            refs_total: reloc_count,
            refs_resolved: 0,
            refs_unresolved: reloc_count,
            refs_mismatched: 0,
            mismatches: Vec::new(),
        }
    }

    fn from_counts(
        resolved: usize,
        unresolved: usize,
        mismatches: Vec<RefMismatchDetail>,
    ) -> Self {
        let mismatched = mismatches.len();
        let total = resolved + unresolved + mismatched;
        let ref_tier = if mismatched > 0 {
            "ref-mismatch"
        } else if unresolved == 0 {
            "exact-refs"
        } else {
            "masked"
        };
        Self {
            ref_tier,
            refs_total: total,
            refs_resolved: resolved,
            refs_unresolved: unresolved,
            refs_mismatched: mismatched,
            mismatches,
        }
    }
}

fn is_rtti_symbol(name: &str) -> bool {
    name.starts_with("??_7")
        || name.starts_with("??_R0")
        || name.starts_with("??_R1")
        || name.starts_with("??_R2")
        || name.starts_with("??_R3")
        || name.starts_with("??_R4")
}

fn is_import_name_match(imp_entry: &str, sym_without_imp: &str) -> bool {
    // Pe64::imports stores "dll!name"
    let raw = imp_entry.split_once('!').map(|(_, n)| n).unwrap_or(imp_entry);
    raw == sym_without_imp
}

fn classify_shipped_target(
    shipped_pe: &Pe64,
    insn: &Instruction,
    ship_target_rva: u32,
    is_string_hint: bool,
) -> &'static str {
    if shipped_pe.imports.contains_key(&ship_target_rva) {
        return "iat";
    }
    if matches!(
        insn.flow_control(),
        FlowControl::Call | FlowControl::UnconditionalBranch
    ) {
        if shipped_pe.resolve_import_thunk(ship_target_rva).is_some() {
            return "iat";
        }
        return "function";
    }
    if is_string_hint {
        return "string";
    }
    if shipped_pe.lookup_func(ship_target_rva).is_some() {
        return "function";
    }
    if let Some(sec) = shipped_pe.section_of_rva(ship_target_rva) {
        if (sec.characteristics & IMAGE_SCN_MEM_EXECUTE) != 0 {
            return "function";
        }
    }
    if shipped_pe.read_cstring_at_rva(ship_target_rva, 64).is_some() {
        return "string";
    }
    "data"
}

fn extract_ascii_zstr_bytes(buf: &[u8], off: usize, allow_empty: bool) -> Option<&[u8]> {
    if off >= buf.len() {
        return None;
    }
    let slice = &buf[off..buf.len().min(off + 4096)];
    let nul = slice.iter().position(|&b| b == 0)?;
    if nul == 0 && !allow_empty {
        return None;
    }
    if !slice[..nul]
        .iter()
        .all(|&b| (0x20..0x7f).contains(&b) || matches!(b, b'\t' | b'\n' | b'\r'))
    {
        return None;
    }
    Some(&slice[..=nul])
}

fn extract_utf16_zstr_bytes(buf: &[u8], off: usize) -> Option<&[u8]> {
    if off + 2 > buf.len() {
        return None;
    }
    let max_end = buf.len().min(off + 4096);
    let mut pos = off;
    while pos + 2 <= max_end {
        if buf[pos] == 0 && buf[pos + 1] == 0 {
            return Some(&buf[off..pos + 2]);
        }
        pos += 2;
    }
    None
}

fn constant_width_from_name(name: &str) -> Option<usize> {
    if let Some(hex) = name.strip_prefix("__real@") {
        if hex.len() == 8 {
            return Some(4);
        }
        if hex.len() == 16 {
            return Some(8);
        }
    }
    if name.starts_with("__xmm@") {
        return Some(16);
    }
    if name.starts_with("__ymm@") {
        return Some(32);
    }
    None
}

#[derive(Clone, Copy, PartialEq, Eq)]
enum ConstCheck {
    Match(&'static str),
    Mismatch(&'static str),
    NotConstant,
}

fn check_coff_constant(
    coff: &Coff,
    secidx: usize,
    data_off: usize,
    sym_name: &str,
    insn: &Instruction,
    shipped_pe: &Pe64,
    ship_target_rva: u32,
) -> ConstCheck {
    let sec = &coff.sections[secidx];
    if (sec.characteristics & (IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_WRITE)) != 0 {
        return ConstCheck::NotConstant;
    }
    if is_rtti_symbol(sym_name)
        || sym_name.starts_with("__imp_")
        || matches!(
            insn.flow_control(),
            FlowControl::IndirectCall | FlowControl::IndirectBranch
        )
        || shipped_pe.imports.contains_key(&ship_target_rva)
    {
        return ConstCheck::NotConstant;
    }
    let secdata = coff.section_data(secidx);
    if data_off >= secdata.len() {
        return ConstCheck::NotConstant;
    }
    let sec_relocs = coff.relocs(secidx);
    let has_reloc_in = |start: usize, len: usize| -> bool {
        let end = start + len;
        sec_relocs.iter().any(|r| {
            let ro = r.offset as usize;
            ro + 4 > start && ro < end
        })
    };

    // 1. Named string literals `??_C@_0...` (ASCII) / `??_C@_1...` (UTF-16LE)
    if sym_name.starts_with("??_C@_0") {
        if let Some(cand) = extract_ascii_zstr_bytes(secdata, data_off, true) {
            if !has_reloc_in(data_off, cand.len()) {
                return match shipped_pe.read_rva_bytes(ship_target_rva, cand.len()) {
                    Some(sb) if sb == cand => ConstCheck::Match("string"),
                    _ => ConstCheck::Mismatch("string"),
                };
            }
        }
    } else if sym_name.starts_with("??_C@_1") {
        if let Some(cand) = extract_utf16_zstr_bytes(secdata, data_off) {
            if !has_reloc_in(data_off, cand.len()) {
                return match shipped_pe.read_rva_bytes(ship_target_rva, cand.len()) {
                    Some(sb) if sb == cand => ConstCheck::Match("string"),
                    _ => ConstCheck::Mismatch("string"),
                };
            }
        }
    }

    // 2. Named float / SIMD literals (`__real@`, `__xmm@`, `__ymm@`)
    if let Some(w) = constant_width_from_name(sym_name) {
        if data_off + w <= secdata.len() && !has_reloc_in(data_off, w) {
            let cand = &secdata[data_off..data_off + w];
            return match shipped_pe.read_rva_bytes(ship_target_rva, w) {
                Some(sb) if sb == cand => ConstCheck::Match("data"),
                _ => ConstCheck::Mismatch("data"),
            };
        }
    }

    // 3. Non-LEA scalar/SIMD memory load from pure .rdata constant
    if insn.mnemonic() != Mnemonic::Lea {
        let w = insn.memory_size().size();
        if w > 0 && w <= 64 && data_off + w <= secdata.len() && !has_reloc_in(data_off, w) {
            let cand = &secdata[data_off..data_off + w];
            return match shipped_pe.read_rva_bytes(ship_target_rva, w) {
                Some(sb) if sb == cand => ConstCheck::Match("data"),
                _ => ConstCheck::Mismatch("data"),
            };
        }
    } else {
        // 4. LEA to pure .rdata printable NUL-terminated string (e.g. `$SG...` or anonymous `.rdata`)
        if let Some(cand) = extract_ascii_zstr_bytes(secdata, data_off, false) {
            if !has_reloc_in(data_off, cand.len()) {
                return match shipped_pe.read_rva_bytes(ship_target_rva, cand.len()) {
                    Some(sb) if sb == cand => ConstCheck::Match("string"),
                    _ => ConstCheck::Mismatch("string"),
                };
            }
        }
    }

    ConstCheck::NotConstant
}

fn check_pe_constant(
    built_pe: &Pe64,
    built_target_rva: u32,
    cand_names: &[&str],
    insn: &Instruction,
    shipped_pe: &Pe64,
    ship_target_rva: u32,
) -> ConstCheck {
    let Some(sec) = built_pe.section_of_rva(built_target_rva) else {
        return ConstCheck::NotConstant;
    };
    if (sec.characteristics & (IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_WRITE)) != 0 {
        return ConstCheck::NotConstant;
    }
    if cand_names
        .iter()
        .any(|n| is_rtti_symbol(n) || n.starts_with("__imp_"))
        || matches!(
            insn.flow_control(),
            FlowControl::IndirectCall | FlowControl::IndirectBranch
        )
        || shipped_pe.imports.contains_key(&ship_target_rva)
        || (insn.memory_index() != iced_x86::Register::None && cand_names.is_empty())
    {
        return ConstCheck::NotConstant;
    }
    let Some(boff) = built_pe.rva_to_offset(built_target_rva) else {
        return ConstCheck::NotConstant;
    };
    let sec_end_off = (sec.raw_ptr + sec.raw_size) as usize;
    let sec_slice_end = sec_end_off.min(built_pe.data.len());
    if boff >= sec_slice_end {
        return ConstCheck::NotConstant;
    }
    let has_base_reloc_in = |len: usize| -> bool {
        let end_rva = built_target_rva.saturating_add(len as u32);
        (built_target_rva.saturating_sub(7)..end_rva)
            .any(|r| built_pe.base_relocs.contains(&r))
    };

    // 1. Named string literals
    if cand_names.iter().any(|n| n.starts_with("??_C@_0")) {
        if let Some(cand) = extract_ascii_zstr_bytes(&built_pe.data[..sec_slice_end], boff, true) {
            if !has_base_reloc_in(cand.len()) {
                return match shipped_pe.read_rva_bytes(ship_target_rva, cand.len()) {
                    Some(sb) if sb == cand => ConstCheck::Match("string"),
                    _ => ConstCheck::Mismatch("string"),
                };
            }
        }
    } else if cand_names.iter().any(|n| n.starts_with("??_C@_1")) {
        if let Some(cand) = extract_utf16_zstr_bytes(&built_pe.data[..sec_slice_end], boff) {
            if !has_base_reloc_in(cand.len()) {
                return match shipped_pe.read_rva_bytes(ship_target_rva, cand.len()) {
                    Some(sb) if sb == cand => ConstCheck::Match("string"),
                    _ => ConstCheck::Mismatch("string"),
                };
            }
        }
    }

    // 2. Named float / SIMD literals
    for n in cand_names {
        if let Some(w) = constant_width_from_name(n) {
            if boff + w <= sec_slice_end && !has_base_reloc_in(w) {
                let cand = &built_pe.data[boff..boff + w];
                return match shipped_pe.read_rva_bytes(ship_target_rva, w) {
                    Some(sb) if sb == cand => ConstCheck::Match("data"),
                    _ => ConstCheck::Mismatch("data"),
                };
            }
        }
    }

    // 3. Non-LEA scalar/SIMD constant read
    if insn.mnemonic() != Mnemonic::Lea {
        let w = insn.memory_size().size();
        if w > 0 && w <= 64 && boff + w <= sec_slice_end && !has_base_reloc_in(w) {
            let cand = &built_pe.data[boff..boff + w];
            return match shipped_pe.read_rva_bytes(ship_target_rva, w) {
                Some(sb) if sb == cand => ConstCheck::Match("data"),
                _ => ConstCheck::Mismatch("data"),
            };
        }
    } else {
        // 4. LEA to printable NUL-terminated ASCII string in .rdata
        if let Some(cand) = extract_ascii_zstr_bytes(&built_pe.data[..sec_slice_end], boff, false) {
            if !has_base_reloc_in(cand.len()) {
                return match shipped_pe.read_rva_bytes(ship_target_rva, cand.len()) {
                    Some(sb) if sb == cand => ConstCheck::Match("string"),
                    _ => ConstCheck::Mismatch("string"),
                };
            }
        }
    }

    ConstCheck::NotConstant
}

enum SymCheck {
    Resolved,
    Mismatch(&'static str, Option<u32>, String),
    Unresolved,
}

fn check_symbol_against_map(
    cand_name: &str,
    cand_addend: i32,
    shipped_pe: &Pe64,
    ship_target_rva: u32,
    sym_map: &SymbolMap,
    default_kind: &'static str,
) -> SymCheck {
    // Expand MSVC digit backreferences (0..9) for RTTI vtable/COL symbols (e.g.
    // `??_7WideSlider@widgets@@6BISlider@1@@` -> `...@ISlider@widgets@@@`).
    let cand_expanded = if is_rtti_symbol(cand_name) {
        expand_msvc_rtti_backrefs(cand_name)
    } else {
        String::new()
    };
    let lookup_entry = sym_map.lookup(cand_name).or_else(|| {
        if !cand_expanded.is_empty() && cand_expanded != cand_name {
            sym_map.lookup(&cand_expanded)
        } else {
            None
        }
    });

    // 1. Direct symbol-map hit
    if let Some(entry) = lookup_entry {
        let exp = entry.rva.wrapping_add(cand_addend as u32);
        let kind = match entry.kind.as_str() {
            "iat" | "thunk" => "iat",
            "function" => "function",
            "string" => "string",
            _ => default_kind,
        };
        if exp == ship_target_rva {
            return SymCheck::Resolved;
        }
        // Also allow matching an import slot vs its thunk for the exact same imported name.
        if let Some(stripped) = cand_name.strip_prefix("__imp_") {
            if let Some((_, raw_imp)) = shipped_pe.resolve_import_thunk(ship_target_rva) {
                if raw_imp == stripped {
                    return SymCheck::Resolved;
                }
            }
        } else if let Some(imp) = shipped_pe.imports.get(&ship_target_rva) {
            if is_import_name_match(imp, cand_name) {
                return SymCheck::Resolved;
            }
        }
        return SymCheck::Mismatch(
            kind,
            Some(exp),
            format!("symbol `{cand_name}` maps to 0x{exp:06x}, shipped references 0x{ship_target_rva:06x}"),
        );
    }

    // 1b. `_tls_index` verified directly against shipped PE's IMAGE_TLS_DIRECTORY64.AddressOfIndex
    if cand_name == "_tls_index" && cand_addend == 0 {
        if let Some(exp_idx) = shipped_pe.tls_index_rva {
            if ship_target_rva == exp_idx {
                return SymCheck::Resolved;
            }
            return SymCheck::Mismatch(
                "tls",
                Some(exp_idx),
                format!("_tls_index expected PE TLS index RVA 0x{exp_idx:06x}, shipped references 0x{ship_target_rva:06x}"),
            );
        }
    }

    // 2. `__imp_<name>` must match the shipped IAT slot's imported symbol name
    if let Some(stripped) = cand_name.strip_prefix("__imp_") {
        if let Some(imp) = shipped_pe.imports.get(&ship_target_rva) {
            if is_import_name_match(imp, stripped) {
                return SymCheck::Resolved;
            }
            return SymCheck::Mismatch(
                "iat",
                None,
                format!("import `{cand_name}` disagrees with shipped IAT `{imp}` at 0x{ship_target_rva:06x}"),
            );
        }
        return SymCheck::Mismatch(
            "iat",
            None,
            format!("import `{cand_name}` points to non-IAT RVA 0x{ship_target_rva:06x}"),
        );
    }

    // 3. Direct call/jmp to an import thunk (`FF 25` / `48 FF 25`)
    if let Some((_iat_rva, raw_imp)) = shipped_pe.resolve_import_thunk(ship_target_rva) {
        if raw_imp == cand_name {
            return SymCheck::Resolved;
        }
    }

    // 4. Reverse RTTI check: validate candidate vtable/COL (`??_7`/`??_R4`) directly against the
    //    shipped PE's x64 RTTI CompleteObjectLocator + ClassHierarchyDescriptor + BaseClassArray
    //    pre-order tree (handles MSVC MI intermediate-base mangling such as
    //    `??_7SwingDoor@@6BMovingPart@@@` at secondary subobject offset `+0x40`), falling
    //    back to symbol-map reverse RTTI lookup when no real PE COL is present.
    if is_rtti_symbol(cand_name) {
        if cand_addend == 0 {
            let cand_eff = if !cand_expanded.is_empty() {
                cand_expanded.as_str()
            } else {
                cand_name
            };
            if let Some(matched) = pe_rtti_vtable_match(shipped_pe, cand_eff, ship_target_rva) {
                if matched {
                    return SymCheck::Resolved;
                }
                return SymCheck::Mismatch(
                    "data",
                    None,
                    format!(
                        "RTTI `{cand_name}` disagrees with shipped PE RTTI at 0x{ship_target_rva:06x}"
                    ),
                );
            }
        }
        if let Some(ship_rtti) = sym_map.rtti_at_rva(ship_target_rva) {
            if ship_rtti == cand_name
                || (!cand_expanded.is_empty() && ship_rtti == cand_expanded)
                || is_mi_primary_rtti_match(cand_name, ship_rtti)
                || (!cand_expanded.is_empty() && is_mi_primary_rtti_match(&cand_expanded, ship_rtti))
            {
                return SymCheck::Resolved;
            }
            return SymCheck::Mismatch(
                "data",
                None,
                format!("RTTI `{cand_name}` disagrees with shipped `{ship_rtti}` at 0x{ship_target_rva:06x}"),
            );
        }
    }

    SymCheck::Unresolved
}

/// Expand MSVC digit backreferences (`'0'..='9'`) inside `??_7` / `??_R4` vtable/COL mangled names.
/// Example: `??_7WideSlider@widgets@@6BISlider@1@@`
///       -> `??_7WideSlider@widgets@@6BISlider@widgets@@@`
pub fn expand_msvc_rtti_backrefs(name: &str) -> String {
    let prefix_len = if name.starts_with("??_7") {
        4
    } else if name.starts_with("??_R4") {
        5
    } else {
        return name.to_string();
    };
    let rest = &name[prefix_len..];
    let Some(split_pos) = rest.find("@@6B") else {
        return name.to_string();
    };
    let cls_part = &rest[..split_pos];
    let sub_part = &rest[split_pos + 4..];

    // Populate MSVC 10-slot identifier backreference table from the primary class qualified name.
    let mut backrefs: Vec<String> = Vec::with_capacity(10);
    let cb = cls_part.as_bytes();
    let mut i = 0usize;
    while i < cb.len() {
        if i + 1 < cb.len() && cb[i] == b'?' && cb[i + 1] == b'$' {
            let start = i;
            i += 2;
            let mut depth = 1usize;
            while i < cb.len() && depth > 0 {
                if i + 1 < cb.len() && cb[i] == b'?' && cb[i + 1] == b'$' {
                    depth += 1;
                    i += 2;
                } else if i + 1 < cb.len() && cb[i] == b'@' && cb[i + 1] == b'@' {
                    depth -= 1;
                    i += 2;
                } else {
                    i += 1;
                }
            }
            if backrefs.len() < 10 {
                backrefs.push(cls_part[start..i].to_string());
            }
            if i < cb.len() && cb[i] == b'@' {
                i += 1;
            }
        } else if cb[i].is_ascii_digit() {
            i += 1;
        } else if cb[i] == b'@' {
            i += 1;
        } else {
            let start = i;
            while i < cb.len() && cb[i] != b'@' {
                i += 1;
            }
            if i > start && backrefs.len() < 10 {
                backrefs.push(cls_part[start..i].to_string());
            }
            if i < cb.len() && cb[i] == b'@' {
                i += 1;
            }
        }
    }

    // Expand digit backreferences inside the `@@6B<subobjs>@` suffix.
    let mut out = String::with_capacity(name.len() + 32);
    out.push_str(&name[..prefix_len + split_pos + 4]);
    let sb = sub_part.as_bytes();
    let mut j = 0usize;
    while j < sb.len() {
        if sb[j] == b'@' {
            out.push('@');
            j += 1;
        } else if sb[j].is_ascii_digit() {
            let idx = (sb[j] - b'0') as usize;
            if let Some(br) = backrefs.get(idx) {
                out.push_str(br);
                out.push('@');
            } else {
                out.push(sb[j] as char);
            }
            j += 1;
        } else if j + 1 < sb.len() && sb[j] == b'?' && sb[j + 1] == b'$' {
            let start = j;
            j += 2;
            let mut depth = 1usize;
            while j < sb.len() && depth > 0 {
                if j + 1 < sb.len() && sb[j] == b'?' && sb[j + 1] == b'$' {
                    depth += 1;
                    j += 2;
                } else if j + 1 < sb.len() && sb[j] == b'@' && sb[j + 1] == b'@' {
                    depth -= 1;
                    j += 2;
                } else {
                    j += 1;
                }
            }
            let tok = &sub_part[start..j];
            out.push_str(tok);
            if backrefs.len() < 10 {
                backrefs.push(tok.to_string());
            }
            if j < sb.len() && sb[j] == b'@' {
                out.push('@');
                j += 1;
            }
        } else {
            let start = j;
            while j < sb.len() && sb[j] != b'@' {
                j += 1;
            }
            let tok = &sub_part[start..j];
            out.push_str(tok);
            if !tok.is_empty() && backrefs.len() < 10 {
                backrefs.push(tok.to_string());
            }
            if j < sb.len() && sb[j] == b'@' {
                out.push('@');
                j += 1;
            }
        }
    }
    out
}

/// True when `cand_name` is MSVC's multiple-inheritance vtable/COL mangling
/// `??_7<Cls>@@6B<Subobj>@` (or `??_R4<Cls>@@6B<Subobj>@`) matching the symbol map's
/// offset-0 primary vtable/COL symbol `??_7<Cls>@@6B@` (or `??_R4<Cls>@@6B@`) for the same `<Cls>`.
fn is_mi_primary_rtti_match(cand_name: &str, ship_rtti: &str) -> bool {
    if !(ship_rtti.starts_with("??_7") || ship_rtti.starts_with("??_R4")) {
        return false;
    }
    if let Some(mi_prefix) = ship_rtti.strip_suffix('@').filter(|p| p.ends_with("@@6B")) {
        if let Some(rest) = cand_name.strip_prefix(mi_prefix) {
            return rest.len() > 1 && rest.ends_with('@');
        }
    }
    false
}

/// Parse an expanded MSVC `??_7` vtable or `??_R4` CompleteObjectLocator symbol into
/// `(is_col, owner_td_core, subobject_body)` where `owner_td_core` matches the shipped PE's
/// `TypeDescriptor::name` after stripping `.?AV`/`.?AU`/`.?AT`, and `subobject_body` is `""` for
/// primary `@@6B@` or the concatenated `TypeDescriptor` base core names before the final `@`.
pub fn parse_vtable_or_col_symbol(name: &str) -> Option<(bool, String, &str)> {
    let (is_col, prefix_len) = if name.starts_with("??_7") {
        (false, 4usize)
    } else if name.starts_with("??_R4") {
        (true, 5usize)
    } else {
        return None;
    };
    let rest = &name[prefix_len..];
    let split_pos = rest.rfind("@@6B")?;
    let owner_core = format!("{}@@", &rest[..split_pos]);
    let sub_part = &rest[split_pos + 4..];
    let sub_body = sub_part.strip_suffix('@')?;
    Some((is_col, owner_core, sub_body))
}

fn read_pe_rtti_zstr(pe: &Pe64, rva: u32, max_len: usize) -> Option<String> {
    let off = pe.rva_to_offset(rva)?;
    let lim = off.saturating_add(max_len).min(pe.data.len());
    let slice = &pe.data[off..lim];
    let nul = slice.iter().position(|&b| b == 0)?;
    Some(slice[..nul].iter().map(|&b| b as char).collect())
}

fn strip_rtti_td_prefix(td: &str) -> Option<&str> {
    td.strip_prefix(".?AV")
        .or_else(|| td.strip_prefix(".?AU"))
        .or_else(|| td.strip_prefix(".?AT"))
}

/// Validate a candidate `??_7` / `??_R4` symbol directly against the shipped PE's x64 MSVC RTTI
/// `CompleteObjectLocator`, `ClassHierarchyDescriptor`, and `BaseClassArray` pre-order tree.
/// Returns:
/// - `Some(true)` if the shipped RVA carries a real PE COL whose complete owner matches AND whose
///   subobject qualifier(s) are valid base/intermediate-ancestor subobjects at `col.offset`.
/// - `Some(false)` if a real PE COL is present and disagrees in owner or valid subobject chain.
/// - `None` if the shipped RVA does not carry a valid x64 RTTI COL (e.g. synthetic test PE).
fn pe_rtti_vtable_match(shipped_pe: &Pe64, cand_eff: &str, ship_target_rva: u32) -> Option<bool> {
    let (is_col, owner_core, sub_body) = parse_vtable_or_col_symbol(cand_eff)?;
    let col_rva = if is_col {
        ship_target_rva
    } else {
        if ship_target_rva < 8 {
            return None;
        }
        let b = shipped_pe.read_rva_bytes(ship_target_rva - 8, 8)?;
        let col_va = u64::from_le_bytes([b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7]]);
        if col_va < shipped_pe.image_base {
            return None;
        }
        let delta = col_va - shipped_pe.image_base;
        if delta > u32::MAX as u64 {
            return None;
        }
        delta as u32
    };

    let cb = shipped_pe.read_rva_bytes(col_rva, 24)?;
    let sig = u32::from_le_bytes([cb[0], cb[1], cb[2], cb[3]]);
    let offset = u32::from_le_bytes([cb[4], cb[5], cb[6], cb[7]]);
    let td_rva = u32::from_le_bytes([cb[12], cb[13], cb[14], cb[15]]);
    let chd_rva = u32::from_le_bytes([cb[16], cb[17], cb[18], cb[19]]);
    let self_rva = u32::from_le_bytes([cb[20], cb[21], cb[22], cb[23]]);
    if sig != 1 || self_rva != col_rva {
        return None;
    }

    let td = read_pe_rtti_zstr(shipped_pe, td_rva.checked_add(16)?, 1024)?;
    let ship_owner = strip_rtti_td_prefix(&td)?;
    if owner_core != ship_owner {
        return Some(false);
    }
    if sub_body.is_empty() {
        return Some(offset == 0);
    }

    let hb = shipped_pe.read_rva_bytes(chd_rva, 16)?;
    let num_bases = u32::from_le_bytes([hb[8], hb[9], hb[10], hb[11]]) as usize;
    let bca_rva = u32::from_le_bytes([hb[12], hb[13], hb[14], hb[15]]);
    if num_bases == 0 || num_bases > 512 {
        return None;
    }

    struct BaseEntry {
        core: String,
        num_contained: u32,
        mdisp: i32,
        pdisp: i32,
    }
    let mut bases: Vec<BaseEntry> = Vec::with_capacity(num_bases);
    for i in 0..num_bases {
        let eb = shipped_pe.read_rva_bytes(bca_rva.checked_add((i as u32).checked_mul(4)?)?, 4)?;
        let bcd_rva = u32::from_le_bytes([eb[0], eb[1], eb[2], eb[3]]);
        let bb = shipped_pe.read_rva_bytes(bcd_rva, 24)?;
        let b_td_rva = u32::from_le_bytes([bb[0], bb[1], bb[2], bb[3]]);
        let num_contained = u32::from_le_bytes([bb[4], bb[5], bb[6], bb[7]]);
        let mdisp = i32::from_le_bytes([bb[8], bb[9], bb[10], bb[11]]);
        let pdisp = i32::from_le_bytes([bb[12], bb[13], bb[14], bb[15]]);
        let b_td = read_pe_rtti_zstr(shipped_pe, b_td_rva.checked_add(16)?, 1024)?;
        let b_core = strip_rtti_td_prefix(&b_td)?.to_string();
        bases.push(BaseEntry {
            core: b_core,
            num_contained,
            mdisp,
            pdisp,
        });
    }

    // Collect every strict base subobject at `col.offset` (non-virtual: pdisp == -1) plus every
    // strict intermediate ancestor containing it in the pre-order BaseClassArray tree.
    let mut valid_subobjs: HashSet<&str> = HashSet::new();
    for t in 1..bases.len() {
        if bases[t].pdisp == -1 && bases[t].mdisp >= 0 && (bases[t].mdisp as u32) == offset {
            valid_subobjs.insert(bases[t].core.as_str());
            for a in 1..t {
                if (t as u64) <= (a as u64) + (bases[a].num_contained as u64) {
                    valid_subobjs.insert(bases[a].core.as_str());
                }
            }
        }
    }

    // Verify `sub_body` partitions cleanly into 1+ valid base/ancestor TypeDescriptor core names.
    let n = sub_body.len();
    let mut dp = vec![false; n + 1];
    dp[0] = true;
    for i in 0..n {
        if !dp[i] {
            continue;
        }
        let rem = &sub_body[i..];
        for &v in &valid_subobjs {
            if !v.is_empty() && rem.starts_with(v) {
                dp[i + v.len()] = true;
            }
        }
    }
    Some(dp[n])
}

fn verify_same_tu_coff_func(
    coff: &Coff,
    target_sym_idx: usize,
    shipped_pe: &Pe64,
    ship_target_rva: u32,
) -> bool {
    let (s_begin, s_size) = if let Some(chain) = shipped_pe.lookup_chain(ship_target_rva) {
        if chain.begin != ship_target_rva {
            return false;
        }
        (chain.begin, chain.size() as usize)
    } else if let Some(f) = shipped_pe.lookup_func(ship_target_rva) {
        if f.begin != ship_target_rva {
            return false;
        }
        (f.begin, f.size() as usize)
    } else {
        return false;
    };
    let (obj_code, rel32, jtab) = coff.extract_func_code(target_sym_idx, s_size);
    let cmp_len = if !jtab.is_empty() && jtab[0].offset == s_size && obj_code.len() > s_size {
        obj_code.len()
    } else {
        s_size
    };
    let Some(shipped) = shipped_pe.read_rva_bytes(s_begin, cmp_len) else {
        return false;
    };
    compare_with_jtab(shipped, s_begin, obj_code, &rel32, &jtab).match_ok
}

fn verify_same_tu_pe_func(
    built_pe: &Pe64,
    built_target_rva: u32,
    shipped_pe: &Pe64,
    ship_target_rva: u32,
) -> bool {
    let (b_begin, b_end) = if let Some(bc) = built_pe.lookup_chain(built_target_rva) {
        if bc.begin != built_target_rva {
            return false;
        }
        (bc.begin, bc.end)
    } else if let Some(bf) = built_pe.lookup_func(built_target_rva) {
        if bf.begin != built_target_rva {
            return false;
        }
        (bf.begin, bf.end)
    } else {
        return false;
    };
    let (s_begin, s_size) = if let Some(sc) = shipped_pe.lookup_chain(ship_target_rva) {
        if sc.begin != ship_target_rva {
            return false;
        }
        (sc.begin, sc.size() as usize)
    } else if let Some(sf) = shipped_pe.lookup_func(ship_target_rva) {
        if sf.begin != ship_target_rva {
            return false;
        }
        (sf.begin, sf.size() as usize)
    } else {
        return false;
    };
    if (b_end - b_begin) as usize != s_size {
        return false;
    }
    let sec_end = built_pe.section_raw_end_rva(b_begin).unwrap_or(b_end);
    let next_pdata = built_pe.next_pdata_rva(b_end).unwrap_or(sec_end);
    let tail_end = next_pdata.min(sec_end).min(b_end.saturating_add(8192)).max(b_end);
    let Some(raw) = built_pe.read_rva_bytes(b_begin, (tail_end - b_begin) as usize) else {
        return false;
    };
    let sec_ranges = built_pe.section_rva_ranges();
    let info = analyze_pe_func_with_sections(raw, b_begin, b_end, tail_end, &sec_ranges);
    let Some(built_code) = raw.get(..info.cmp_len) else {
        return false;
    };
    let cmp_len = if !info.jtab.is_empty() && info.jtab[0].offset == s_size && built_code.len() > s_size
    {
        built_code.len()
    } else {
        s_size
    };
    let Some(shipped) = shipped_pe.read_rva_bytes(s_begin, cmp_len) else {
        return false;
    };
    compare_pe(shipped, s_begin, s_size, built_code, &info).match_ok
}

/// Strictly verify every relocation in a byte-matched COFF function against the shipped PE
/// and ground-truth `SymbolMap`.
pub fn verify_coff_refs(
    coff: &Coff,
    sym_idx: usize,
    obj_code: &[u8],
    jtab_start_opt: Option<usize>,
    shipped_pe: &Pe64,
    shipped_bytes: &[u8],
    shipped_rva: u32,
    sym_map: &SymbolMap,
) -> RefCheckSummary {
    verify_coff_refs_impl(
        coff,
        sym_idx,
        obj_code,
        jtab_start_opt,
        shipped_pe,
        shipped_bytes,
        shipped_rva,
        sym_map,
        false,
    )
}

/// Fast-reject variant for `scan-obj`: aborts immediately on the first mismatch and defers
/// same-TU Path C checks until all Path A/B checks pass. Identical output whenever accepted.
pub fn verify_coff_refs_fast(
    coff: &Coff,
    sym_idx: usize,
    obj_code: &[u8],
    jtab_start_opt: Option<usize>,
    shipped_pe: &Pe64,
    shipped_bytes: &[u8],
    shipped_rva: u32,
    sym_map: &SymbolMap,
) -> RefCheckSummary {
    verify_coff_refs_impl(
        coff,
        sym_idx,
        obj_code,
        jtab_start_opt,
        shipped_pe,
        shipped_bytes,
        shipped_rva,
        sym_map,
        true,
    )
}

fn verify_coff_refs_impl(
    coff: &Coff,
    sym_idx: usize,
    obj_code: &[u8],
    jtab_start_opt: Option<usize>,
    shipped_pe: &Pe64,
    shipped_bytes: &[u8],
    shipped_rva: u32,
    sym_map: &SymbolMap,
    fast_reject: bool,
) -> RefCheckSummary {
    let sym = &coff.symbols[sym_idx];
    let secidx = sym.sec as usize - 1;
    let start = sym.value as usize;
    let code_end = jtab_start_opt.unwrap_or(obj_code.len()).min(obj_code.len());

    let raw_relocs: Vec<CoffReloc> = coff
        .relocs(secidx)
        .into_iter()
        .filter(|r| {
            let ro = r.offset as usize;
            ro >= start && ro < start + code_end && is_rel32_like(r.rel_type)
        })
        .collect();
    if raw_relocs.is_empty() {
        return RefCheckSummary::from_counts(0, 0, Vec::new());
    }
    let tls_valid = find_tls_secrel_offsets(&obj_code[..code_end], 0x2000);

    // Decode code instructions once so each relocation knows its enclosing instruction & next_ip.
    let mut insns: Vec<(usize, usize, Instruction)> = Vec::new();
    {
        let mut dec = Decoder::with_ip(64, &obj_code[..code_end], 0, DecoderOptions::NONE);
        let mut insn = Instruction::default();
        while dec.can_decode() {
            dec.decode_out(&mut insn);
            insns.push((insn.ip() as usize, insn.len(), insn));
        }
    }

    let mut resolved = 0usize;
    let mut unresolved = 0usize;
    let mut mismatches: Vec<RefMismatchDetail> = Vec::new();
    let mut pending_tu: Vec<(usize, u32)> = Vec::new();
    let mut tls_sym_vals: HashMap<String, u32> = HashMap::new();

    for r in raw_relocs {
        if fast_reject && !mismatches.is_empty() {
            return RefCheckSummary::from_counts(resolved, unresolved, mismatches);
        }
        let rel_off = r.offset as usize - start;
        if rel_off + 4 > shipped_bytes.len() || rel_off + 4 > obj_code.len() {
            continue;
        }
        let target_sym = coff.symbols.get(r.sym_idx as usize);
        let cand_name = target_sym
            .filter(|s| !s.is_aux)
            .map(|s| s.name.as_str())
            .unwrap_or("");

        // 1. IMAGE_REL_AMD64_SECREL (11): valid ONLY inside a proven gs:[0x58] TLS guard sequence,
        //    within the image's `.tls` template bounds, and consistent per TLS symbol within the function.
        if r.rel_type == IMAGE_REL_AMD64_SECREL {
            let ship_val = le_u32(shipped_bytes, rel_off).unwrap_or(0);
            if !tls_valid.contains(&rel_off) {
                mismatches.push(RefMismatchDetail {
                    offset: rel_off,
                    kind: "tls",
                    cand_sym: cand_name.to_string(),
                    shipped_rva: format!("0x{ship_val:06x}"),
                    expected_rva: None,
                    reason: "SECREL reloc 11 outside verified gs:[0x58] TLS guard".to_string(),
                });
            } else if let Some(tls_sz) = shipped_pe.tls_total_size.filter(|&s| s > 0 && ship_val.saturating_add(4) > s) {
                mismatches.push(RefMismatchDetail {
                    offset: rel_off,
                    kind: "tls",
                    cand_sym: cand_name.to_string(),
                    shipped_rva: format!("0x{ship_val:06x}"),
                    expected_rva: None,
                    reason: format!("SECREL offset 0x{ship_val:x} exceeds shipped .tls template size 0x{tls_sz:x}"),
                });
            } else if let Some(&prev_val) = tls_sym_vals.get(cand_name) {
                if prev_val == ship_val {
                    resolved += 1;
                } else {
                    mismatches.push(RefMismatchDetail {
                        offset: rel_off,
                        kind: "tls",
                        cand_sym: cand_name.to_string(),
                        shipped_rva: format!("0x{ship_val:06x}"),
                        expected_rva: Some(format!("0x{prev_val:06x}")),
                        reason: format!(
                            "inconsistent SECREL offset for `{cand_name}`: expected 0x{prev_val:x}, got 0x{ship_val:x}"
                        ),
                    });
                }
            } else {
                tls_sym_vals.insert(cand_name.to_string(), ship_val);
                resolved += 1;
            }
            continue;
        }

        // Find enclosing instruction (O(log N))
        let insn_idx = insns.partition_point(|&(ioff, _, _)| ioff <= rel_off);
        let Some(&(ioff, ilen, insn)) = insn_idx
            .checked_sub(1)
            .and_then(|i| insns.get(i))
            .filter(|&&(ioff, ilen, _)| rel_off >= ioff && rel_off < ioff + ilen)
        else {
            unresolved += 1;
            continue;
        };

        // 2. IMAGE_REL_AMD64_ADDR32NB (3) inside code (e.g. switch jtab / byte-table disp or RVA)
        if r.rel_type == IMAGE_REL_AMD64_ADDR32NB {
            let ship_rva_val = le_u32(shipped_bytes, rel_off).unwrap_or(0);
            let addend = le_i32(obj_code, rel_off).unwrap_or(0);
            if let Some(ts) = target_sym.filter(|s| !s.is_aux && s.sec == sym.sec) {
                let target_off = (ts.value as i64 + addend as i64) - start as i64;
                if target_off >= 0 {
                    let exp = shipped_rva.wrapping_add(target_off as u32);
                    if ship_rva_val == exp {
                        resolved += 1;
                    } else {
                        mismatches.push(RefMismatchDetail {
                            offset: rel_off,
                            kind: "data",
                            cand_sym: cand_name.to_string(),
                            shipped_rva: format!("0x{ship_rva_val:06x}"),
                            expected_rva: Some(format!("0x{exp:06x}")),
                            reason: format!(
                                "ADDR32NB intra-section ref expected 0x{exp:06x}, shipped has 0x{ship_rva_val:06x}"
                            ),
                        });
                    }
                    continue;
                }
            }
            // External ADDR32NB -> treat ship_rva_val as direct shipped RVA
            let def_kind = classify_shipped_target(shipped_pe, &insn, ship_rva_val, false);
            match check_symbol_against_map(
                cand_name,
                addend,
                shipped_pe,
                ship_rva_val,
                sym_map,
                def_kind,
            ) {
                SymCheck::Resolved => resolved += 1,
                SymCheck::Mismatch(k, exp, reason) => mismatches.push(RefMismatchDetail {
                    offset: rel_off,
                    kind: k,
                    cand_sym: cand_name.to_string(),
                    shipped_rva: format!("0x{ship_rva_val:06x}"),
                    expected_rva: exp.map(|e| format!("0x{e:06x}")),
                    reason,
                }),
                SymCheck::Unresolved => unresolved += 1,
            }
            continue;
        }

        // 3. REL32..REL32_5 (types 4..=9)
        let ship_disp = le_i32(shipped_bytes, rel_off).unwrap_or(0);
        let next_ip = shipped_rva.wrapping_add((ioff + ilen) as u32);
        let ship_target_rva = next_ip.wrapping_add(ship_disp as u32);
        let cand_addend = le_i32(obj_code, rel_off).unwrap_or(0);

        // Special case: `__ImageBase` -> must resolve to shipped RVA 0
        if cand_name == "__ImageBase" {
            if ship_target_rva == 0 {
                resolved += 1;
            } else {
                mismatches.push(RefMismatchDetail {
                    offset: rel_off,
                    kind: "data",
                    cand_sym: cand_name.to_string(),
                    shipped_rva: format!("0x{ship_target_rva:06x}"),
                    expected_rva: Some("0x000000".to_string()),
                    reason: format!(
                        "__ImageBase expected shipped RVA 0, got 0x{ship_target_rva:06x}"
                    ),
                });
            }
            continue;
        }

        // Path A: defined read-only constant / string in COFF object
        if let Some(ts) = target_sym.filter(|s| !s.is_aux && s.sec >= 1 && (s.sec as usize) <= coff.sections.len()) {
            let tsec = ts.sec as usize - 1;
            let data_off = (ts.value as i64 + cand_addend as i64) as isize;
            if data_off >= 0 {
                match check_coff_constant(
                    coff,
                    tsec,
                    data_off as usize,
                    cand_name,
                    &insn,
                    shipped_pe,
                    ship_target_rva,
                ) {
                    ConstCheck::Match(_) => {
                        resolved += 1;
                        continue;
                    }
                    ConstCheck::Mismatch(k) => {
                        mismatches.push(RefMismatchDetail {
                            offset: rel_off,
                            kind: k,
                            cand_sym: cand_name.to_string(),
                            shipped_rva: format!("0x{ship_target_rva:06x}"),
                            expected_rva: None,
                            reason: format!(
                                "{k} literal/constant `{cand_name}` bytes differ from shipped at 0x{ship_target_rva:06x}"
                            ),
                        });
                        continue;
                    }
                    ConstCheck::NotConstant => {}
                }
            }
        }

        // Path B: ground-truth symbol map + IAT + RTTI reverse check
        let def_kind = classify_shipped_target(
            shipped_pe,
            &insn,
            ship_target_rva,
            cand_name.starts_with("??_C@"),
        );
        match check_symbol_against_map(
            cand_name,
            cand_addend,
            shipped_pe,
            ship_target_rva,
            sym_map,
            def_kind,
        ) {
            SymCheck::Resolved => {
                resolved += 1;
                continue;
            }
            SymCheck::Mismatch(k, exp, reason) => {
                mismatches.push(RefMismatchDetail {
                    offset: rel_off,
                    kind: k,
                    cand_sym: cand_name.to_string(),
                    shipped_rva: format!("0x{ship_target_rva:06x}"),
                    expected_rva: exp.map(|e| format!("0x{e:06x}")),
                    reason,
                });
                continue;
            }
            SymCheck::Unresolved => {}
        }

        // Path C: same-TU defined function consistency (defer non-self calls so fast_reject skips them on mismatch)
        if let Some(_ts) = target_sym.filter(|s| !s.is_aux && s.sec >= 1 && (s.sym_type & 0x20) != 0)
        {
            let tidx = r.sym_idx as usize;
            if tidx == sym_idx {
                if ship_target_rva == shipped_rva {
                    resolved += 1;
                } else {
                    mismatches.push(RefMismatchDetail {
                        offset: rel_off,
                        kind: "function",
                        cand_sym: cand_name.to_string(),
                        shipped_rva: format!("0x{ship_target_rva:06x}"),
                        expected_rva: Some(format!("0x{shipped_rva:06x}")),
                        reason: format!(
                            "self-recursive TU function `{cand_name}` expected 0x{shipped_rva:06x}, shipped calls 0x{ship_target_rva:06x}"
                        ),
                    });
                }
            } else {
                pending_tu.push((tidx, ship_target_rva));
            }
            continue;
        }

        // Path D: unresolved external symbol (not in symbol map)
        unresolved += 1;
    }

    if !(fast_reject && !mismatches.is_empty()) && !pending_tu.is_empty() {
        let mut tu_cache: HashMap<(usize, u32), bool> = HashMap::new();
        for (tidx, ship_target_rva) in pending_tu {
            let ok = *tu_cache
                .entry((tidx, ship_target_rva))
                .or_insert_with(|| verify_same_tu_coff_func(coff, tidx, shipped_pe, ship_target_rva));
            if ok {
                resolved += 1;
            } else {
                // Unmatched same-TU helper not in SymbolMap: unresolved (`masked`), never `exact-refs`.
                unresolved += 1;
            }
        }
    }

    RefCheckSummary::from_counts(resolved, unresolved, mismatches)
}

/// Strictly verify every relocation in a byte-matched LTCG PE function against the shipped PE
/// and ground-truth `SymbolMap`.
pub fn verify_pe_refs(
    built_pe: &Pe64,
    built_start: u32,
    built_code: &[u8],
    info: &PeFuncRelocs,
    built_sym_map: &MsvcMap,
    shipped_pe: &Pe64,
    shipped_bytes: &[u8],
    shipped_rva: u32,
    sym_map: &SymbolMap,
) -> RefCheckSummary {
    verify_pe_refs_impl(
        built_pe,
        built_start,
        built_code,
        info,
        built_sym_map,
        shipped_pe,
        shipped_bytes,
        shipped_rva,
        sym_map,
        false,
    )
}

/// Fast-reject variant for `scan-pe`: aborts immediately on the first mismatch and defers
/// same-TU Path C checks until all Path A/B checks pass. Identical output whenever accepted.
pub fn verify_pe_refs_fast(
    built_pe: &Pe64,
    built_start: u32,
    built_code: &[u8],
    info: &PeFuncRelocs,
    built_sym_map: &MsvcMap,
    shipped_pe: &Pe64,
    shipped_bytes: &[u8],
    shipped_rva: u32,
    sym_map: &SymbolMap,
) -> RefCheckSummary {
    verify_pe_refs_impl(
        built_pe,
        built_start,
        built_code,
        info,
        built_sym_map,
        shipped_pe,
        shipped_bytes,
        shipped_rva,
        sym_map,
        true,
    )
}

fn verify_pe_refs_impl(
    built_pe: &Pe64,
    built_start: u32,
    built_code: &[u8],
    info: &PeFuncRelocs,
    built_sym_map: &MsvcMap,
    shipped_pe: &Pe64,
    shipped_bytes: &[u8],
    shipped_rva: u32,
    sym_map: &SymbolMap,
    fast_reject: bool,
) -> RefCheckSummary {
    if info.relocs.is_empty() {
        return RefCheckSummary::from_counts(0, 0, Vec::new());
    }
    let code_end = info
        .jtab
        .first()
        .map(|j| j.offset.min(built_code.len()))
        .unwrap_or(built_code.len());

    // Decode built PE instructions to map each reloc offset to its instruction & built_target_rva.
    let mut insns: Vec<(usize, usize, Instruction)> = Vec::new();
    {
        let mut dec = Decoder::with_ip(
            64,
            &built_code[..code_end],
            built_start as u64,
            DecoderOptions::NONE,
        );
        let mut insn = Instruction::default();
        while dec.can_decode() {
            dec.decode_out(&mut insn);
            let ioff = (insn.ip() - built_start as u64) as usize;
            insns.push((ioff, insn.len(), insn));
        }
    }

    let mut resolved = 0usize;
    let mut unresolved = 0usize;
    let mut mismatches: Vec<RefMismatchDetail> = Vec::new();
    let mut pending_tu: Vec<(u32, u32)> = Vec::new();
    let mut pe_tls_vals: HashMap<u32, u32> = HashMap::new(); // built_tls_off -> shipped_tls_off

    for rel in &info.relocs {
        if fast_reject && !mismatches.is_empty() {
            return RefCheckSummary::from_counts(resolved, unresolved, mismatches);
        }
        if rel.offset >= code_end || rel.offset + 4 > shipped_bytes.len() {
            continue;
        }

        // 1. Proven gs:[0x58] TLS SECREL guard: verify within shipped `.tls` bounds & consistent per built offset
        if rel.kind == PeRelocKind::TlsSecRel {
            let ship_val = le_u32(shipped_bytes, rel.offset).unwrap_or(0);
            let built_val = le_u32(built_code, rel.offset).unwrap_or(0);
            if let Some(tls_sz) = shipped_pe.tls_total_size.filter(|&s| s > 0 && ship_val.saturating_add(4) > s) {
                mismatches.push(RefMismatchDetail {
                    offset: rel.offset,
                    kind: "tls",
                    cand_sym: format!("tls+0x{built_val:x}"),
                    shipped_rva: format!("0x{ship_val:06x}"),
                    expected_rva: None,
                    reason: format!("PE TlsSecRel offset 0x{ship_val:x} exceeds shipped .tls template size 0x{tls_sz:x}"),
                });
            } else if let Some(&prev_val) = pe_tls_vals.get(&built_val) {
                if prev_val == ship_val {
                    resolved += 1;
                } else {
                    mismatches.push(RefMismatchDetail {
                        offset: rel.offset,
                        kind: "tls",
                        cand_sym: format!("tls+0x{built_val:x}"),
                        shipped_rva: format!("0x{ship_val:06x}"),
                        expected_rva: Some(format!("0x{prev_val:06x}")),
                        reason: format!(
                            "inconsistent PE TlsSecRel offset for built tls+0x{built_val:x}: expected 0x{prev_val:x}, got 0x{ship_val:x}"
                        ),
                    });
                }
            } else {
                pe_tls_vals.insert(built_val, ship_val);
                resolved += 1;
            }
            continue;
        }

        let insn_idx = insns.partition_point(|&(o, _, _)| o <= rel.offset);
        let Some(&(ioff, ilen, insn)) = insn_idx
            .checked_sub(1)
            .and_then(|i| insns.get(i))
            .filter(|&&(o, l, _)| rel.offset >= o && rel.offset < o + l)
        else {
            unresolved += 1;
            continue;
        };

        let (built_target_rva, ship_target_rva) = match rel.kind {
            PeRelocKind::RipDisp => {
                let ship_disp = le_i32(shipped_bytes, rel.offset).unwrap_or(0);
                let next_ip = shipped_rva.wrapping_add((ioff + ilen) as u32);
                (
                    insn.ip_rel_memory_address() as u32,
                    next_ip.wrapping_add(ship_disp as u32),
                )
            }
            PeRelocKind::ExtBranch => {
                let ship_disp = le_i32(shipped_bytes, rel.offset).unwrap_or(0);
                let next_ip = shipped_rva.wrapping_add((ioff + ilen) as u32);
                (
                    insn.near_branch_target() as u32,
                    next_ip.wrapping_add(ship_disp as u32),
                )
            }
            PeRelocKind::ImageBaseRva => {
                let bt = le_u32(built_code, rel.offset).unwrap_or(0);
                let st = le_u32(shipped_bytes, rel.offset).unwrap_or(0);
                if shipped_pe.section_of_rva(st).is_none() {
                    mismatches.push(RefMismatchDetail {
                        offset: rel.offset,
                        kind: "data",
                        cand_sym: built_sym_map
                            .primary_any_name_at_rva(bt)
                            .map(|s| s.to_string())
                            .unwrap_or_else(|| format!("pe:0x{bt:06x}")),
                        shipped_rva: format!("0x{st:06x}"),
                        expected_rva: None,
                        reason: format!(
                            "ImageBaseRva target 0x{st:06x} is outside shipped PE sections"
                        ),
                    });
                    continue;
                }
                (bt, st)
            }
            PeRelocKind::TlsSecRel => unreachable!(),
        };

        // Special case: `__ImageBase` (`built_target_rva == 0`)
        if built_target_rva == 0 {
            if ship_target_rva == 0 {
                resolved += 1;
            } else {
                mismatches.push(RefMismatchDetail {
                    offset: rel.offset,
                    kind: "data",
                    cand_sym: "__ImageBase".to_string(),
                    shipped_rva: format!("0x{ship_target_rva:06x}"),
                    expected_rva: Some("0x000000".to_string()),
                    reason: format!(
                        "__ImageBase expected shipped RVA 0, got 0x{ship_target_rva:06x}"
                    ),
                });
            }
            continue;
        }

        let cand_names = built_sym_map.all_names_at_rva(built_target_rva);
        let primary_name = cand_names
            .first()
            .copied()
            .unwrap_or("");

        // Path A: read-only string / constant content in built_pe .rdata
        match check_pe_constant(
            built_pe,
            built_target_rva,
            &cand_names,
            &insn,
            shipped_pe,
            ship_target_rva,
        ) {
            ConstCheck::Match(_) => {
                resolved += 1;
                continue;
            }
            ConstCheck::Mismatch(k) => {
                mismatches.push(RefMismatchDetail {
                    offset: rel.offset,
                    kind: k,
                    cand_sym: if primary_name.is_empty() {
                        format!("pe:0x{built_target_rva:06x}")
                    } else {
                        primary_name.to_string()
                    },
                    shipped_rva: format!("0x{ship_target_rva:06x}"),
                    expected_rva: None,
                    reason: format!(
                        "PE {k} constant at 0x{built_target_rva:06x} differs from shipped at 0x{ship_target_rva:06x}"
                    ),
                });
                continue;
            }
            ConstCheck::NotConstant => {}
        }

        // Path B: ground-truth symbol map + IAT + RTTI reverse check across candidate names at built_target_rva
        let def_kind = classify_shipped_target(
            shipped_pe,
            &insn,
            ship_target_rva,
            cand_names.iter().any(|n| n.starts_with("??_C@")),
        );
        let mut sym_resolved = false;
        let mut sym_mismatch: Option<RefMismatchDetail> = None;
        for &cname in &cand_names {
            match check_symbol_against_map(cname, 0, shipped_pe, ship_target_rva, sym_map, def_kind)
            {
                SymCheck::Resolved => {
                    sym_resolved = true;
                    break;
                }
                SymCheck::Mismatch(k, exp, reason) => {
                    if sym_mismatch.is_none() {
                        sym_mismatch = Some(RefMismatchDetail {
                            offset: rel.offset,
                            kind: k,
                            cand_sym: cname.to_string(),
                            shipped_rva: format!("0x{ship_target_rva:06x}"),
                            expected_rva: exp.map(|e| format!("0x{e:06x}")),
                            reason,
                        });
                    }
                }
                SymCheck::Unresolved => {}
            }
        }
        if sym_resolved {
            resolved += 1;
            continue;
        }
        if let Some(mm) = sym_mismatch {
            mismatches.push(mm);
            continue;
        }

        // Path C: same-TU compiled `.pdata` function in built_pe (defer non-self calls so fast_reject skips them on mismatch)
        if built_pe.lookup_func(built_target_rva).is_some() {
            if built_target_rva == built_start {
                if ship_target_rva == shipped_rva {
                    resolved += 1;
                } else {
                    mismatches.push(RefMismatchDetail {
                        offset: rel.offset,
                        kind: "function",
                        cand_sym: if primary_name.is_empty() {
                            format!("pe:0x{built_target_rva:06x}")
                        } else {
                            primary_name.to_string()
                        },
                        shipped_rva: format!("0x{ship_target_rva:06x}"),
                        expected_rva: Some(format!("0x{shipped_rva:06x}")),
                        reason: format!(
                            "self-recursive PE function expected 0x{shipped_rva:06x}, shipped calls 0x{ship_target_rva:06x}"
                        ),
                    });
                }
            } else {
                pending_tu.push((built_target_rva, ship_target_rva));
            }
            continue;
        }

        // Path D: unresolved external/auto-stub not yet in symbol map
        unresolved += 1;
    }

    if !(fast_reject && !mismatches.is_empty()) && !pending_tu.is_empty() {
        let mut tu_cache: HashMap<(u32, u32), bool> = HashMap::new();
        for (built_target_rva, ship_target_rva) in pending_tu {
            let ok = *tu_cache
                .entry((built_target_rva, ship_target_rva))
                .or_insert_with(|| {
                    verify_same_tu_pe_func(built_pe, built_target_rva, shipped_pe, ship_target_rva)
                });
            if ok {
                resolved += 1;
            } else {
                // Unmatched same-TU helper/boundary stub not in SymbolMap: unresolved (`masked`), never `exact-refs`.
                unresolved += 1;
            }
        }
    }

    RefCheckSummary::from_counts(resolved, unresolved, mismatches)
}

/// Filter COFF rel32-like relocation offsets, strictly rejecting any `SECREL` (type 11)
/// relocation that is NOT inside a verified `gs:[0x58]` TLS guard sequence.
pub fn filter_valid_coff_relocs(
    obj_code: &[u8],
    raw_relocs: &[CoffReloc],
    func_start: usize,
) -> Vec<usize> {
    let mut has_secrel = false;
    for r in raw_relocs {
        if r.rel_type == IMAGE_REL_AMD64_SECREL {
            let ro = r.offset as usize;
            if ro >= func_start && ro < func_start + obj_code.len() {
                has_secrel = true;
                break;
            }
        }
    }
    let tls_offsets: HashSet<usize> = if has_secrel {
        find_tls_secrel_offsets(obj_code, 0x2000)
    } else {
        HashSet::new()
    };

    raw_relocs
        .iter()
        .filter_map(|r| {
            if !is_rel32_like(r.rel_type) {
                return None;
            }
            let ro = r.offset as usize;
            if ro < func_start || ro >= func_start + obj_code.len() {
                return None;
            }
            let rel_off = ro - func_start;
            if r.rel_type == IMAGE_REL_AMD64_SECREL && !tls_offsets.contains(&rel_off) {
                return None;
            }
            Some(rel_off)
        })
        .collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn sha256_matches_nist_vectors() {
        let h1 = Sha256::new().finalize_hex();
        assert_eq!(
            h1,
            "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"
        );
        let mut s2 = Sha256::new();
        s2.update(b"abc");
        assert_eq!(
            s2.finalize_hex(),
            "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
        );
        let mut s3 = Sha256::new();
        s3.update(b"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq");
        assert_eq!(
            s3.finalize_hex(),
            "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"
        );
    }

    #[test]
    fn symbol_map_parses_rich_and_flat_formats() {
        let rich = r#"{"schema_version":1,"symbols":{"__imp_Foo":{"rva":4096,"kind":"iat"},"??_7Bar@@6B@":{"rva":"0x2000","kind":"rtti_vtable"}}}"#;
        let sm = SymbolMap::parse_json(rich).unwrap();
        assert_eq!(sm.lookup("__imp_Foo").unwrap().rva, 4096);
        assert_eq!(sm.lookup("??_7Bar@@6B@").unwrap().rva, 0x2000);
        assert_eq!(sm.rtti_at_rva(0x2000), Some("??_7Bar@@6B@"));

        let flat = r#"{"FuncA": 8192, "FuncB": "0x3000"}"#;
        let sm2 = SymbolMap::parse_json(flat).unwrap();
        assert_eq!(sm2.lookup("FuncA").unwrap().rva, 8192);
        assert_eq!(sm2.lookup("FuncB").unwrap().rva, 0x3000);
    }

    #[test]
    fn expands_msvc_rtti_digit_backreferences() {
        assert_eq!(
            expand_msvc_rtti_backrefs("??_7WideSlider@widgets@@6BISlider@1@@"),
            "??_7WideSlider@widgets@@6BISlider@widgets@@@"
        );
        assert_eq!(
            expand_msvc_rtti_backrefs("??_R4WideSlider@widgets@@6BISlider@1@@"),
            "??_R4WideSlider@widgets@@6BISlider@widgets@@@"
        );
        assert_eq!(
            expand_msvc_rtti_backrefs("??_7TextSlider@TextView@widgets@@6BISlider@2@@"),
            "??_7TextSlider@TextView@widgets@@6BISlider@widgets@@@"
        );
        assert_eq!(
            expand_msvc_rtti_backrefs("??_7CBar@A@B@@6BIFoo@12@@"),
            "??_7CBar@A@B@@6BIFoo@A@B@@@"
        );
        assert_eq!(
            expand_msvc_rtti_backrefs("??_7CSimple@@6B@"),
            "??_7CSimple@@6B@"
        );
    }

    #[test]
    fn parses_vtable_and_col_symbols() {
        assert_eq!(
            parse_vtable_or_col_symbol("??_7SwingDoor@@6B@"),
            Some((false, "SwingDoor@@".to_string(), ""))
        );
        assert_eq!(
            parse_vtable_or_col_symbol("??_7SwingDoor@@6BMovingPart@@@"),
            Some((false, "SwingDoor@@".to_string(), "MovingPart@@"))
        );
        assert_eq!(
            parse_vtable_or_col_symbol("??_R4WideSlider@widgets@@6BISlider@widgets@@@"),
            Some((
                true,
                "WideSlider@widgets@@".to_string(),
                "ISlider@widgets@@"
            ))
        );
        assert_eq!(
            parse_vtable_or_col_symbol(
                "??_7?$Action1@P6AXVItemHandle@@@ZV1@V?$Counted1@VAction@@V?$CounterBase@$00VLockPolicy@@@@@@@@6B?$CounterBase@$00VLockPolicy@@@@@"
            ),
            Some((
                false,
                "?$Action1@P6AXVItemHandle@@@ZV1@V?$Counted1@VAction@@V?$CounterBase@$00VLockPolicy@@@@@@@@".to_string(),
                "?$CounterBase@$00VLockPolicy@@@@"
            ))
        );
        assert_eq!(parse_vtable_or_col_symbol("??_R0?AVSwingDoor@@@8"), None);
    }
}
