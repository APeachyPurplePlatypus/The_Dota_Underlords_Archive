mod coff;
mod compare;
mod inventory;
mod pe;
mod refs;

use std::collections::{BTreeMap, BTreeSet, HashMap, HashSet};
use std::path::{Path, PathBuf};
use std::process;
use std::time::Instant;

use clap::{Parser, Subcommand};
use iced_x86::{Decoder, DecoderOptions, FlowControl, Formatter, Instruction, IntelFormatter, Mnemonic, Register};
use rayon::prelude::*;
use serde::Serialize;

use crate::coff::{trim_comdat_pad, Coff, CoffReloc};
use crate::compare::{
    analyze_pe_func_with_sections, compare_pe, compare_with_jtab, decode_with_text, hex_encode,
    CompareResult, PeFuncRelocs,
};
use crate::inventory::{size_band, Inventory};
use crate::pe::{ChainedFunction, MsvcMap, Pe64, RuntimeFunction, UnwindInfo};
use crate::refs::{
    coff_obj_code_sha256, filter_valid_coff_relocs, pe_obj_code_sha256, verify_coff_refs,
    verify_coff_refs_fast, verify_pe_refs, verify_pe_refs_fast, RefCheckSummary, RefMismatchDetail,
    SymbolMap,
};

#[derive(Parser)]
#[command(name = "bytematch", version, about = "Compares compiled x64 functions with a reference binary, byte by byte")]
struct Cli {
    /// Directory containing the reference binaries (default: BYTEMATCH_REFERENCE_DIR or the current directory)
    #[arg(long, global = true)]
    reference_dir: Option<String>,
    /// Directory containing the optional `symbols` and `labels` folders (default: BYTEMATCH_DATA_DIR or `data`)
    #[arg(long, global = true)]
    data_dir: Option<String>,
    #[command(subcommand)]
    cmd: Command,
}

#[derive(Subcommand)]
enum Command {
    /// Disassemble a .pdata function with call, import, string, and unwind annotations
    Disasm {
        #[arg(long)]
        module: String,
        #[arg(long, value_parser = parse_u32)]
        rva: u32,
    },
    /// Print everything known about one function: unwind data, callees, references and disassembly
    Packet {
        #[arg(long)]
        module: String,
        #[arg(long, value_parser = parse_u32)]
        rva: u32,
        #[arg(long)]
        callers: bool,
        #[arg(long)]
        json: bool,
    },
    /// Compare a function from an object file or a linked file with the reference file at --rva
    Verify {
        #[arg(long)]
        module: String,
        #[arg(long, value_parser = parse_u32)]
        rva: u32,
        #[arg(long, conflicts_with = "pe")]
        obj: Option<PathBuf>,
        #[arg(long, conflicts_with = "obj")]
        pe: Option<PathBuf>,
        #[arg(long, value_parser = parse_u32, requires = "pe")]
        pe_rva: Option<u32>,
        #[arg(long, requires = "pe")]
        map: Option<PathBuf>,
        #[arg(long)]
        sym: Option<String>,
        #[arg(long)]
        strict_refs: bool,
        #[arg(long)]
        symbols: Option<PathBuf>,
        #[arg(long)]
        json: bool,
    },
    /// Search the reference file for functions that match one or more object files
    ScanObj {
        #[arg(long)]
        module: String,
        #[arg(long, required = true, num_args = 1..)]
        obj: Vec<PathBuf>,
        #[arg(long, value_parser = parse_u32)]
        rva_min: Option<u32>,
        #[arg(long, value_parser = parse_u32)]
        rva_max: Option<u32>,
        #[arg(long, default_value_t = 16)]
        min_size: u32,
        #[arg(long, default_value_t = 4096)]
        max_size: u32,
        #[arg(long)]
        strict_refs: bool,
        #[arg(long)]
        symbols: Option<PathBuf>,
        #[arg(long)]
        json: bool,
    },
    /// Search the reference file for functions that match a linked .dll or .exe
    ScanPe {
        #[arg(long)]
        module: String,
        #[arg(long)]
        pe: PathBuf,
        #[arg(long)]
        map: Option<PathBuf>,
        #[arg(long)]
        sym_filter: Option<String>,
        #[arg(long, value_parser = parse_u32)]
        rva_min: Option<u32>,
        #[arg(long, value_parser = parse_u32)]
        rva_max: Option<u32>,
        #[arg(long, default_value_t = 16)]
        min_size: u32,
        #[arg(long, default_value_t = 4096)]
        max_size: u32,
        #[arg(long)]
        strict_refs: bool,
        #[arg(long)]
        symbols: Option<PathBuf>,
        #[arg(long)]
        json: bool,
    },
    /// Find all call and RIP-relative references to a target RVA, file offset, or ASCII string
    Xrefs {
        #[arg(long)]
        module: String,
        #[arg(long, value_parser = parse_u32)]
        target_rva: Option<u32>,
        #[arg(long, value_parser = parse_u32)]
        file_offset: Option<u32>,
        #[arg(long = "str")]
        needle: Option<String>,
        #[arg(long, default_value_t = 50)]
        limit: usize,
        #[arg(long)]
        json: bool,
    },
    /// Audit .pdata + .xdata unwind metadata across all functions in a module
    AuditPdata {
        #[arg(long)]
        module: String,
        #[arg(long)]
        json: bool,
    },
}

fn parse_u32(s: &str) -> Result<u32, String> {
    let trimmed = s.trim();
    if let Some(hex) = trimmed.strip_prefix("0x").or_else(|| trimmed.strip_prefix("0X")) {
        u32::from_str_radix(hex, 16).map_err(|e| format!("invalid hex '{s}': {e}"))
    } else {
        trimmed
            .parse::<u32>()
            .map_err(|e| format!("invalid integer '{s}': {e}"))
    }
}

fn format_annotation(pe: &Pe64, inv: &Inventory, insn: &Instruction, bytes_rva: u32) -> String {
    let _ = bytes_rva;
    let mut notes = Vec::new();
    match insn.flow_control() {
        FlowControl::Call | FlowControl::IndirectCall => {
            if insn.is_ip_rel_memory_operand() {
                let tgt = insn.ip_rel_memory_address() as u32;
                if let Some(imp) = pe.imports.get(&tgt) {
                    notes.push(format!("call imp:{imp}"));
                } else {
                    notes.push(format!("call [0x{tgt:06x}]"));
                }
            } else if matches!(
                insn.op0_kind(),
                iced_x86::OpKind::NearBranch64 | iced_x86::OpKind::NearBranch32
            ) {
                let tgt = insn.near_branch_target() as u32;
                if let Some(lbl) = inv.format_label(tgt) {
                    notes.push(format!("-> 0x{tgt:06x} [{lbl}]"));
                } else {
                    notes.push(format!("-> 0x{tgt:06x}"));
                }
            }
        }
        FlowControl::UnconditionalBranch
        | FlowControl::ConditionalBranch
        | FlowControl::IndirectBranch => {
            if insn.is_ip_rel_memory_operand() {
                let tgt = insn.ip_rel_memory_address() as u32;
                if let Some(imp) = pe.imports.get(&tgt) {
                    notes.push(format!("jmp imp:{imp}"));
                }
            } else if matches!(
                insn.op0_kind(),
                iced_x86::OpKind::NearBranch64 | iced_x86::OpKind::NearBranch32
            ) {
                let tgt = insn.near_branch_target() as u32;
                if let Some(lbl) = inv.format_label(tgt) {
                    notes.push(format!("-> 0x{tgt:06x} [{lbl}]"));
                }
            }
        }
        _ => {}
    }

    if insn.is_ip_rel_memory_operand()
        && !matches!(
            insn.flow_control(),
            FlowControl::Call | FlowControl::IndirectCall | FlowControl::IndirectBranch
        )
    {
        let tgt = insn.ip_rel_memory_address() as u32;
        if let Some(imp) = pe.imports.get(&tgt) {
            notes.push(format!("imp:{imp}"));
        } else if let Some(s) = pe.read_cstring_at_rva(tgt, 96) {
            let escaped = s.replace('\n', "\\n").replace('\r', "\\r");
            notes.push(format!("str \"{escaped}\" @ 0x{tgt:06x}"));
        } else if let Some(sec) = pe.section_of_rva(tgt) {
            notes.push(format!("{}+0x{:x} (0x{tgt:06x})", sec.name, tgt - sec.virtual_address));
        } else {
            notes.push(format!("rva 0x{tgt:06x}"));
        }
    }

    notes.join(" | ")
}

#[derive(Serialize)]
struct DisasmLine {
    rva: String,
    bytes: String,
    asm: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    note: Option<String>,
}

