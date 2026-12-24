use std::collections::HashMap;
use std::fs;
use std::path::Path;

use serde::Deserialize;

#[allow(dead_code)]
#[derive(Clone, Debug)]
pub struct FnMeta {
    pub rva: u32,
    pub size: u32,
    pub cat: String,
    pub cls: Option<String>,
}

#[derive(Deserialize)]
struct InvFile {
    functions: Vec<(u32, u32, String, Option<String>)>,
}

pub struct Inventory {
    pub by_rva: HashMap<u32, FnMeta>,
}

impl Inventory {
    pub fn load(data_dir: &str, module: &str) -> Result<Self, String> {
        let mod_name = Path::new(module)
            .file_name()
            .and_then(|s| s.to_str())
            .unwrap_or(module);
        let path = Path::new(data_dir)
            .join("labels")
            .join(format!("{mod_name}.json"));
        if !path.exists() {
            return Ok(Inventory {
                by_rva: HashMap::new(),
            });
        }
        let txt = fs::read_to_string(&path)
            .map_err(|e| format!("failed reading {}: {e}", path.display()))?;
        let parsed: InvFile = serde_json::from_str(&txt)
            .map_err(|e| format!("invalid label file {}: {e}", path.display()))?;
        let mut by_rva = HashMap::with_capacity(parsed.functions.len());
        for (rva, size, cat, cls) in parsed.functions {
            by_rva.insert(rva, FnMeta { rva, size, cat, cls });
        }
        Ok(Inventory { by_rva })
    }

    pub fn format_label(&self, rva: u32) -> Option<String> {
        self.by_rva.get(&rva).map(|m| match &m.cls {
            Some(c) => format!("{} ({c})", m.cat),
            None => m.cat.clone(),
        })
    }
}

pub fn size_band(size: u32) -> &'static str {
    if size <= 16 {
        "<=16"
    } else if size <= 32 {
        "17-32"
    } else if size <= 64 {
        "33-64"
    } else if size <= 128 {
        "65-128"
    } else if size <= 256 {
        "129-256"
    } else if size <= 512 {
        "257-512"
    } else if size <= 1024 {
        "513-1K"
    } else if size <= 4096 {
        "1K-4K"
    } else if size <= 16384 {
        "4K-16K"
    } else {
        ">16K"
    }
}
