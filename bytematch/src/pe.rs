use std::collections::{HashMap, HashSet};
use std::fs;
use std::path::Path;

use crate::coff::has_skipped_prefix;

/// Directory searched for reference binaries when `--reference-dir` is not given.
pub fn default_reference_dir() -> String {
    match std::env::var("BYTEMATCH_REFERENCE_DIR") {
        Ok(val) if !val.trim().is_empty() => val,
        _ => ".".to_string(),
    }
}

#[derive(Clone, Debug)]
pub struct Section {
    pub name: String,
    pub virtual_size: u32,
    pub virtual_address: u32,
    pub raw_size: u32,
    pub raw_ptr: u32,
    pub characteristics: u32,
}

#[derive(Clone, Copy, Debug)]
pub struct RuntimeFunction {
    pub begin: u32,
    pub end: u32,
    pub unwind_rva: u32,
}

impl RuntimeFunction {
    pub fn size(self) -> u32 {
        self.end - self.begin
    }
}

#[derive(Clone, Debug)]
pub struct ChainedFunction {
    pub begin: u32,
    pub end: u32,
    pub chunks: Vec<RuntimeFunction>,
}

impl ChainedFunction {
    pub fn size(&self) -> u32 {
        self.end - self.begin
    }
}

#[derive(Clone, Copy, Debug)]
pub struct UnwindInfo {
    pub version: u8,
    pub flags: u8,
    pub count_of_codes: u8,
    pub chained_parent: Option<RuntimeFunction>,
}

impl UnwindInfo {
    pub fn has_ehandler(self) -> bool {
        (self.flags & 0x01) != 0
    }
    pub fn has_uhandler(self) -> bool {
        (self.flags & 0x02) != 0
    }
    pub fn is_chained(self) -> bool {
        (self.flags & 0x04) != 0
    }
}

#[allow(dead_code)]
pub struct Pe64 {
    pub data: Vec<u8>,
    pub image_base: u64,
    pub size_of_headers: u32,
    pub linker_major: u8,
    pub linker_minor: u8,
    pub timestamp: u32,
    pub sections: Vec<Section>,
    pub pdata_funcs: Vec<RuntimeFunction>,
    pub chains: Vec<ChainedFunction>,
    pub imports: HashMap<u32, String>,
    pub exports: Vec<(u32, String)>,
    pub base_relocs: HashSet<u32>,
    pub tls_total_size: Option<u32>,
    pub tls_index_rva: Option<u32>,
}

pub fn le_i32(d: &[u8], off: usize) -> Result<i32, String> {
    let b = d
        .get(off..off + 4)
        .ok_or_else(|| format!("out-of-bounds i32 at {off:#x}"))?;
    Ok(i32::from_le_bytes([b[0], b[1], b[2], b[3]]))
}

pub fn le_u16(d: &[u8], off: usize) -> Result<u16, String> {
    let b = d
        .get(off..off + 2)
        .ok_or_else(|| format!("out-of-bounds u16 at {off:#x}"))?;
    Ok(u16::from_le_bytes([b[0], b[1]]))
}

pub fn le_u32(d: &[u8], off: usize) -> Result<u32, String> {
    let b = d
        .get(off..off + 4)
        .ok_or_else(|| format!("out-of-bounds u32 at {off:#x}"))?;
    Ok(u32::from_le_bytes([b[0], b[1], b[2], b[3]]))
}

pub fn le_u64(d: &[u8], off: usize) -> Result<u64, String> {
    let b = d
        .get(off..off + 8)
        .ok_or_else(|| format!("out-of-bounds u64 at {off:#x}"))?;
    Ok(u64::from_le_bytes([
        b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7],
    ]))
}

fn read_zstr(d: &[u8], off: usize, max_len: usize) -> String {
    let slice = &d[off.min(d.len())..(off + max_len).min(d.len())];
    let end = slice.iter().position(|&b| b == 0).unwrap_or(slice.len());
    String::from_utf8_lossy(&slice[..end]).into_owned()
}