fn disassemble_func(pe: &Pe64, inv: &Inventory, f: RuntimeFunction) -> Result<Vec<DisasmLine>, String> {
    let code = pe
        .read_rva_bytes(f.begin, f.size() as usize)
        .ok_or_else(|| format!("function bytes out of range for 0x{:06x}", f.begin))?;
    let mut dec = Decoder::with_ip(64, code, f.begin as u64, DecoderOptions::NONE);
    let mut fmt = IntelFormatter::new();
    fmt.options_mut().set_hex_prefix("0x");
    fmt.options_mut().set_hex_suffix("");
    fmt.options_mut().set_uppercase_hex(false);
    let mut insn = Instruction::default();
    let mut text = String::new();
    let mut out = Vec::new();
    while dec.can_decode() {
        dec.decode_out(&mut insn);
        let pos = (insn.ip() as u32 - f.begin) as usize;
        let ibytes = &code[pos..pos + insn.len()];
        text.clear();
        fmt.format(&insn, &mut text);
        let note_str = format_annotation(pe, inv, &insn, f.begin);
        out.push(DisasmLine {
            rva: format!("0x{:06x}", insn.ip()),
            bytes: hex_encode(ibytes),
            asm: text.clone(),
            note: if note_str.is_empty() {
                None
            } else {
                Some(note_str)
            },
        });
    }
    Ok(out)
}

fn format_unwind_summary(uw: Option<UnwindInfo>) -> String {
    match uw {
        None => "none".to_string(),
        Some(u) => {
            let mut flags = Vec::new();
            if u.has_ehandler() {
                flags.push("EHANDLER");
            }
            if u.has_uhandler() {
                flags.push("UHANDLER");
            }
            if let Some(p) = u.chained_parent {
                flags.push("CHAININFO");
                return format!(
                    "ver={} codes={} flags=[{}] parent=0x{:06x}..0x{:06x}",
                    u.version,
                    u.count_of_codes,
                    flags.join(","),
                    p.begin,
                    p.end
                );
            }
            if flags.is_empty() {
                flags.push("NONE");
            }
            format!("ver={} codes={} flags=[{}]", u.version, u.count_of_codes, flags.join(","))
        }
    }
}

fn cmd_disasm(pe: &Pe64, inv: &Inventory, module: &str, rva: u32) -> Result<(), String> {
    let f = pe
        .lookup_func(rva)
        .ok_or_else(|| format!("rva 0x{rva:x} not in .pdata"))?;
    let meta = inv.by_rva.get(&f.begin);
    let uw = pe.unwind_info(f.unwind_rva);
    println!(
        "; {module} 0x{:06x}..0x{:06x} ({} B, band={}) cat={} cls={} unwind=[{}]",
        f.begin,
        f.end,
        f.size(),
        size_band(f.size()),
        meta.map(|m| m.cat.as_str()).unwrap_or("unknown"),
        meta.and_then(|m| m.cls.as_deref()).unwrap_or("-"),
        format_unwind_summary(uw)
    );
    for line in disassemble_func(pe, inv, f)? {
        match line.note {
            Some(n) => println!("  {}: {:<22} {:<38} ; {n}", line.rva, line.bytes, line.asm),
            None => println!("  {}: {:<22} {}", line.rva, line.bytes, line.asm),
        }
    }
    Ok(())
}

#[derive(Serialize)]
struct CalleeInfo {
    call_rva: String,
    target: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    label: Option<String>,
}

#[derive(Serialize)]
struct PacketOut {
    module: String,
    rva: String,
    rva_dec: u32,
    size: u32,
    band: &'static str,
    cat: String,
    class: Option<String>,
    unwind: String,
    is_chained_chunk: bool,
    has_eh: bool,
    has_gs_cookie: bool,
    suggested_flags: &'static str,
    callees: Vec<CalleeInfo>,
    rip_refs: Vec<String>,
    callers: Option<Vec<String>>,
    disasm: Vec<DisasmLine>,
}

fn find_callers(pe: &Pe64, inv: &Inventory, target_begin: u32) -> Vec<String> {
    let mut callers: Vec<(u32, u32)> = pe
        .pdata_funcs
        .par_iter()
        .filter_map(|f| {
            let code = pe.read_rva_bytes(f.begin, f.size() as usize)?;
            let mut dec = Decoder::with_ip(64, code, f.begin as u64, DecoderOptions::NONE);
            let mut insn = Instruction::default();
            while dec.can_decode() {
                dec.decode_out(&mut insn);
                let fc = insn.flow_control();
                if matches!(
                    fc,
                    FlowControl::Call
                        | FlowControl::UnconditionalBranch
                        | FlowControl::ConditionalBranch
                ) && matches!(
                    insn.op0_kind(),
                    iced_x86::OpKind::NearBranch64 | iced_x86::OpKind::NearBranch32
                ) {
                    let tgt = insn.near_branch_target() as u32;
                    if tgt == target_begin && f.begin != target_begin {
                        return Some((f.begin, insn.ip() as u32));
                    }
                }
            }
            None
        })
        .collect();
    callers.sort();
    callers
        .into_iter()
        .map(|(caller, site)| match inv.format_label(caller) {
            Some(lbl) => format!("0x{caller:06x} @ 0x{site:06x} [{lbl}]"),
            None => format!("0x{caller:06x} @ 0x{site:06x}"),
        })
        .collect()
}

fn cmd_packet(
    pe: &Pe64,
    inv: &Inventory,
    module: &str,
    rva: u32,
    search_callers: bool,
    json_out: bool,
) -> Result<(), String> {
    let f = pe
        .lookup_func(rva)
        .ok_or_else(|| format!("rva 0x{rva:x} not in .pdata"))?;
    let code = pe
        .read_rva_bytes(f.begin, f.size() as usize)
        .ok_or_else(|| format!("function bytes out of range for 0x{:06x}", f.begin))?;
    let meta = inv.by_rva.get(&f.begin);
    let uw = pe.unwind_info(f.unwind_rva);
    let is_chained_chunk = uw.map(|u| u.is_chained()).unwrap_or(false);
    let has_eh = uw.map(|u| u.has_ehandler() || u.has_uhandler()).unwrap_or(false);

    let mut dec = Decoder::with_ip(64, code, f.begin as u64, DecoderOptions::NONE);
    let mut insn = Instruction::default();
    let mut has_gs_cookie = false;
    let mut callees = Vec::new();
    let mut rip_refs = BTreeSet::new();

    while dec.can_decode() {
        dec.decode_out(&mut insn);
        if insn.mnemonic() == Mnemonic::Xor && insn.op1_register() == Register::RSP {
            has_gs_cookie = true;
        }
        match insn.flow_control() {
            FlowControl::Call | FlowControl::IndirectCall => {
                if insn.is_ip_rel_memory_operand() {
                    let tgt = insn.ip_rel_memory_address() as u32;
                    callees.push(CalleeInfo {
                        call_rva: format!("0x{:06x}", insn.ip()),
                        target: format!("[0x{tgt:06x}]"),
                        label: pe.imports.get(&tgt).cloned(),
                    });
                } else if matches!(
                    insn.op0_kind(),
                    iced_x86::OpKind::NearBranch64 | iced_x86::OpKind::NearBranch32
                ) {
                    let tgt = insn.near_branch_target() as u32;
                    callees.push(CalleeInfo {
                        call_rva: format!("0x{:06x}", insn.ip()),
                        target: format!("0x{tgt:06x}"),
                        label: inv.format_label(tgt),
                    });
                }
            }
            _ => {
                if insn.is_ip_rel_memory_operand() {
                    let tgt = insn.ip_rel_memory_address() as u32;
                    let desc = if let Some(imp) = pe.imports.get(&tgt) {
                        format!("0x{tgt:06x} (imp:{imp})")
                    } else if let Some(s) = pe.read_cstring_at_rva(tgt, 80) {
                        format!("0x{tgt:06x} (\"{s}\")")
                    } else if let Some(sec) = pe.section_of_rva(tgt) {
                        format!("0x{tgt:06x} ({}+0x{:x})", sec.name, tgt - sec.virtual_address)
                    } else {
                        format!("0x{tgt:06x}")
                    };
                    rip_refs.insert(desc);
                }
            }
        }
    }

    let suggested_flags = match (has_gs_cookie, has_eh) {
        (true, true) => "/O2 /GS /EHsc",
        (true, false) => "/O2 /GS",
        (false, true) => "/O2 /GS- /EHsc",
        (false, false) => "/O2 /GS-",
    };

    let callers = if search_callers {
        Some(find_callers(pe, inv, f.begin))
    } else {
        None
    };
    let disasm = disassemble_func(pe, inv, f)?;

    let pkt = PacketOut {
        module: module.to_string(),
        rva: format!("0x{:06x}", f.begin),
        rva_dec: f.begin,
        size: f.size(),
        band: size_band(f.size()),
        cat: meta.map(|m| m.cat.clone()).unwrap_or_else(|| "unattributed".into()),
        class: meta.and_then(|m| m.cls.clone()),
        unwind: format_unwind_summary(uw),
        is_chained_chunk,
        has_eh,
        has_gs_cookie,
        suggested_flags,
        callees,
        rip_refs: rip_refs.into_iter().collect(),
        callers,
        disasm,
    };

    if json_out {
        println!("{}", serde_json::to_string_pretty(&pkt).unwrap());
    } else {
        println!(
            "=== PACKET {} {} ({} B, band={}, cat={}, class={}) ===",
            pkt.module,
            pkt.rva,
            pkt.size,
            pkt.band,
            pkt.cat,
            pkt.class.as_deref().unwrap_or("-")
        );
        println!(
            "unwind: {} | gs_cookie={} eh={} chained={}",
            pkt.unwind, pkt.has_gs_cookie, pkt.has_eh, pkt.is_chained_chunk
        );
        println!("suggested flags: {}", pkt.suggested_flags);
        if !pkt.callees.is_empty() {
            println!("callees ({}):", pkt.callees.len());
            for c in &pkt.callees {
                println!(
                    "  {} -> {} {}",
                    c.call_rva,
                    c.target,
                    c.label.as_deref().unwrap_or("")
                );
            }
        }
        if !pkt.rip_refs.is_empty() {
            println!("rip_refs ({}):", pkt.rip_refs.len());
            for r in &pkt.rip_refs {
                println!("  {r}");
            }
        }
        if let Some(ref cs) = pkt.callers {
            println!("callers ({}):", cs.len());
            for c in cs.iter().take(40) {
                println!("  {c}");
            }
        }
        println!("disasm ({} insns):", pkt.disasm.len());
        for line in &pkt.disasm {
            match &line.note {
                Some(n) => println!("  {}: {:<22} {:<38} ; {n}", line.rva, line.bytes, line.asm),
                None => println!("  {}: {:<22} {}", line.rva, line.bytes, line.asm),
            }
        }
    }
    Ok(())
}

