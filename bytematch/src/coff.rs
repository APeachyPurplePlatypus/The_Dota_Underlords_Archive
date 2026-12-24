use std::fs;
use std::path::Path;

use crate::pe::{le_u16, le_u32};

const IMAGE_SCN_LNK_NRELOC_OVFL: u32 = 0x0100_0000;

const SKIP_SYMBOL_PREFIXES: &[&str] = &[
    "$unwind$",
    "$pdata$",
    "$cppxdata$",
    "$LN",
    "$state",
    "$tryMap",
    "$handlerMap",
    "$ip2state",
    "$chain$",
    "?dtor$",
    "?catch$",
    "?fin$",
];

#[allow(dead_code)]
#[derive(Clone, Debug)]
pub struct CoffSection {
    pub name: String,
    pub raw_size: u32,
    pub raw_ptr: u32,
    pub rel_ptr: u32,
    pub nreloc: u16,
    pub characteristics: u32,
}

#[allow(dead_code)]
#[derive(Clone, Debug)]
pub struct CoffSymbol {
    pub name: String,
    pub value: u32,
    pub sec: u16,
    pub sym_type: u16,
    pub class: u8,
    pub naux: u8,
    pub is_aux: bool,
}

pub const IMAGE_REL_AMD64_ADDR32NB: u16 = 3;

#[allow(dead_code)]
#[derive(Clone, Copy, Debug)]
pub struct CoffReloc {
    pub offset: u32,
    pub sym_idx: u32,
    pub rel_type: u16,
}

#[derive(Clone, Copy, Debug)]
pub struct JumpTableEntry {
    pub offset: usize,
    pub target_offset: usize,
}

#[allow(dead_code)]
pub struct Coff {
    pub data: Vec<u8>,
    pub machine: u16,
    pub sections: Vec<CoffSection>,
    pub symbols: Vec<CoffSymbol>,
}

pub fn has_skipped_prefix(name: &str) -> bool {
    name.starts_with('.')
        || name.starts_with('$')
        || SKIP_SYMBOL_PREFIXES.iter().any(|p| name.starts_with(p))
}

pub fn trim_comdat_pad(buf: &[u8], expected_size: usize, allow_trim: bool) -> &[u8] {
    if !allow_trim || buf.len() <= expected_size {
        return buf;
    }
    let mut end = buf.len();
    while end > expected_size && buf[end - 1] == 0xCC {
        end -= 1;
    }
    &buf[..end]
}

pub fn is_rel32_like(rel_type: u16) -> bool {
    // 11 = IMAGE_REL_AMD64_SECREL (32-bit, e.g. the TLS offset in thread-safe-static guards)
    matches!(rel_type, 3..=9 | 11 | 12 | 13)
}

impl Coff {
    pub fn load<P: AsRef<Path>>(path: P) -> Result<Self, String> {
        let p = path.as_ref();
        let data =
            fs::read(p).map_err(|e| format!("failed to read COFF {}: {e}", p.display()))?;
        Self::parse(data)
    }

    pub fn parse(data: Vec<u8>) -> Result<Self, String> {
        if data.len() < 20 {
            return Err("truncated COFF header".into());
        }
        let machine = le_u16(&data, 0)?;
        let nsec = le_u16(&data, 2)? as usize;
        if machine == 0 && nsec == 0xffff {
            return Err("COFF BigObj format is not supported".into());
        }
        let symptr = le_u32(&data, 8)? as usize;
        let nsyms = le_u32(&data, 12)? as usize;
        let opthdr = le_u16(&data, 16)? as usize;

        let strtab: &[u8] = if nsyms > 0 {
            let st = symptr + nsyms * 18;
            if st + 4 <= data.len() {
                let sz = le_u32(&data, st)? as usize;
                let end = (st + sz).min(data.len());
                &data[st..end]
            } else {
                &[]
            }
        } else {
            &[]
        };

        let sh = 20 + opthdr;
        let mut sections = Vec::with_capacity(nsec);
        for i in 0..nsec {
            let off = sh + i * 40;
            let raw_name = data
                .get(off..off + 8)
                .ok_or_else(|| "truncated COFF section header".to_string())?;
            let name = decode_secname(raw_name, strtab);
            sections.push(CoffSection {
                name,
                raw_size: le_u32(&data, off + 16)?,
                raw_ptr: le_u32(&data, off + 20)?,
                rel_ptr: le_u32(&data, off + 24)?,
                nreloc: le_u16(&data, off + 32)?,
                characteristics: le_u32(&data, off + 36)?,
            });
        }

        let mut symbols = Vec::with_capacity(nsyms);
        let mut aux_left: u8 = 0;
        for i in 0..nsyms {
            let off = symptr + i * 18;
            if off + 18 > data.len() {
                return Err("truncated COFF symbol table".into());
            }
            if aux_left > 0 {
                symbols.push(CoffSymbol {
                    name: String::new(),
                    value: 0,
                    sec: 0,
                    sym_type: 0,
                    class: 0,
                    naux: 0,
                    is_aux: true,
                });
                aux_left -= 1;
                continue;
            }
            let nm = &data[off..off + 8];
            let value = le_u32(&data, off + 8)?;
            let sec = le_u16(&data, off + 12)?;
            let sym_type = le_u16(&data, off + 14)?;
            let class = data[off + 16];
            let aux = data[off + 17];
            symbols.push(CoffSymbol {
                name: decode_symname(nm, strtab),
                value,
                sec,
                sym_type,
                class,
                naux: aux,
                is_aux: false,
            });
            aux_left = aux;
        }

        Ok(Coff {
            data,
            machine,
            sections,
            symbols,
        })
    }