impl Pe64 {
    pub fn load_path<P: AsRef<Path>>(path: P) -> Result<Self, String> {
        let p = path.as_ref();
        let data = fs::read(p)
            .map_err(|e| format!("failed to read PE {}: {e}", p.display()))?;
        Self::parse(data)
    }

    pub fn load_module(reference_dir: &str, module: &str) -> Result<Self, String> {
        let p = Path::new(module);
        let full = if p.is_absolute() || p.exists() {
            p.to_path_buf()
        } else {
            Path::new(reference_dir).join(module)
        };
        Self::load_path(&full)
    }

    pub fn parse(data: Vec<u8>) -> Result<Self, String> {
        if data.get(0..2) != Some(b"MZ") {
            return Err("invalid DOS signature (expected MZ)".into());
        }
        let pe_off = le_u32(&data, 0x3c)? as usize;
        if data.get(pe_off..pe_off + 4) != Some(b"PE\0\0") {
            return Err("invalid PE signature".into());
        }
        let coff_off = pe_off + 4;
        let num_sections = le_u16(&data, coff_off + 2)? as usize;
        let timestamp = le_u32(&data, coff_off + 4)?;
        let opt_hdr_size = le_u16(&data, coff_off + 16)? as usize;
        let opt_off = coff_off + 20;
        let magic = le_u16(&data, opt_off)?;
        if magic != 0x020b {
            return Err(format!("expected PE32+ (0x020b), got {magic:#x}"));
        }
        let linker_major = data[opt_off + 2];
        let linker_minor = data[opt_off + 3];
        let image_base = le_u64(&data, opt_off + 24)?;
        let size_of_headers = le_u32(&data, opt_off + 60)?;
        let num_rvas = le_u32(&data, opt_off + 108)?;

        let sec_off = opt_off + opt_hdr_size;
        let mut sections = Vec::with_capacity(num_sections);
        for i in 0..num_sections {
            let s = sec_off + i * 40;
            let raw_name = data
                .get(s..s + 8)
                .ok_or_else(|| "truncated section table".to_string())?;
            let nul = raw_name.iter().position(|&b| b == 0).unwrap_or(8);
            let name = String::from_utf8_lossy(&raw_name[..nul]).into_owned();
            sections.push(Section {
                name,
                virtual_size: le_u32(&data, s + 8)?,
                virtual_address: le_u32(&data, s + 12)?,
                raw_size: le_u32(&data, s + 16)?,
                raw_ptr: le_u32(&data, s + 20)?,
                characteristics: le_u32(&data, s + 36)?,
            });
        }

        let mut pe = Pe64 {
            data,
            image_base,
            size_of_headers,
            linker_major,
            linker_minor,
            timestamp,
            sections,
            pdata_funcs: Vec::new(),
            chains: Vec::new(),
            imports: HashMap::new(),
            exports: Vec::new(),
            base_relocs: HashSet::new(),
            tls_total_size: None,
            tls_index_rva: None,
        };

        pe.parse_pdata()?;
        pe.chains = pe.compute_coalesced_chains();
        if num_rvas > 0 {
            let exp_rva = le_u32(&pe.data, opt_off + 112)?;
            let exp_size = le_u32(&pe.data, opt_off + 116)?;
            if exp_rva != 0 && exp_size != 0 {
                pe.parse_exports(exp_rva, exp_size)?;
            }
        }
        if num_rvas > 1 {
            let imp_rva = le_u32(&pe.data, opt_off + 120)?;
            let imp_size = le_u32(&pe.data, opt_off + 124)?;
            if imp_rva != 0 && imp_size != 0 {
                pe.parse_imports(imp_rva)?;
            }
        }
        if num_rvas > 5 {
            let reloc_rva = le_u32(&pe.data, opt_off + 152)?;
            let reloc_size = le_u32(&pe.data, opt_off + 156)?;
            if reloc_rva != 0 && reloc_size != 0 {
                pe.parse_base_relocs(reloc_rva, reloc_size)?;
            }
        }
        if num_rvas > 9 {
            let tls_rva = le_u32(&pe.data, opt_off + 184)?;
            let tls_size = le_u32(&pe.data, opt_off + 188)?;
            if tls_rva != 0 && tls_size >= 40 {
                if let Some(tb) = pe.read_rva_bytes(tls_rva, 40) {
                    if let (Ok(s_va), Ok(e_va), Ok(idx_va), Ok(zfill)) = (
                        le_u64(tb, 0),
                        le_u64(tb, 8),
                        le_u64(tb, 16),
                        le_u32(tb, 32),
                    ) {
                        if e_va >= s_va {
                            let tot = (e_va - s_va).saturating_add(zfill as u64);
                            if tot > 0 && tot <= u32::MAX as u64 {
                                pe.tls_total_size = Some(tot as u32);
                            }
                        }
                        if idx_va >= pe.image_base && (idx_va - pe.image_base) <= u32::MAX as u64 {
                            pe.tls_index_rva = Some((idx_va - pe.image_base) as u32);
                        }
                    }
                }
            }
        }
        Ok(pe)
    }