fn load_symbol_map_opt(
    data_dir: &str,
    module: &str,
    strict_refs: bool,
    symbols_path: Option<&Path>,
) -> Result<Option<SymbolMap>, String> {
    if let Some(p) = symbols_path {
        return Ok(Some(SymbolMap::load(p)?));
    }
    if strict_refs {
        let base = Path::new(module)
            .file_name()
            .and_then(|s| s.to_str())
            .unwrap_or(module);
        let default_path = Path::new(data_dir)
            .join("symbols")
            .join(format!("{base}.json"));
        return Ok(Some(SymbolMap::load(&default_path)?));
    }
    Ok(None)
}

#[derive(Serialize)]
struct VerifyOut {
    module: String,
    sym: String,
    rva: u32,
    #[serde(skip_serializing_if = "Option::is_none")]
    pe_rva: Option<String>,
    size: u32,
    obj_size: usize,
    relocs: usize,
    ref_tier: &'static str,
    refs_total: usize,
    refs_resolved: usize,
    refs_unresolved: usize,
    refs_mismatched: usize,
    obj_code_sha256: String,
    #[serde(skip_serializing_if = "Vec::is_empty")]
    ref_mismatches: Vec<RefMismatchDetail>,
    #[serde(skip_serializing_if = "Option::is_none")]
    chain_chunks: Option<Vec<String>>,
    #[serde(flatten)]
    res: CompareResult,
}

fn cmd_verify(
    pe: &Pe64,
    module: &str,
    rva: u32,
    obj_path: &PathBuf,
    sym_needle: &str,
    sym_map: Option<&SymbolMap>,
    json_out: bool,
) -> Result<i32, String> {
    let f = pe
        .lookup_func(rva)
        .ok_or_else(|| format!("rva 0x{rva:x} not in .pdata"))?;

    let coff = Coff::load(obj_path)?;
    let hits = coff.find_symbol(sym_needle);
    if hits.is_empty() {
        let stem = sym_needle.split('@').next().unwrap_or(sym_needle);
        let avail: Vec<&str> = coff
            .symbols
            .iter()
            .filter(|s| !s.is_aux && s.name.contains(stem))
            .map(|s| s.name.as_str())
            .take(10)
            .collect();
        return Err(format!("symbol not found: {sym_needle}; near hits: {avail:?}"));
    }
    if hits.len() > 1 {
        let names: Vec<&str> = hits.iter().map(|&i| coff.symbols[i].name.as_str()).collect();
        return Err(format!("ambiguous symbol, matches: {names:?}"));
    }
    let sym_idx = hits[0];
    let sym_name = coff.symbols[sym_idx].name.clone();
    let obj_sha = coff_obj_code_sha256(&coff, sym_idx);

    // Soundness rule: when `rva` belongs to a coalesced CHAININFO chain, ALWAYS verify
    // the FULL coalesced chain `[chain.begin..chain.end)` — NEVER allow a head-only match!
    let (target_begin, fsize, chain_chunks) = if let Some(chain) = pe.lookup_chain(rva) {
        let chunks = chain
            .chunks
            .iter()
            .map(|c| format!("0x{:06x}({}B)", c.begin, c.size()))
            .collect();
        (chain.begin, chain.size() as usize, Some(chunks))
    } else {
        (f.begin, f.size() as usize, None)
    };

    let (obj_code, rel32, jtab) = coff.extract_func_code(sym_idx, fsize);
    let cmp_len = if !jtab.is_empty() && jtab[0].offset == fsize && obj_code.len() > fsize {
        obj_code.len()
    } else {
        fsize
    };
    let shipped = pe
        .read_rva_bytes(target_begin, cmp_len)
        .ok_or_else(|| format!("shipped bytes unavailable for 0x{target_begin:06x}"))?;
    let mut res = compare_with_jtab(shipped, target_begin, obj_code, &rel32, &jtab);

    let ref_summary = if res.match_ok {
        if let Some(smap) = sym_map {
            let rs = verify_coff_refs(
                &coff,
                sym_idx,
                obj_code,
                jtab.first().map(|j| j.offset),
                pe,
                shipped,
                target_begin,
                smap,
            );
            if rs.refs_mismatched > 0 {
                res.match_ok = false;
            }
            rs
        } else {
            RefCheckSummary::unstrict(rel32.len())
        }
    } else {
        RefCheckSummary::unstrict(rel32.len())
    };

    let matched = res.match_ok;
    let offset_s = res.offset_s.unwrap_or(0);
    let mis_insn = res.insn;

    let out = VerifyOut {
        module: module.to_string(),
        sym: sym_name,
        rva: target_begin,
        pe_rva: None,
        size: fsize as u32,
        obj_size: obj_code.len(),
        relocs: rel32.len(),
        ref_tier: ref_summary.ref_tier,
        refs_total: ref_summary.refs_total,
        refs_resolved: ref_summary.refs_resolved,
        refs_unresolved: ref_summary.refs_unresolved,
        refs_mismatched: ref_summary.refs_mismatched,
        obj_code_sha256: obj_sha,
        ref_mismatches: ref_summary.mismatches,
        chain_chunks,
        res,
    };

    if json_out {
        println!("{}", serde_json::to_string_pretty(&out).unwrap());
    } else {
        println!("{}", serde_json::to_string_pretty(&out).unwrap());
        if !matched {
            println!("\n--- shipped context ---");
            for d in decode_with_text(shipped, 0x1000) {
                let off = d.ip - 0x1000;
                if off.abs_diff(offset_s) <= 48 {
                    let s = off as usize;
                    println!("{off:04x}: {:<18} {}", hex_encode(&shipped[s..s + d.len]), d.text);
                }
            }
            println!("\n--- obj context ---");
            let dec_o = decode_with_text(obj_code, 0x2000);
            let off_o = dec_o
                .get(mis_insn)
                .map(|d| d.ip - 0x2000)
                .unwrap_or(obj_code.len() as u64);
            for d in dec_o {
                let off = d.ip - 0x2000;
                if off.abs_diff(off_o) <= 48 {
                    let s = off as usize;
                    println!("{off:04x}: {:<18} {}", hex_encode(&obj_code[s..s + d.len]), d.text);
                }
            }
        }
    }

    Ok(if matched { 0 } else { 1 })
}

fn load_pe_symbols(
    built_pe: &Pe64,
    pe_path: &Path,
    map_path: Option<&Path>,
) -> Result<(MsvcMap, Option<String>), String> {
    if let Some(mp) = map_path {
        let mut m = MsvcMap::load(mp, built_pe.image_base)?;
        m.merge_exports(built_pe);
        return Ok((m, Some(mp.display().to_string())));
    }
    let sibling = pe_path.with_extension("map");
    if sibling.exists() {
        let mut m = MsvcMap::load(&sibling, built_pe.image_base)?;
        m.merge_exports(built_pe);
        return Ok((m, Some(sibling.display().to_string())));
    }
    Ok((MsvcMap::from_pe_exports(built_pe), None))
}

fn extract_built_pe_slice<'a>(
    built_pe: &'a Pe64,
    func_start: u32,
    func_end: u32,
) -> Option<(&'a [u8], PeFuncRelocs)> {
    let sec_end = built_pe.section_raw_end_rva(func_start).unwrap_or(func_end);
    let next_pdata = built_pe.next_pdata_rva(func_end).unwrap_or(sec_end);
    let max_tail = func_end.saturating_add(8192);
    let tail_end = next_pdata.min(sec_end).min(max_tail).max(func_end);
    let raw = built_pe.read_rva_bytes(func_start, (tail_end - func_start) as usize)?;
    let sec_ranges = built_pe.section_rva_ranges();
    let info = analyze_pe_func_with_sections(raw, func_start, func_end, tail_end, &sec_ranges);
    let cmp_bytes = raw.get(..info.cmp_len)?;
    Some((cmp_bytes, info))
}