    pub fn section_data(&self, secidx0: usize) -> &[u8] {
        let s = &self.sections[secidx0];
        let start = s.raw_ptr as usize;
        let end = (start + s.raw_size as usize).min(self.data.len());
        &self.data[start..end]
    }

    pub fn relocs(&self, secidx0: usize) -> Vec<CoffReloc> {
        let s = &self.sections[secidx0];
        let mut p = s.rel_ptr as usize;
        if p == 0 {
            return Vec::new();
        }
        let mut count = s.nreloc as usize;
        if (s.characteristics & IMAGE_SCN_LNK_NRELOC_OVFL) != 0 && s.nreloc == 0xffff {
            if p + 10 > self.data.len() {
                return Vec::new();
            }
            let total = le_u32(&self.data, p).unwrap_or(0) as usize;
            count = total.saturating_sub(1);
            p += 10;
        }
        let mut out = Vec::with_capacity(count);
        for i in 0..count {
            let off = p + i * 10;
            if off + 10 > self.data.len() {
                break;
            }
            let r_off = le_u32(&self.data, off).unwrap_or(0);
            let r_sym = le_u32(&self.data, off + 4).unwrap_or(0);
            let r_type = le_u16(&self.data, off + 8).unwrap_or(0);
            out.push(CoffReloc {
                offset: r_off,
                sym_idx: r_sym,
                rel_type: r_type,
            });
        }
        out
    }

    pub fn find_symbol(&self, needle: &str) -> Vec<usize> {
        let mut hits = Vec::new();
        for (i, s) in self.symbols.iter().enumerate() {
            if !s.is_aux
                && s.sec >= 1
                && (s.sec as usize) <= self.sections.len()
                && !has_skipped_prefix(&s.name)
                && s.name.contains(needle)
            {
                hits.push(i);
            }
        }
        let func_hits: Vec<usize> = hits
            .iter()
            .copied()
            .filter(|&i| (self.symbols[i].sym_type & 0x20) != 0)
            .collect();
        let chosen = if !func_hits.is_empty() { func_hits } else { hits };
        if chosen.len() > 1 {
            let exact: Vec<usize> = chosen
                .iter()
                .copied()
                .filter(|&i| self.symbols[i].name == needle)
                .collect();
            if exact.len() == 1 {
                return exact;
            }
            let cand = if !exact.is_empty() { &exact } else { &chosen };
            if cand.len() == 2 {
                let s0 = &self.symbols[cand[0]];
                let s1 = &self.symbols[cand[1]];
                if s0.name == s1.name && s0.name.starts_with("??__F") {
                    let sec0 = self.sections.get(s0.sec.saturating_sub(1) as usize).map(|s| s.name.as_str());
                    let sec1 = self.sections.get(s1.sec.saturating_sub(1) as usize).map(|s| s.name.as_str());
                    match (sec0, sec1) {
                        (Some(".text$yd"), Some(".text$di")) => return vec![cand[0]],
                        (Some(".text$di"), Some(".text$yd")) => return vec![cand[1]],
                        _ => {}
                    }
                }
            }
        }
        chosen
    }

    pub fn func_symbols(&self) -> Vec<usize> {
        self.symbols
            .iter()
            .enumerate()
            .filter_map(|(i, s)| {
                if !s.is_aux
                    && s.sec >= 1
                    && (s.sec as usize) <= self.sections.len()
                    && !has_skipped_prefix(&s.name)
                    && (s.sym_type & 0x20) != 0
                {
                    Some(i)
                } else {
                    None
                }
            })
            .collect()
    }