    pub fn rva_to_offset(&self, rva: u32) -> Option<usize> {
        let first_va = self
            .sections
            .iter()
            .map(|s| s.virtual_address)
            .min()
            .unwrap_or(self.size_of_headers);
        if rva < first_va && (rva as usize) < self.data.len() {
            return Some(rva as usize);
        }
        for s in &self.sections {
            let span = s.virtual_size.max(s.raw_size);
            if rva >= s.virtual_address && rva < s.virtual_address.saturating_add(span) {
                let delta = rva - s.virtual_address;
                if delta < s.raw_size {
                    let off = (s.raw_ptr + delta) as usize;
                    if off < self.data.len() {
                        return Some(off);
                    }
                }
                return None;
            }
        }
        None
    }

    pub fn offset_to_rva(&self, offset: u32) -> Option<u32> {
        if offset < self.size_of_headers {
            return Some(offset);
        }
        for s in &self.sections {
            if offset >= s.raw_ptr && offset < s.raw_ptr.saturating_add(s.raw_size) {
                return Some(s.virtual_address + (offset - s.raw_ptr));
            }
        }
        None
    }

    pub fn section_of_rva(&self, rva: u32) -> Option<&Section> {
        self.sections.iter().find(|s| {
            let span = s.virtual_size.max(s.raw_size);
            rva >= s.virtual_address && rva < s.virtual_address.saturating_add(span)
        })
    }

    pub fn section_rva_ranges(&self) -> Vec<(u32, u32)> {
        self.sections
            .iter()
            .map(|s| {
                let span = s.virtual_size.max(s.raw_size);
                (s.virtual_address, s.virtual_address.saturating_add(span))
            })
            .collect()
    }

    pub fn read_rva_bytes(&self, rva: u32, len: usize) -> Option<&[u8]> {
        let off = self.rva_to_offset(rva)?;
        self.data.get(off..off.checked_add(len)?)
    }

    pub fn read_cstring_at_rva(&self, rva: u32, max_len: usize) -> Option<String> {
        let off = self.rva_to_offset(rva)?;
        let limit = (off + max_len).min(self.data.len());
        let slice = &self.data[off..limit];
        let mut out = Vec::new();
        for &b in slice {
            if b == 0 {
                break;
            }
            if b < 0x20 || b >= 0x7f {
                return None;
            }
            out.push(b);
        }
        if out.len() >= 3 {
            Some(String::from_utf8_lossy(&out).into_owned())
        } else {
            None
        }
    }