fn cmd_verify_pe(
    shipped_pe: &Pe64,
    module: &str,
    rva: u32,
    built_pe_path: &Path,
    pe_rva_opt: Option<u32>,
    map_path: Option<&Path>,
    sym_opt: Option<&str>,
    ground_syms: Option<&SymbolMap>,
    json_out: bool,
) -> Result<i32, String> {
    let sf = shipped_pe
        .lookup_func(rva)
        .ok_or_else(|| format!("rva 0x{rva:x} not in .pdata"))?;
    let shipped_chain = shipped_pe.lookup_chain(rva);

    let built_pe = Pe64::load_path(built_pe_path)?;
    let (sym_map, _map_used) = load_pe_symbols(&built_pe, built_pe_path, map_path)?;

    let (target_pe_rva, sym_name) = match (pe_rva_opt, sym_opt) {
        (Some(prva), _) => {
            let name = sym_map
                .primary_name_at_rva(prva)
                .map(|s| s.to_string())
                .unwrap_or_else(|| format!("sub_0x{prva:06x}"));
            (prva, name)
        }
        (None, Some(needle)) => {
            let hits = sym_map.find_symbol(needle);
            if hits.is_empty() {
                let stem = needle.split('@').next().unwrap_or(needle);
                let avail: Vec<String> = sym_map
                    .symbols
                    .iter()
                    .filter(|s| s.name.contains(stem))
                    .map(|s| format!("0x{:06x}:{}", s.rva, s.name))
                    .take(10)
                    .collect();
                return Err(format!(
                    "symbol not found in PE map/exports: {needle}; near hits: {avail:?}"
                ));
            }
            if hits.len() > 1 {
                let desc: Vec<String> = hits
                    .iter()
                    .map(|s| format!("0x{:06x}:{}", s.rva, s.name))
                    .collect();
                return Err(format!("ambiguous PE symbol, matches: {desc:?}"));
            }
            (hits[0].rva, hits[0].name.clone())
        }
        (None, None) => {
            return Err(
                "with --pe, provide either --pe-rva <rva> or [--map <built.map>] --sym <substr>"
                    .into(),
            );
        }
    };

    // Build candidate (begin, end) span in built_pe: when target_pe_rva is the root of a
    // coalesced CHAININFO chain, verify the FULL coalesced function (never truncating to just
    // the head chunk, matching COFF `verify` semantics).
    let mut built_spans: Vec<(u32, u32)> = Vec::new();
    if let Some(bchain) = built_pe.lookup_chain(target_pe_rva) {
        if bchain.begin == target_pe_rva {
            built_spans.push((bchain.begin, bchain.end));
        } else if let Some(bf) = built_pe.lookup_func(target_pe_rva) {
            built_spans.push((bf.begin, bf.end));
        }
    } else if let Some(bf) = built_pe.lookup_func(target_pe_rva) {
        built_spans.push((bf.begin, bf.end));
    }
    if built_spans.is_empty() {
        // Fallback for leaf functions lacking .pdata in built PE: bound by next code symbol / .pdata / section end,
        // trimmed of trailing 0xCC padding to shipped size.
        let expected_sz = shipped_chain
            .as_ref()
            .map(|c| c.size() as usize)
            .unwrap_or(sf.size() as usize);
        let sec_end = built_pe
            .section_raw_end_rva(target_pe_rva)
            .ok_or_else(|| format!("pe-rva 0x{target_pe_rva:x} not mapped in built PE"))?;
        let next_map = sym_map.next_code_rva(target_pe_rva).unwrap_or(sec_end);
        let next_pd = built_pe
            .next_pdata_rva(target_pe_rva.saturating_add(1))
            .unwrap_or(sec_end);
        let raw_end = next_map.min(next_pd).min(sec_end);
        if raw_end <= target_pe_rva {
            return Err(format!(
                "pe-rva 0x{target_pe_rva:x} not in built PE .pdata and has empty code span"
            ));
        }
        let raw = built_pe
            .read_rva_bytes(target_pe_rva, (raw_end - target_pe_rva) as usize)
            .ok_or_else(|| format!("built PE bytes unavailable for 0x{target_pe_rva:06x}"))?;
        let trimmed = trim_comdat_pad(raw, expected_sz, true);
        built_spans.push((target_pe_rva, target_pe_rva + trimmed.len() as u32));
    }

    // Soundness rule: when `rva` belongs to a coalesced CHAININFO chain, ONLY allow verifying
    // against the FULL coalesced chain `[sc.begin..sc.end)` — NEVER fall back to head-only!
    let mut shipped_targets: Vec<(u32, u32, Option<Vec<String>>)> = Vec::new();
    if let Some(ref sc) = shipped_chain {
        let chunks = sc
            .chunks
            .iter()
            .map(|c| format!("0x{:06x}({}B)", c.begin, c.size()))
            .collect();
        shipped_targets.push((sc.begin, sc.end, Some(chunks)));
    } else {
        shipped_targets.push((sf.begin, sf.end, None));
    }

    // Evaluate all (built_span, shipped_target) pairs: stop on first match, else keep the best
    // diagnostic candidate (preferring matching size / longest matched prefix).
    let mut best: Option<(
        u32,
        u32,
        u32,
        Option<Vec<String>>,
        &[u8],
        &[u8],
        PeFuncRelocs,
        CompareResult,
    )> = None;

    'outer: for &(b_begin, b_end) in &built_spans {
        let Some((built_code, info)) = extract_built_pe_slice(&built_pe, b_begin, b_end) else {
            continue;
        };
        let b_pdata_sz = (b_end - b_begin) as usize;
        for (s_begin, s_end, s_chunks) in &shipped_targets {
            let s_pdata_sz = (s_end - s_begin) as usize;
            let cmp_len = if !info.jtab.is_empty()
                && info.jtab[0].offset == b_pdata_sz
                && built_code.len() > b_pdata_sz
                && s_pdata_sz == b_pdata_sz
            {
                built_code.len()
            } else {
                s_pdata_sz
            };
            let Some(shipped_bytes) = shipped_pe.read_rva_bytes(*s_begin, cmp_len) else {
                continue;
            };
            let res = compare_pe(shipped_bytes, *s_begin, s_pdata_sz, built_code, &info);
            if res.match_ok {
                best = Some((
                    b_begin,
                    *s_begin,
                    s_pdata_sz as u32,
                    s_chunks.clone(),
                    shipped_bytes,
                    built_code,
                    info,
                    res,
                ));
                break 'outer;
            }
            let replace = match &best {
                None => true,
                Some((_, _, prev_sz, _, _, prev_built, _, prev_res)) => {
                    let prev_same_sz = *prev_sz as usize == prev_built.len();
                    let cur_same_sz = s_pdata_sz == b_pdata_sz;
                    (cur_same_sz, res.insn) > (prev_same_sz, prev_res.insn)
                }
            };
            if replace {
                best = Some((
                    b_begin,
                    *s_begin,
                    s_pdata_sz as u32,
                    s_chunks.clone(),
                    shipped_bytes,
                    built_code,
                    info.clone(),
                    res,
                ));
            }
        }
    }

    let (b_begin, out_rva, fsize, chain_chunks, shipped_bytes, built_code, info, mut res) =
        best.ok_or_else(|| format!("failed to extract bytes for built PE 0x{target_pe_rva:06x}"))?;

    let obj_sha = pe_obj_code_sha256(built_code, b_begin, &info, &sym_map);
    let ref_summary = if res.match_ok {
        if let Some(gsym) = ground_syms {
            let rs = verify_pe_refs(
                &built_pe,
                b_begin,
                built_code,
                &info,
                &sym_map,
                shipped_pe,
                shipped_bytes,
                out_rva,
                gsym,
            );
            if rs.refs_mismatched > 0 {
                res.match_ok = false;
            }
            rs
        } else {
            RefCheckSummary::unstrict(info.relocs.len())
        }
    } else {
        RefCheckSummary::unstrict(info.relocs.len())
    };

    let matched = res.match_ok;
    let offset_s = res.offset_s.unwrap_or(0);
    let mis_insn = res.insn;

    let out = VerifyOut {
        module: module.to_string(),
        sym: sym_name,
        rva: out_rva,
        pe_rva: Some(format!("0x{b_begin:06x}")),
        size: fsize,
        obj_size: built_code.len(),
        relocs: info.relocs.len(),
        ref_tier: ref_summary.ref_tier,
        refs_total: ref_summary.refs_total,
        refs_resolved: ref_summary.refs_resolved,
        refs_unresolved: ref_summary.refs_unresolved,
        refs_mismatched: ref_summary.refs_mismatched,
        obj_code_sha256: obj_sha,
        ref_mismatches: ref_summary.mismatches,
        chain_chunks,
        res,
    };

    if json_out {
        println!("{}", serde_json::to_string_pretty(&out).unwrap());
    } else {
        println!("{}", serde_json::to_string_pretty(&out).unwrap());
        if !matched {
            println!("\n--- shipped context ---");
            for d in decode_with_text(shipped_bytes, out_rva as u64) {
                let off = d.ip - out_rva as u64;
                if off.abs_diff(offset_s) <= 48 {
                    let s = off as usize;
                    println!(
                        "{off:04x}: {:<18} {}",
                        hex_encode(&shipped_bytes[s..s + d.len]),
                        d.text
                    );
                }
            }
            println!("\n--- built pe context ---");
            let dec_o = decode_with_text(built_code, b_begin as u64);
            let off_o = dec_o
                .get(mis_insn)
                .map(|d| d.ip - b_begin as u64)
                .unwrap_or(built_code.len() as u64);
            for d in dec_o {
                let off = d.ip - b_begin as u64;
                if off.abs_diff(off_o) <= 48 {
                    let s = off as usize;
                    println!(
                        "{off:04x}: {:<18} {}",
                        hex_encode(&built_code[s..s + d.len]),
                        d.text
                    );
                }
            }
        }
    }

    Ok(if matched { 0 } else { 1 })
}