    pub fn next_symbol_offset(&self, sym_idx: usize) -> Option<usize> {
        let sym = &self.symbols[sym_idx];
        let start = sym.value;
        self.symbols
            .iter()
            .filter(|s| {
                !s.is_aux
                    && s.sec == sym.sec
                    && s.value > start
                    && s.class != 6
                    && ((s.sym_type & 0x20) != 0 || s.class == 2)
                    && !has_skipped_prefix(&s.name)
            })
            .map(|s| s.value as usize)
            .min()
    }

    pub fn extract_jump_table_from_relocs(
        &self,
        secidx0: usize,
        sym_sec: u16,
        start: usize,
        len: usize,
        sec_relocs: &[CoffReloc],
    ) -> Vec<JumpTableEntry> {
        let secdata = self.section_data(secidx0);
        let end = start + len;
        let mut entries = Vec::new();
        for r in sec_relocs {
            if r.rel_type != IMAGE_REL_AMD64_ADDR32NB {
                continue;
            }
            let ro = r.offset as usize;
            if ro < start || ro + 4 > end {
                continue;
            }
            let rel_off = ro - start;
            if (rel_off & 3) != 0 {
                continue;
            }
            let Some(target_sym) = self.symbols.get(r.sym_idx as usize) else {
                continue;
            };
            if target_sym.is_aux || target_sym.sec != sym_sec {
                continue;
            }
            let addend = le_u32(secdata, ro).unwrap_or(0) as usize;
            let abs_target = (target_sym.value as usize).wrapping_add(addend);
            if abs_target >= start && abs_target < ro {
                entries.push(JumpTableEntry {
                    offset: rel_off,
                    target_offset: abs_target - start,
                });
            }
        }
        if entries.is_empty() {
            return entries;
        }
        entries.sort_by_key(|e| e.offset);
        entries.dedup_by_key(|e| e.offset);
        let min_jt = entries[0].offset;
        for r in sec_relocs {
            let ro = r.offset as usize;
            if ro < start + min_jt || ro >= end {
                continue;
            }
            let rel_off = ro - start;
            if r.rel_type != IMAGE_REL_AMD64_ADDR32NB
                || entries.binary_search_by_key(&rel_off, |e| e.offset).is_err()
            {
                return Vec::new();
            }
        }
        entries
    }

    pub fn extract_func_code(
        &self,
        sym_idx: usize,
        expected_size: usize,
    ) -> (&[u8], Vec<usize>, Vec<JumpTableEntry>) {
        let sym = &self.symbols[sym_idx];
        let secidx = sym.sec as usize - 1;
        let secdata = self.section_data(secidx);
        let start = sym.value as usize;
        let next = self.next_symbol_offset(sym_idx);
        let end_bound = next.unwrap_or(secdata.len()).min(secdata.len());
        let raw_slice = if start <= end_bound {
            &secdata[start..end_bound]
        } else {
            &[]
        };
        let mut obj_code = trim_comdat_pad(raw_slice, expected_size, next.is_none());
        if next.is_some() && obj_code.len() > expected_size + 64 {
            obj_code = &obj_code[..expected_size + 64];
        }
        let raw_relocs = self.relocs(secidx);
        let jtab =
            self.extract_jump_table_from_relocs(secidx, sym.sec, start, obj_code.len(), &raw_relocs);
        let code_end = jtab.first().map(|j| j.offset).unwrap_or(obj_code.len());
        let rel32 = crate::refs::filter_valid_coff_relocs(&obj_code[..code_end], &raw_relocs, start);
        (obj_code, rel32, jtab)
    }
}

fn decode_secname(raw: &[u8], strtab: &[u8]) -> String {
    if raw.starts_with(b"/") {
        let nul = raw.iter().position(|&b| b == 0).unwrap_or(raw.len());
        if let Ok(digits) = std::str::from_utf8(&raw[1..nul]) {
            if let Ok(off) = digits.trim().parse::<usize>() {
                return read_strtab_entry(strtab, off);
            }
        }
    }
    let nul = raw.iter().position(|&b| b == 0).unwrap_or(raw.len());
    String::from_utf8_lossy(&raw[..nul]).into_owned()
}

fn decode_symname(raw: &[u8], strtab: &[u8]) -> String {
    if raw.get(0..4) == Some(&[0, 0, 0, 0]) {
        let off = le_u32(raw, 4).unwrap_or(0) as usize;
        return read_strtab_entry(strtab, off);
    }
    let nul = raw.iter().position(|&b| b == 0).unwrap_or(raw.len());
    String::from_utf8_lossy(&raw[..nul]).into_owned()
}

fn read_strtab_entry(strtab: &[u8], off: usize) -> String {
    if off >= strtab.len() {
        return String::new();
    }
    let tail = &strtab[off..];
    let end = tail.iter().position(|&b| b == 0).unwrap_or(tail.len());
    String::from_utf8_lossy(&tail[..end]).into_owned()
}