    fn parse_pdata(&mut self) -> Result<(), String> {
        let Some(psec) = self.sections.iter().find(|s| s.name == ".pdata").cloned() else {
            return Ok(());
        };
        let start = psec.raw_ptr as usize;
        let len = (psec.raw_size as usize).min(psec.virtual_size as usize);
        let end = (start + len).min(self.data.len());
        let mut funcs = Vec::with_capacity((end - start) / 12);
        let mut pos = start;
        while pos + 12 <= end {
            let begin = le_u32(&self.data, pos)?;
            let fn_end = le_u32(&self.data, pos + 4)?;
            let unwind_rva = le_u32(&self.data, pos + 8)?;
            if begin != 0 && fn_end > begin {
                funcs.push(RuntimeFunction {
                    begin,
                    end: fn_end,
                    unwind_rva,
                });
            }
            pos += 12;
        }
        funcs.sort_by_key(|f| (f.begin, f.end));
        self.pdata_funcs = funcs;
        Ok(())
    }

    pub fn lookup_func(&self, rva: u32) -> Option<RuntimeFunction> {
        let idx = self.pdata_funcs.partition_point(|f| f.begin <= rva);
        let f = idx.checked_sub(1).and_then(|i| self.pdata_funcs.get(i))?;
        if rva >= f.begin && rva < f.end {
            Some(*f)
        } else {
            None
        }
    }

    fn compute_coalesced_chains(&self) -> Vec<ChainedFunction> {
        let mut by_root: HashMap<u32, Vec<RuntimeFunction>> = HashMap::new();
        for &f in &self.pdata_funcs {
            let mut root = f;
            for _ in 0..16 {
                let Some(ui) = self.unwind_info(root.unwind_rva) else {
                    break;
                };
                if !ui.is_chained() {
                    break;
                }
                let Some(parent) = ui.chained_parent else {
                    break;
                };
                if parent.begin == root.begin {
                    break;
                }
                if let Some(pf) = self.lookup_func(parent.begin) {
                    if pf.begin == parent.begin {
                        root = pf;
                        continue;
                    }
                }
                break;
            }
            by_root.entry(root.begin).or_default().push(f);
        }

        let mut chains = Vec::new();
        for (root_begin, mut chunks) in by_root {
            if chunks.len() < 2 {
                continue;
            }
            chunks.sort_by_key(|c| (c.begin, c.end));
            chunks.dedup_by_key(|c| (c.begin, c.end));
            let Some(root_idx) = chunks.iter().position(|c| c.begin == root_begin) else {
                continue;
            };
            let mut contig = vec![chunks[root_idx]];
            let mut cur_end = chunks[root_idx].end;
            for c in &chunks[root_idx + 1..] {
                if c.begin == cur_end {
                    cur_end = c.end;
                    contig.push(*c);
                } else {
                    break;
                }
            }
            if contig.len() >= 2 {
                chains.push(ChainedFunction {
                    begin: root_begin,
                    end: cur_end,
                    chunks: contig,
                });
            }
        }
        chains.sort_by_key(|c| (c.begin, c.end));
        chains
    }

    pub fn coalesced_chains(&self) -> Vec<ChainedFunction> {
        self.chains.clone()
    }

    pub fn lookup_chain(&self, rva: u32) -> Option<ChainedFunction> {
        let idx = self.chains.partition_point(|c| c.begin <= rva);
        let c = idx.checked_sub(1).and_then(|i| self.chains.get(i))?;
        if rva >= c.begin && rva < c.end {
            Some(c.clone())
        } else {
            None
        }
    }

    pub fn unwind_info(&self, unwind_rva: u32) -> Option<UnwindInfo> {
        let off = self.rva_to_offset(unwind_rva)?;
        let header = self.data.get(off..off + 4)?;
        let version = header[0] & 0x07;
        let flags = header[0] >> 3;
        let count_of_codes = header[2];
        let chained_parent = if (flags & 0x04) != 0 {
            let padded_codes = ((count_of_codes as usize) + 1) & !1;
            let chain_off = off + 4 + padded_codes * 2;
            if chain_off + 12 <= self.data.len() {
                let begin = le_u32(&self.data, chain_off).ok()?;
                let end = le_u32(&self.data, chain_off + 4).ok()?;
                let unwind = le_u32(&self.data, chain_off + 8).ok()?;
                Some(RuntimeFunction {
                    begin,
                    end,
                    unwind_rva: unwind,
                })
            } else {
                None
            }
        } else {
            None
        };
        Some(UnwindInfo {
            version,
            flags,
            count_of_codes,
            chained_parent,
        })
    }