#[derive(Serialize)]
struct ScanMatch {
    obj: String,
    sym: String,
    rva: String,
    rva_dec: u32,
    size: u32,
    band: &'static str,
    cat: String,
    class: Option<String>,
    insns: usize,
    relocs: usize,
    ref_tier: &'static str,
    refs_resolved: usize,
    refs_unresolved: usize,
    #[serde(skip_serializing_if = "Option::is_none")]
    chain_root: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    chain_size: Option<u32>,
}

#[derive(Clone)]
enum ScanCandidate {
    Single(RuntimeFunction),
    Chained(ChainedFunction),
}

#[derive(Serialize)]
struct ScanSummary {
    module: String,
    obj_files: usize,
    candidate_symbols: usize,
    pdata_candidates: usize,
    symbol_matches: usize,
    unique_rvas: usize,
    unique_bytes: u64,
    elapsed_ms: u128,
    matches: Vec<ScanMatch>,
}

fn cmd_scan_obj(
    pe: &Pe64,
    inv: &Inventory,
    module: &str,
    objs: &[PathBuf],
    rva_min: Option<u32>,
    rva_max: Option<u32>,
    min_size: u32,
    max_size: u32,
    ground_syms: Option<&SymbolMap>,
    json_out: bool,
) -> Result<(), String> {
    let t0 = Instant::now();
    let mut size_map: HashMap<u32, Vec<ScanCandidate>> = HashMap::new();
    let mut pdata_candidates = 0usize;
    let chains = pe.coalesced_chains();
    let mut in_chain: HashSet<u32> = HashSet::new();
    for chain in &chains {
        for c in &chain.chunks {
            in_chain.insert(c.begin);
        }
    }
    for &f in &pe.pdata_funcs {
        if in_chain.contains(&f.begin) {
            continue;
        }
        let sz = f.size();
        if sz < min_size || sz > max_size {
            continue;
        }
        if let Some(lo) = rva_min {
            if f.begin < lo {
                continue;
            }
        }
        if let Some(hi) = rva_max {
            if f.begin > hi {
                continue;
            }
        }
        pdata_candidates += 1;
        size_map.entry(sz).or_default().push(ScanCandidate::Single(f));
    }
    for chain in chains {
        let sz = chain.size();
        if sz < min_size || sz > max_size {
            continue;
        }
        if let Some(lo) = rva_min {
            if chain.begin < lo {
                continue;
            }
        }
        if let Some(hi) = rva_max {
            if chain.begin > hi {
                continue;
            }
        }
        pdata_candidates += 1;
        size_map.entry(sz).or_default().push(ScanCandidate::Chained(chain));
    }

    let mut all_matches = Vec::new();
    let mut total_syms = 0usize;

    for obj_path in objs {
        let coff = Coff::load(obj_path)?;
        let syms = coff.func_symbols();
        total_syms += syms.len();
        let obj_label = obj_path
            .file_name()
            .and_then(|s| s.to_str())
            .unwrap_or("obj")
            .to_string();

        // Pre-compute relocs per section once so parallel workers do O(1) lookup.
        let sec_raw_relocs: Vec<Vec<CoffReloc>> =
            (0..coff.sections.len()).map(|i| coff.relocs(i)).collect();

        let obj_matches: Vec<ScanMatch> = syms
            .par_iter()
            .flat_map_iter(|&sym_idx| {
                let sym = &coff.symbols[sym_idx];
                let secidx = sym.sec as usize - 1;
                let secdata = coff.section_data(secidx);
                let start = sym.value as usize;
                let next = coff.next_symbol_offset(sym_idx);
                let end_bound = next.unwrap_or(secdata.len()).min(secdata.len());
                if start >= end_bound {
                    return Vec::new();
                }
                let raw_slice = &secdata[start..end_bound];
                let raw_len = raw_slice.len();
                let cc_tail = raw_slice.iter().rev().take_while(|&&b| b == 0xCC).count();
                let lo_sz = raw_len.saturating_sub(cc_tail).max(min_size as usize);
                let hi_sz = raw_len.min(max_size as usize);

                let full_jtab = coff.extract_jump_table_from_relocs(
                    secidx,
                    sym.sec,
                    start,
                    raw_len,
                    &sec_raw_relocs[secidx],
                );
                let mut size_pairs: Vec<(usize, usize)> = Vec::new();
                for target_sz in lo_sz..=hi_sz {
                    size_pairs.push((target_sz, target_sz));
                }
                if !full_jtab.is_empty() {
                    let jt_code_sz = full_jtab[0].offset;
                    if jt_code_sz >= min_size as usize
                        && jt_code_sz <= max_size as usize
                        && jt_code_sz < raw_len
                    {
                        size_pairs.push((jt_code_sz, raw_len));
                    }
                }

                let mut found = Vec::new();
                for (pdata_sz, cmp_len) in size_pairs {
                    let Some(cands) = size_map.get(&(pdata_sz as u32)) else {
                        continue;
                    };
                    let obj_code = trim_comdat_pad(raw_slice, cmp_len, true);
                    if obj_code.len() != cmp_len {
                        continue;
                    }
                    let jtab = coff.extract_jump_table_from_relocs(
                        secidx,
                        sym.sec,
                        start,
                        cmp_len,
                        &sec_raw_relocs[secidx],
                    );
                    let code_end = jtab.first().map(|j| j.offset).unwrap_or(cmp_len);
                    let rel32 = filter_valid_coff_relocs(
                        &obj_code[..code_end],
                        &sec_raw_relocs[secidx],
                        start,
                    );
                    for cand in cands {
                        match cand {
                            ScanCandidate::Single(f) => {
                                let Some(shipped) = pe.read_rva_bytes(f.begin, cmp_len) else {
                                    continue;
                                };
                                let res = compare_with_jtab(shipped, f.begin, obj_code, &rel32, &jtab);
                                if res.match_ok {
                                    let rs = if let Some(gsym) = ground_syms {
                                        let r = verify_coff_refs_fast(
                                            &coff,
                                            sym_idx,
                                            obj_code,
                                            jtab.first().map(|j| j.offset),
                                            pe,
                                            shipped,
                                            f.begin,
                                            gsym,
                                        );
                                        if r.refs_mismatched > 0 {
                                            continue;
                                        }
                                        r
                                    } else {
                                        RefCheckSummary::unstrict(rel32.len())
                                    };
                                    let meta = inv.by_rva.get(&f.begin);
                                    found.push(ScanMatch {
                                        obj: obj_label.clone(),
                                        sym: sym.name.split("@@").next().unwrap_or(&sym.name).to_string(),
                                        rva: format!("0x{:06x}", f.begin),
                                        rva_dec: f.begin,
                                        size: f.size(),
                                        band: size_band(f.size()),
                                        cat: meta
                                            .map(|m| m.cat.clone())
                                            .unwrap_or_else(|| "unattributed".into()),
                                        class: meta.and_then(|m| m.cls.clone()),
                                        insns: res.n_s,
                                        relocs: rel32.len(),
                                        ref_tier: rs.ref_tier,
                                        refs_resolved: rs.refs_resolved,
                                        refs_unresolved: rs.refs_unresolved,
                                        chain_root: None,
                                        chain_size: None,
                                    });
                                }
                            }
                            ScanCandidate::Chained(chain) => {
                                let Some(shipped) = pe.read_rva_bytes(chain.begin, cmp_len) else {
                                    continue;
                                };
                                let res = compare_with_jtab(shipped, chain.begin, obj_code, &rel32, &jtab);
                                if res.match_ok {
                                    let rs = if let Some(gsym) = ground_syms {
                                        let r = verify_coff_refs_fast(
                                            &coff,
                                            sym_idx,
                                            obj_code,
                                            jtab.first().map(|j| j.offset),
                                            pe,
                                            shipped,
                                            chain.begin,
                                            gsym,
                                        );
                                        if r.refs_mismatched > 0 {
                                            continue;
                                        }
                                        r
                                    } else {
                                        RefCheckSummary::unstrict(rel32.len())
                                    };
                                    let root_meta = inv.by_rva.get(&chain.begin);
                                    let root_cat = root_meta
                                        .map(|m| m.cat.clone())
                                        .unwrap_or_else(|| "unattributed".into());
                                    let root_cls = root_meta.and_then(|m| m.cls.clone());
                                    let root_str = format!("0x{:06x}", chain.begin);
                                    let csz = chain.size();
                                    let sym_short = sym.name.split("@@").next().unwrap_or(&sym.name).to_string();
                                    for &chunk in &chain.chunks {
                                        let meta = inv.by_rva.get(&chunk.begin);
                                        let cat = meta
                                            .map(|m| m.cat.clone())
                                            .filter(|c| c != "unattributed")
                                            .unwrap_or_else(|| root_cat.clone());
                                        let cls = meta
                                            .and_then(|m| m.cls.clone())
                                            .or_else(|| root_cls.clone());
                                        found.push(ScanMatch {
                                            obj: obj_label.clone(),
                                            sym: sym_short.clone(),
                                            rva: format!("0x{:06x}", chunk.begin),
                                            rva_dec: chunk.begin,
                                            size: chunk.size(),
                                            band: size_band(chunk.size()),
                                            cat,
                                            class: cls,
                                            insns: res.n_s,
                                            relocs: rel32.len(),
                                            ref_tier: rs.ref_tier,
                                            refs_resolved: rs.refs_resolved,
                                            refs_unresolved: rs.refs_unresolved,
                                            chain_root: Some(root_str.clone()),
                                            chain_size: Some(csz),
                                        });
                                    }
                                }
                            }
                        }
                    }
                }
                found
            })
            .collect();

        all_matches.extend(obj_matches);
    }

    all_matches.sort_by(|a, b| (a.rva_dec, &a.sym).cmp(&(b.rva_dec, &b.sym)));
    let mut seen = BTreeSet::new();
    let mut uniq_bytes = 0u64;
    for m in &all_matches {
        if seen.insert(m.rva_dec) {
            uniq_bytes += m.size as u64;
        }
    }

    let summary = ScanSummary {
        module: module.to_string(),
        obj_files: objs.len(),
        candidate_symbols: total_syms,
        pdata_candidates,
        symbol_matches: all_matches.len(),
        unique_rvas: seen.len(),
        unique_bytes: uniq_bytes,
        elapsed_ms: t0.elapsed().as_millis(),
        matches: all_matches,
    };

    if json_out {
        println!("{}", serde_json::to_string_pretty(&summary).unwrap());
    } else {
        println!(
            "scan-obj {} ({} obj(s), {} syms vs {} .pdata candidates) in {} ms -> {} symbol hits, {} unique RVAs ({} B)",
            summary.module,
            summary.obj_files,
            summary.candidate_symbols,
            summary.pdata_candidates,
            summary.elapsed_ms,
            summary.symbol_matches,
            summary.unique_rvas,
            summary.unique_bytes
        );
        for m in &summary.matches {
            println!(
                "  {} {:4}B [{}] {:<12} {}",
                m.rva, m.size, m.band, m.cat, m.sym
            );
        }
    }
    Ok(())
}