    pub fn next_pdata_rva(&self, after_rva: u32) -> Option<u32> {
        let idx = self.pdata_funcs.partition_point(|f| f.begin < after_rva);
        self.pdata_funcs.get(idx).map(|f| f.begin)
    }

    pub fn section_raw_end_rva(&self, rva: u32) -> Option<u32> {
        let s = self.section_of_rva(rva)?;
        let len = s.raw_size.min(s.virtual_size.max(s.raw_size));
        Some(s.virtual_address.saturating_add(len))
    }

    fn parse_exports(&mut self, exp_rva: u32, exp_size: u32) -> Result<(), String> {
        let Some(eoff) = self.rva_to_offset(exp_rva) else {
            return Ok(());
        };
        if eoff + 40 > self.data.len() {
            return Ok(());
        }
        let num_funcs = le_u32(&self.data, eoff + 20)? as usize;
        let num_names = le_u32(&self.data, eoff + 24)? as usize;
        let addr_funcs_rva = le_u32(&self.data, eoff + 28)?;
        let addr_names_rva = le_u32(&self.data, eoff + 32)?;
        let addr_ords_rva = le_u32(&self.data, eoff + 36)?;
        let (Some(foff), Some(noff), Some(ooff)) = (
            self.rva_to_offset(addr_funcs_rva),
            self.rva_to_offset(addr_names_rva),
            self.rva_to_offset(addr_ords_rva),
        ) else {
            return Ok(());
        };
        let exp_end = exp_rva.saturating_add(exp_size);
        for i in 0..num_names {
            if noff + i * 4 + 4 > self.data.len() || ooff + i * 2 + 2 > self.data.len() {
                break;
            }
            let name_rva = le_u32(&self.data, noff + i * 4)?;
            let ord = le_u16(&self.data, ooff + i * 2)? as usize;
            if ord >= num_funcs || foff + ord * 4 + 4 > self.data.len() {
                continue;
            }
            let func_rva = le_u32(&self.data, foff + ord * 4)?;
            if func_rva == 0 || (func_rva >= exp_rva && func_rva < exp_end) {
                continue;
            }
            if let Some(str_off) = self.rva_to_offset(name_rva) {
                let name = read_zstr(&self.data, str_off, 1024);
                if !name.is_empty() {
                    self.exports.push((func_rva, name));
                }
            }
        }
        Ok(())
    }

    fn parse_imports(&mut self, imp_rva: u32) -> Result<(), String> {
        let mut desc_off = match self.rva_to_offset(imp_rva) {
            Some(o) => o,
            None => return Ok(()),
        };
        while desc_off + 20 <= self.data.len() {
            let orig_first_thunk = le_u32(&self.data, desc_off)?;
            let name_rva = le_u32(&self.data, desc_off + 12)?;
            let first_thunk = le_u32(&self.data, desc_off + 16)?;
            if name_rva == 0 && orig_first_thunk == 0 && first_thunk == 0 {
                break;
            }
            if let Some(name_off) = self.rva_to_offset(name_rva) {
                let dll = read_zstr(&self.data, name_off, 256);
                let lookup_rva = if orig_first_thunk != 0 {
                    orig_first_thunk
                } else {
                    first_thunk
                };
                if let Some(mut thunk_off) = self.rva_to_offset(lookup_rva) {
                    let mut idx: u32 = 0;
                    while thunk_off + 8 <= self.data.len() {
                        let val = le_u64(&self.data, thunk_off)?;
                        if val == 0 {
                            break;
                        }
                        let iat_rva = first_thunk.wrapping_add(idx.wrapping_mul(8));
                        let sym = if (val & 0x8000_0000_0000_0000) != 0 {
                            format!("{dll}!#{}", val & 0xffff)
                        } else {
                            let hint_rva = (val & 0x7fff_ffff) as u32;
                            if let Some(hint_off) = self.rva_to_offset(hint_rva) {
                                let name = read_zstr(&self.data, hint_off + 2, 512);
                                format!("{dll}!{name}")
                            } else {
                                format!("{dll}!@0x{hint_rva:x}")
                            }
                        };
                        self.imports.insert(iat_rva, sym);
                        thunk_off += 8;
                        idx += 1;
                    }
                }
            }
            desc_off += 20;
        }
        Ok(())
    }

    fn parse_base_relocs(&mut self, reloc_rva: u32, reloc_size: u32) -> Result<(), String> {
        let Some(mut off) = self.rva_to_offset(reloc_rva) else {
            return Ok(());
        };
        let end = (off + reloc_size as usize).min(self.data.len());
        while off + 8 <= end {
            let page_rva = le_u32(&self.data, off)?;
            let block_sz = le_u32(&self.data, off + 4)? as usize;
            if block_sz < 8 || off + block_sz > end {
                break;
            }
            let count = (block_sz - 8) / 2;
            for i in 0..count {
                let entry = le_u16(&self.data, off + 8 + i * 2)?;
                let kind = entry >> 12;
                let delta = (entry & 0x0fff) as u32;
                if kind != 0 {
                    self.base_relocs.insert(page_rva.wrapping_add(delta));
                }
            }
            off += block_sz;
        }
        Ok(())
    }

    /// If `rva` is an x64 import jmp thunk (`FF 25 <disp32>` or `48 FF 25 <disp32>`),
    /// return `(iat_rva, raw_import_name)`.
    pub fn resolve_import_thunk(&self, rva: u32) -> Option<(u32, &str)> {
        let bytes = self.read_rva_bytes(rva, 7)?;
        let (disp_off, insn_len) = if bytes[0] == 0xff && bytes[1] == 0x25 {
            (2usize, 6u32)
        } else if bytes[0] == 0x48 && bytes[1] == 0xff && bytes[2] == 0x25 {
            (3usize, 7u32)
        } else {
            return None;
        };
        let disp = le_i32(bytes, disp_off).ok()?;
        let iat_rva = rva.wrapping_add(insn_len).wrapping_add(disp as u32);
        let imp = self.imports.get(&iat_rva)?;
        let raw = imp.split_once('!').map(|(_, n)| n).unwrap_or(imp.as_str());
        Some((iat_rva, raw))
    }
}

#[derive(Clone, Debug)]
pub struct MapSymbol {
    pub name: String,
    pub rva: u32,
    pub is_func: bool,
    pub is_cil: bool,
}

#[allow(dead_code)]
#[derive(Default, Debug)]
pub struct MsvcMap {
    pub preferred_base: u64,
    pub symbols: Vec<MapSymbol>,
    pub by_rva: HashMap<u32, Vec<usize>>,
    pub code_rvas: Vec<u32>,
    pub all_symbols: Vec<MapSymbol>,
    pub all_by_rva: HashMap<u32, Vec<usize>>,
}

impl MsvcMap {
    pub fn load<P: AsRef<Path>>(path: P, image_base_fallback: u64) -> Result<Self, String> {
        let p = path.as_ref();
        let text = fs::read_to_string(p)
            .map_err(|e| format!("failed to read map {}: {e}", p.display()))?;
        Ok(Self::parse(&text, image_base_fallback))
    }