#[derive(Serialize)]
struct PeScanMatch {
    pe: String,
    pe_rva: String,
    pe_rva_dec: u32,
    sym: String,
    rva: String,
    rva_dec: u32,
    size: u32,
    band: &'static str,
    cat: String,
    class: Option<String>,
    insns: usize,
    relocs: usize,
    ref_tier: &'static str,
    refs_resolved: usize,
    refs_unresolved: usize,
    #[serde(skip_serializing_if = "Option::is_none")]
    chain_root: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    chain_size: Option<u32>,
}

#[derive(Serialize)]
struct PeScanSummary {
    module: String,
    pe_file: String,
    #[serde(skip_serializing_if = "Option::is_none")]
    map_file: Option<String>,
    candidate_funcs: usize,
    pdata_candidates: usize,
    symbol_matches: usize,
    unique_rvas: usize,
    unique_bytes: u64,
    elapsed_ms: u128,
    matches: Vec<PeScanMatch>,
}

struct BuiltPeFunc {
    begin: u32,
    end: u32,
    sym: String,
}

fn cmd_scan_pe(
    shipped_pe: &Pe64,
    inv: &Inventory,
    module: &str,
    built_pe_path: &Path,
    map_path: Option<&Path>,
    sym_filter: Option<&str>,
    rva_min: Option<u32>,
    rva_max: Option<u32>,
    min_size: u32,
    max_size: u32,
    ground_syms: Option<&SymbolMap>,
    json_out: bool,
) -> Result<(), String> {
    let t0 = Instant::now();
    let mut size_map: HashMap<u32, Vec<ScanCandidate>> = HashMap::new();
    let mut pdata_candidates = 0usize;
    let shipped_chains = shipped_pe.coalesced_chains();
    let mut in_shipped_chain: HashSet<u32> = HashSet::new();
    for chain in &shipped_chains {
        for c in &chain.chunks {
            in_shipped_chain.insert(c.begin);
        }
    }
    for &f in &shipped_pe.pdata_funcs {
        if in_shipped_chain.contains(&f.begin) {
            continue;
        }
        let sz = f.size();
        if sz < min_size || sz > max_size {
            continue;
        }
        if let Some(lo) = rva_min {
            if f.begin < lo {
                continue;
            }
        }
        if let Some(hi) = rva_max {
            if f.begin > hi {
                continue;
            }
        }
        pdata_candidates += 1;
        size_map.entry(sz).or_default().push(ScanCandidate::Single(f));
    }
    for chain in shipped_chains {
        let sz = chain.size();
        if sz < min_size || sz > max_size {
            continue;
        }
        if let Some(lo) = rva_min {
            if chain.begin < lo {
                continue;
            }
        }
        if let Some(hi) = rva_max {
            if chain.begin > hi {
                continue;
            }
        }
        pdata_candidates += 1;
        size_map
            .entry(sz)
            .or_default()
            .push(ScanCandidate::Chained(chain));
    }

    let built_pe = Pe64::load_path(built_pe_path)?;
    let (sym_map, map_used) = load_pe_symbols(&built_pe, built_pe_path, map_path)?;
    let pe_label = built_pe_path
        .file_name()
        .and_then(|s| s.to_str())
        .unwrap_or("pe")
        .to_string();

    // Collect coalesced chains and standalone .pdata functions from built_pe.
    let mut in_chain: HashSet<u32> = HashSet::new();
    let mut raw_funcs: Vec<(u32, u32)> = Vec::new();
    for chain in built_pe.coalesced_chains() {
        for c in &chain.chunks {
            in_chain.insert(c.begin);
        }
        raw_funcs.push((chain.begin, chain.end));
    }
    for &f in &built_pe.pdata_funcs {
        if in_chain.contains(&f.begin) {
            continue;
        }
        let is_child = built_pe
            .unwind_info(f.unwind_rva)
            .map(|u| u.is_chained())
            .unwrap_or(false);
        if is_child {
            continue;
        }
        raw_funcs.push((f.begin, f.end));
    }
    raw_funcs.sort_unstable();

    let mut built_funcs: Vec<BuiltPeFunc> = Vec::new();
    for (begin, end) in raw_funcs {
        let sz = end.saturating_sub(begin);
        if sz < min_size || sz > max_size {
            continue;
        }
        let names = sym_map.names_at_rva(begin);
        let sym = if let Some(filt) = sym_filter {
            let Some(matched_name) = names.iter().find(|n| n.contains(filt)) else {
                continue;
            };
            (*matched_name).to_string()
        } else {
            names
                .first()
                .map(|s| (*s).to_string())
                .unwrap_or_else(|| format!("sub_0x{begin:06x}"))
        };
        built_funcs.push(BuiltPeFunc { begin, end, sym });
    }

    let candidate_funcs = built_funcs.len();

    let mut all_matches: Vec<PeScanMatch> = built_funcs
        .par_iter()
        .flat_map_iter(|bf| {
            let pdata_sz = bf.end - bf.begin;
            let Some(cands) = size_map.get(&pdata_sz) else {
                return Vec::new();
            };
            let Some((built_code, info)) = extract_built_pe_slice(&built_pe, bf.begin, bf.end) else {
                return Vec::new();
            };
            let cmp_len = built_code.len();
            let pe_rva_str = format!("0x{:06x}", bf.begin);
            let mut found = Vec::new();
            for cand in cands {
                match cand {
                    ScanCandidate::Single(f) => {
                        let Some(shipped) = shipped_pe.read_rva_bytes(f.begin, cmp_len) else {
                            continue;
                        };
                        let res = compare_pe(shipped, f.begin, f.size() as usize, built_code, &info);
                        if res.match_ok {
                            let rs = if let Some(gsym) = ground_syms {
                                let r = verify_pe_refs_fast(
                                    &built_pe,
                                    bf.begin,
                                    built_code,
                                    &info,
                                    &sym_map,
                                    shipped_pe,
                                    shipped,
                                    f.begin,
                                    gsym,
                                );
                                if r.refs_mismatched > 0 {
                                    continue;
                                }
                                r
                            } else {
                                RefCheckSummary::unstrict(info.relocs.len())
                            };
                            let meta = inv.by_rva.get(&f.begin);
                            found.push(PeScanMatch {
                                pe: pe_label.clone(),
                                pe_rva: pe_rva_str.clone(),
                                pe_rva_dec: bf.begin,
                                sym: bf.sym.clone(),
                                rva: format!("0x{:06x}", f.begin),
                                rva_dec: f.begin,
                                size: f.size(),
                                band: size_band(f.size()),
                                cat: meta
                                    .map(|m| m.cat.clone())
                                    .unwrap_or_else(|| "unattributed".into()),
                                class: meta.and_then(|m| m.cls.clone()),
                                insns: res.n_s,
                                relocs: info.relocs.len(),
                                ref_tier: rs.ref_tier,
                                refs_resolved: rs.refs_resolved,
                                refs_unresolved: rs.refs_unresolved,
                                chain_root: None,
                                chain_size: None,
                            });
                        }
                    }
                    ScanCandidate::Chained(chain) => {
                        let Some(shipped) = shipped_pe.read_rva_bytes(chain.begin, cmp_len) else {
                            continue;
                        };
                        let res = compare_pe(
                            shipped,
                            chain.begin,
                            chain.size() as usize,
                            built_code,
                            &info,
                        );
                        if res.match_ok {
                            let rs = if let Some(gsym) = ground_syms {
                                let r = verify_pe_refs_fast(
                                    &built_pe,
                                    bf.begin,
                                    built_code,
                                    &info,
                                    &sym_map,
                                    shipped_pe,
                                    shipped,
                                    chain.begin,
                                    gsym,
                                );
                                if r.refs_mismatched > 0 {
                                    continue;
                                }
                                r
                            } else {
                                RefCheckSummary::unstrict(info.relocs.len())
                            };
                            let root_meta = inv.by_rva.get(&chain.begin);
                            let root_cat = root_meta
                                .map(|m| m.cat.clone())
                                .unwrap_or_else(|| "unattributed".into());
                            let root_cls = root_meta.and_then(|m| m.cls.clone());
                            let root_str = format!("0x{:06x}", chain.begin);
                            let csz = chain.size();
                            for &chunk in &chain.chunks {
                                let meta = inv.by_rva.get(&chunk.begin);
                                let cat = meta
                                    .map(|m| m.cat.clone())
                                    .filter(|c| c != "unattributed")
                                    .unwrap_or_else(|| root_cat.clone());
                                let cls = meta
                                    .and_then(|m| m.cls.clone())
                                    .or_else(|| root_cls.clone());
                                found.push(PeScanMatch {
                                    pe: pe_label.clone(),
                                    pe_rva: pe_rva_str.clone(),
                                    pe_rva_dec: bf.begin,
                                    sym: bf.sym.clone(),
                                    rva: format!("0x{:06x}", chunk.begin),
                                    rva_dec: chunk.begin,
                                    size: chunk.size(),
                                    band: size_band(chunk.size()),
                                    cat,
                                    class: cls,
                                    insns: res.n_s,
                                    relocs: info.relocs.len(),
                                    ref_tier: rs.ref_tier,
                                    refs_resolved: rs.refs_resolved,
                                    refs_unresolved: rs.refs_unresolved,
                                    chain_root: Some(root_str.clone()),
                                    chain_size: Some(csz),
                                });
                            }
                        }
                    }
                }
            }
            found
        })
        .collect();

    all_matches.sort_by(|a, b| (a.rva_dec, a.pe_rva_dec, &a.sym).cmp(&(b.rva_dec, b.pe_rva_dec, &b.sym)));
    let mut seen = BTreeSet::new();
    let mut uniq_bytes = 0u64;
    for m in &all_matches {
        if seen.insert(m.rva_dec) {
            uniq_bytes += m.size as u64;
        }
    }

    let summary = PeScanSummary {
        module: module.to_string(),
        pe_file: pe_label,
        map_file: map_used,
        candidate_funcs,
        pdata_candidates,
        symbol_matches: all_matches.len(),
        unique_rvas: seen.len(),
        unique_bytes: uniq_bytes,
        elapsed_ms: t0.elapsed().as_millis(),
        matches: all_matches,
    };

    if json_out {
        println!("{}", serde_json::to_string_pretty(&summary).unwrap());
    } else {
        println!(
            "scan-pe {} ({}, {} funcs vs {} .pdata candidates) in {} ms -> {} hits, {} unique RVAs ({} B)",
            summary.module,
            summary.pe_file,
            summary.candidate_funcs,
            summary.pdata_candidates,
            summary.elapsed_ms,
            summary.symbol_matches,
            summary.unique_rvas,
            summary.unique_bytes
        );
        for m in &summary.matches {
            println!(
                "  {} {:4}B [{}] {:<12} pe:{} {}",
                m.rva, m.size, m.band, m.cat, m.pe_rva, m.sym
            );
        }
    }
    Ok(())
}

#[derive(Serialize)]
struct XrefHit {
    caller_rva: String,
    caller_size: u32,
    insn_rva: String,
    target_rva: String,
    kind: &'static str,
    label: Option<String>,
}

fn find_string_rvas(pe: &Pe64, needle: &str) -> Vec<(u32, String)> {
    let nb = needle.as_bytes();
    if nb.is_empty() {
        return Vec::new();
    }
    let mut out = Vec::new();
    for s in &pe.sections {
        if (s.characteristics & 0x2000_0000) != 0 {
            // Skip .text code when hunting string literals unless needed? Include .rdata/.data primarily.
        }
        let start = s.raw_ptr as usize;
        let end = (start + s.raw_size as usize).min(pe.data.len());
        let slice = &pe.data[start..end];
        let mut pos = 0usize;
        while let Some(found) = slice[pos..].windows(nb.len()).position(|w| w == nb) {
            let abs = start + pos + found;
            // Walk back to start of C-string (up to 256 bytes)
            let mut str_start = abs;
            let limit = abs.saturating_sub(256).max(start);
            while str_start > limit && pe.data[str_start - 1] >= 0x20 && pe.data[str_start - 1] < 0x7f {
                str_start -= 1;
            }
            if let Some(rva) = pe.offset_to_rva(str_start as u32) {
                if let Some(text) = pe.read_cstring_at_rva(rva, 256) {
                    if !out.iter().any(|(r, _)| *r == rva) {
                        out.push((rva, text));
                    }
                }
            }
            pos += found + nb.len();
        }
    }
    out
}