    pub fn parse(text: &str, image_base_fallback: u64) -> Self {
        let mut preferred_base = image_base_fallback;
        let mut code_sections: HashSet<u16> = HashSet::new();
        let mut symbols: Vec<MapSymbol> = Vec::new();
        let mut all_symbols: Vec<MapSymbol> = Vec::new();

        for raw_line in text.lines() {
            let line = raw_line.trim();
            if line.is_empty() {
                continue;
            }
            if let Some(rest) = line.strip_prefix("Preferred load address is ") {
                if let Ok(base) = u64::from_str_radix(rest.trim(), 16) {
                    preferred_base = base;
                }
                continue;
            }
            let parts: Vec<&str> = line.split_whitespace().collect();
            if parts.len() < 3 {
                continue;
            }
            let Some((sec_hex, _off_hex)) = parts[0].split_once(':') else {
                continue;
            };
            if sec_hex.len() != 4 || !sec_hex.bytes().all(|b| b.is_ascii_hexdigit()) {
                continue;
            }
            let Ok(sec_idx) = u16::from_str_radix(sec_hex, 16) else {
                continue;
            };

            // Section header summary line: "0001:00000010 00002010H .text$mn CODE"
            if parts.len() >= 4 && parts[1].ends_with('H') {
                if parts.last().copied() == Some("CODE") {
                    code_sections.insert(sec_idx);
                }
                continue;
            }

            if sec_idx == 0 {
                continue;
            }

            let name = parts[1];
            let Ok(va) = u64::from_str_radix(parts[2], 16) else {
                continue;
            };
            let Some(delta) = va.checked_sub(preferred_base) else {
                continue;
            };
            if delta == 0 || delta > u32::MAX as u64 {
                continue;
            }
            let rva = delta as u32;
            let is_func = parts.get(3).copied() == Some("f");
            let is_cil = line.contains("* CIL");

            // Always index non-metadata symbols in `all_symbols` (includes .rdata/.data/RTTI/IAT).
            if !has_skipped_prefix(name) {
                all_symbols.push(MapSymbol {
                    name: name.to_string(),
                    rva,
                    is_func,
                    is_cil,
                });
                if is_func || code_sections.contains(&sec_idx) {
                    symbols.push(MapSymbol {
                        name: name.to_string(),
                        rva,
                        is_func,
                        is_cil,
                    });
                }
            }
        }

        let mut by_rva: HashMap<u32, Vec<usize>> = HashMap::new();
        for (i, s) in symbols.iter().enumerate() {
            by_rva.entry(s.rva).or_default().push(i);
        }
        let mut all_by_rva: HashMap<u32, Vec<usize>> = HashMap::new();
        for (i, s) in all_symbols.iter().enumerate() {
            all_by_rva.entry(s.rva).or_default().push(i);
        }
        let mut code_rvas: Vec<u32> = by_rva.keys().copied().collect();
        code_rvas.sort_unstable();

        MsvcMap {
            preferred_base,
            symbols,
            by_rva,
            code_rvas,
            all_symbols,
            all_by_rva,
        }
    }

    pub fn from_pe_exports(pe: &Pe64) -> Self {
        let mut symbols = Vec::with_capacity(pe.exports.len());
        let mut by_rva: HashMap<u32, Vec<usize>> = HashMap::new();
        for (rva, name) in &pe.exports {
            if has_skipped_prefix(name) {
                continue;
            }
            let idx = symbols.len();
            symbols.push(MapSymbol {
                name: name.clone(),
                rva: *rva,
                is_func: true,
                is_cil: false,
            });
            by_rva.entry(*rva).or_default().push(idx);
        }
        let mut code_rvas: Vec<u32> = by_rva.keys().copied().collect();
        code_rvas.sort_unstable();
        let all_symbols = symbols.clone();
        let all_by_rva = by_rva.clone();
        MsvcMap {
            preferred_base: pe.image_base,
            symbols,
            by_rva,
            code_rvas,
            all_symbols,
            all_by_rva,
        }
    }