fn cmd_xrefs(
    pe: &Pe64,
    inv: &Inventory,
    module: &str,
    target_rva: Option<u32>,
    file_offset: Option<u32>,
    needle: Option<&str>,
    limit: usize,
    json_out: bool,
) -> Result<(), String> {
    let t0 = Instant::now();
    let mut targets: BTreeMap<u32, String> = BTreeMap::new();
    if let Some(r) = target_rva {
        targets.insert(r, inv.format_label(r).unwrap_or_else(|| format!("0x{r:06x}")));
    }
    if let Some(fo) = file_offset {
        let r = pe
            .offset_to_rva(fo)
            .ok_or_else(|| format!("file offset 0x{fo:x} is not mapped in any section"))?;
        targets.insert(r, format!("file:0x{fo:x}"));
    }
    if let Some(s) = needle {
        for (r, full) in find_string_rvas(pe, s) {
            targets.insert(r, format!("\"{full}\""));
        }
    }
    if targets.is_empty() {
        return Err("provide --target-rva, --file-offset, or --str (or no string matches found)".into());
    }

    let mut hits: Vec<(u32, u32, u32, u32, &'static str)> = pe
        .pdata_funcs
        .par_iter()
        .flat_map_iter(|f| {
            let Some(code) = pe.read_rva_bytes(f.begin, f.size() as usize) else {
                return Vec::new();
            };
            let mut dec = Decoder::with_ip(64, code, f.begin as u64, DecoderOptions::NONE);
            let mut insn = Instruction::default();
            let mut local = Vec::new();
            while dec.can_decode() {
                dec.decode_out(&mut insn);
                if matches!(
                    insn.flow_control(),
                    FlowControl::Call
                        | FlowControl::UnconditionalBranch
                        | FlowControl::ConditionalBranch
                ) && matches!(
                    insn.op0_kind(),
                    iced_x86::OpKind::NearBranch64 | iced_x86::OpKind::NearBranch32
                ) {
                    let tgt = insn.near_branch_target() as u32;
                    if targets.contains_key(&tgt) {
                        let kind = if insn.flow_control() == FlowControl::Call {
                            "call"
                        } else {
                            "branch"
                        };
                        local.push((f.begin, f.size(), insn.ip() as u32, tgt, kind));
                    }
                }
                if insn.is_ip_rel_memory_operand() {
                    let tgt = insn.ip_rel_memory_address() as u32;
                    if targets.contains_key(&tgt) {
                        local.push((f.begin, f.size(), insn.ip() as u32, tgt, "rip_mem"));
                    }
                }
            }
            local
        })
        .collect();

    hits.sort();
    let total_hits = hits.len();
    let out_hits: Vec<XrefHit> = hits
        .into_iter()
        .take(limit)
        .map(|(caller, csz, site, tgt, kind)| XrefHit {
            caller_rva: format!("0x{caller:06x}"),
            caller_size: csz,
            insn_rva: format!("0x{site:06x}"),
            target_rva: format!("0x{tgt:06x}"),
            kind,
            label: inv.format_label(caller),
        })
        .collect();

    if json_out {
        println!("{}", serde_json::to_string_pretty(&out_hits).unwrap());
    } else {
        println!(
            "xrefs {module}: {} targets, {} total hits (showing {}, {} ms)",
            targets.len(),
            total_hits,
            out_hits.len(),
            t0.elapsed().as_millis()
        );
        for (r, desc) in targets.iter().take(10) {
            println!("  target 0x{r:06x}: {desc}");
        }
        for h in &out_hits {
            println!(
                "  {} ({:5}B) @ {} {:<7} -> {} {}",
                h.caller_rva,
                h.caller_size,
                h.insn_rva,
                h.kind,
                h.target_rva,
                h.label.as_deref().unwrap_or("")
            );
        }
    }
    Ok(())
}

#[derive(Serialize)]
struct AuditSummary {
    module: String,
    total_pdata: usize,
    standalone: usize,
    chained_chunks: usize,
    ehandler: usize,
    uhandler: usize,
    missing_unwind: usize,
    elapsed_ms: u128,
    chained_by_band: BTreeMap<String, usize>,
}

fn cmd_audit_pdata(pe: &Pe64, module: &str, json_out: bool) -> Result<(), String> {
    let t0 = Instant::now();
    let flags: Vec<(u32, Option<UnwindInfo>)> = pe
        .pdata_funcs
        .par_iter()
        .map(|f| (f.size(), pe.unwind_info(f.unwind_rva)))
        .collect();

    let mut standalone = 0usize;
    let mut chained_chunks = 0usize;
    let mut ehandler = 0usize;
    let mut uhandler = 0usize;
    let mut missing_unwind = 0usize;
    let mut chained_by_band: BTreeMap<String, usize> = BTreeMap::new();

    for (sz, uw) in &flags {
        match uw {
            None => missing_unwind += 1,
            Some(u) => {
                if u.has_ehandler() {
                    ehandler += 1;
                }
                if u.has_uhandler() {
                    uhandler += 1;
                }
                if u.is_chained() {
                    chained_chunks += 1;
                    *chained_by_band
                        .entry(size_band(*sz).to_string())
                        .or_insert(0) += 1;
                } else {
                    standalone += 1;
                }
            }
        }
    }

    let out = AuditSummary {
        module: module.to_string(),
        total_pdata: pe.pdata_funcs.len(),
        standalone,
        chained_chunks,
        ehandler,
        uhandler,
        missing_unwind,
        elapsed_ms: t0.elapsed().as_millis(),
        chained_by_band,
    };

    if json_out {
        println!("{}", serde_json::to_string_pretty(&out).unwrap());
    } else {
        println!(
            "audit-pdata {} ({} ms): total={} standalone={} chained={} ehandler={} uhandler={} missing={}",
            out.module,
            out.elapsed_ms,
            out.total_pdata,
            out.standalone,
            out.chained_chunks,
            out.ehandler,
            out.uhandler,
            out.missing_unwind
        );
        if !out.chained_by_band.is_empty() {
            println!("  chained by band: {:?}", out.chained_by_band);
        }
    }
    Ok(())
}

fn default_data_dir() -> PathBuf {
    match std::env::var("BYTEMATCH_DATA_DIR") {
        Ok(val) if !val.trim().is_empty() => PathBuf::from(val),
        _ => PathBuf::from("data"),
    }
}

fn main() {
    let cli = Cli::parse();
    let data_dir = cli.data_dir.map(PathBuf::from).unwrap_or_else(default_data_dir);
    let data_dir_str = data_dir.to_string_lossy().into_owned();
    let reference_dir = cli.reference_dir.unwrap_or_else(pe::default_reference_dir);
    let res: Result<i32, String> = match &cli.cmd {
        Command::Disasm { module, rva } => {
            let pe = Pe64::load_module(&reference_dir, module).unwrap_or_else(|e| die(&e));
            let inv = Inventory::load(&data_dir_str, module).unwrap_or_else(|e| die(&e));
            cmd_disasm(&pe, &inv, module, *rva).map(|()| 0)
        }
        Command::Packet {
            module,
            rva,
            callers,
            json,
        } => {
            let pe = Pe64::load_module(&reference_dir, module).unwrap_or_else(|e| die(&e));
            let inv = Inventory::load(&data_dir_str, module).unwrap_or_else(|e| die(&e));
            cmd_packet(&pe, &inv, module, *rva, *callers, *json).map(|()| 0)
        }
        Command::Verify {
            module,
            rva,
            obj,
            pe,
            pe_rva,
            map,
            sym,
            strict_refs,
            symbols,
            json,
        } => {
            let shipped = Pe64::load_module(&reference_dir, module).unwrap_or_else(|e| die(&e));
            let ground_syms = load_symbol_map_opt(&data_dir_str, module, *strict_refs, symbols.as_deref())
                .unwrap_or_else(|e| die(&e));
            match (obj, pe) {
                (Some(obj_path), None) => {
                    let sym_str = sym
                        .as_deref()
                        .ok_or_else(|| "with --obj, --sym <substr> is required".to_string());
                    sym_str.and_then(|s| {
                        cmd_verify(&shipped, module, *rva, obj_path, s, ground_syms.as_ref(), *json)
                    })
                }
                (None, Some(pe_path)) => cmd_verify_pe(
                    &shipped,
                    module,
                    *rva,
                    pe_path,
                    *pe_rva,
                    map.as_deref(),
                    sym.as_deref(),
                    ground_syms.as_ref(),
                    *json,
                ),
                (None, None) => Err("provide either --obj <file.obj> or --pe <built.dll>".into()),
                (Some(_), Some(_)) => Err("--obj and --pe are mutually exclusive".into()),
            }
        }
        Command::ScanObj {
            module,
            obj,
            rva_min,
            rva_max,
            min_size,
            max_size,
            strict_refs,
            symbols,
            json,
        } => {
            let pe = Pe64::load_module(&reference_dir, module).unwrap_or_else(|e| die(&e));
            let inv = Inventory::load(&data_dir_str, module).unwrap_or_else(|e| die(&e));
            let ground_syms = load_symbol_map_opt(&data_dir_str, module, *strict_refs, symbols.as_deref())
                .unwrap_or_else(|e| die(&e));
            cmd_scan_obj(
                &pe,
                &inv,
                module,
                obj,
                *rva_min,
                *rva_max,
                *min_size,
                *max_size,
                ground_syms.as_ref(),
                *json,
            )
            .map(|()| 0)
        }
        Command::ScanPe {
            module,
            pe: built_pe_path,
            map,
            sym_filter,
            rva_min,
            rva_max,
            min_size,
            max_size,
            strict_refs,
            symbols,
            json,
        } => {
            let shipped = Pe64::load_module(&reference_dir, module).unwrap_or_else(|e| die(&e));
            let inv = Inventory::load(&data_dir_str, module).unwrap_or_else(|e| die(&e));
            let ground_syms = load_symbol_map_opt(&data_dir_str, module, *strict_refs, symbols.as_deref())
                .unwrap_or_else(|e| die(&e));
            cmd_scan_pe(
                &shipped,
                &inv,
                module,
                built_pe_path,
                map.as_deref(),
                sym_filter.as_deref(),
                *rva_min,
                *rva_max,
                *min_size,
                *max_size,
                ground_syms.as_ref(),
                *json,
            )
            .map(|()| 0)
        }
        Command::Xrefs {
            module,
            target_rva,
            file_offset,
            needle,
            limit,
            json,
        } => {
            let pe = Pe64::load_module(&reference_dir, module).unwrap_or_else(|e| die(&e));
            let inv = Inventory::load(&data_dir_str, module).unwrap_or_else(|e| die(&e));
            cmd_xrefs(
                &pe,
                &inv,
                module,
                *target_rva,
                *file_offset,
                needle.as_deref(),
                *limit,
                *json,
            )
            .map(|()| 0)
        }
        Command::AuditPdata { module, json } => {
            let pe = Pe64::load_module(&reference_dir, module).unwrap_or_else(|e| die(&e));
            cmd_audit_pdata(&pe, module, *json).map(|()| 0)
        }
    };

    match res {
        Ok(code) => process::exit(code),
        Err(e) => die(&e),
    }
}

fn die(msg: &str) -> ! {
    eprintln!("error: {msg}");
    process::exit(1)
}