    pub fn merge_exports(&mut self, pe: &Pe64) {
        for (rva, name) in &pe.exports {
            if has_skipped_prefix(name) {
                continue;
            }
            let already = self
                .by_rva
                .get(rva)
                .map(|idxs| idxs.iter().any(|&i| self.symbols[i].name == *name))
                .unwrap_or(false);
            if !already {
                let idx = self.symbols.len();
                self.symbols.push(MapSymbol {
                    name: name.clone(),
                    rva: *rva,
                    is_func: true,
                    is_cil: false,
                });
                self.by_rva.entry(*rva).or_default().push(idx);
            }
            let already_all = self
                .all_by_rva
                .get(rva)
                .map(|idxs| idxs.iter().any(|&i| self.all_symbols[i].name == *name))
                .unwrap_or(false);
            if !already_all {
                let idx = self.all_symbols.len();
                self.all_symbols.push(MapSymbol {
                    name: name.clone(),
                    rva: *rva,
                    is_func: true,
                    is_cil: false,
                });
                self.all_by_rva.entry(*rva).or_default().push(idx);
            }
        }
        self.code_rvas = self.by_rva.keys().copied().collect();
        self.code_rvas.sort_unstable();
    }

    pub fn all_names_at_rva(&self, rva: u32) -> Vec<&str> {
        let Some(idxs) = self.all_by_rva.get(&rva) else {
            return Vec::new();
        };
        let mut ordered: Vec<&MapSymbol> = idxs.iter().map(|&i| &self.all_symbols[i]).collect();
        ordered.sort_by_key(|s| (!s.is_func, s.is_cil, s.name.as_str()));
        let mut out: Vec<&str> = Vec::with_capacity(ordered.len());
        for s in ordered {
            if !out.contains(&s.name.as_str()) {
                out.push(s.name.as_str());
            }
        }
        out
    }

    pub fn primary_any_name_at_rva(&self, rva: u32) -> Option<&str> {
        self.all_names_at_rva(rva).into_iter().next()
    }

    pub fn names_at_rva(&self, rva: u32) -> Vec<&str> {
        let Some(idxs) = self.by_rva.get(&rva) else {
            return Vec::new();
        };
        let mut ordered: Vec<&MapSymbol> = idxs.iter().map(|&i| &self.symbols[i]).collect();
        ordered.sort_by_key(|s| (!s.is_func, s.is_cil));
        ordered.into_iter().map(|s| s.name.as_str()).collect()
    }

    pub fn primary_name_at_rva(&self, rva: u32) -> Option<&str> {
        self.names_at_rva(rva).into_iter().next()
    }

    pub fn next_code_rva(&self, after_rva: u32) -> Option<u32> {
        let idx = self.code_rvas.partition_point(|&r| r <= after_rva);
        self.code_rvas.get(idx).copied()
    }

    /// Resolve a substring (or exact symbol) to distinct candidate RVAs (deduping aliases at the same RVA).
    pub fn find_symbol(&self, needle: &str) -> Vec<MapSymbol> {
        let mut hits: Vec<&MapSymbol> = self
            .symbols
            .iter()
            .filter(|s| s.name.contains(needle))
            .collect();
        let func_hits: Vec<&MapSymbol> = hits.iter().copied().filter(|s| s.is_func).collect();
        if !func_hits.is_empty() {
            hits = func_hits;
        }
        if hits.len() > 1 {
            let exact: Vec<&MapSymbol> = hits.iter().copied().filter(|s| s.name == needle).collect();
            if !exact.is_empty() {
                hits = exact;
            }
        }
        // Group by RVA so aliases (e.g. * CIL library * vs obj, or ICF-merged symbols at one RVA)
        // resolve cleanly to a single candidate per distinct RVA.
        let mut by_rva: HashMap<u32, &MapSymbol> = HashMap::new();
        for s in hits {
            by_rva
                .entry(s.rva)
                .and_modify(|cur| {
                    let cur_key = (cur.name != needle, cur.is_cil);
                    let new_key = (s.name != needle, s.is_cil);
                    if new_key < cur_key {
                        *cur = s;
                    }
                })
                .or_insert(s);
        }
        let mut out: Vec<MapSymbol> = by_rva.into_values().cloned().collect();
        out.sort_by_key(|s| s.rva);
        out
    }
}
