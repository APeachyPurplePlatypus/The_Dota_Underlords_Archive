#!/usr/bin/env python3
"""Builds a small reference DLL and compares two versions of its source with it.

Run this from an "x64 Native Tools Command Prompt for VS", after building `bytematch`.
"""
from __future__ import annotations

import json
import re
import subprocess
import sys
from pathlib import Path

EXAMPLE_DIR = Path(__file__).resolve().parent
REPO_DIR = EXAMPLE_DIR.parent
BUILD_DIR = EXAMPLE_DIR / "build"
BYTEMATCH = REPO_DIR / "bytematch" / "target" / "release" / "bytematch.exe"
RECHECK = REPO_DIR / "tools" / "recheck.py"
REFERENCE_DLL = BUILD_DIR / "reference.dll"
REFERENCE_MAP = BUILD_DIR / "reference.map"
SYMBOL_FILE = BUILD_DIR / "symbols.json"
FUNCTION = "DescribeNumber"
CALLED_FUNCTION = "?CountLetters@@YAHPEBD@Z"


def run(command: list[str]) -> None:
    subprocess.run(command, check=True, cwd=BUILD_DIR, stdout=subprocess.DEVNULL)


def compile_source(name: str) -> Path:
    object_file = BUILD_DIR / f"{name}.obj"
    run(["cl", "/nologo", "/c", "/O2", "/GS-", "/Gy", f"/Fo{object_file}", str(EXAMPLE_DIR / f"{name}.cpp")])
    return object_file


def link_reference(object_file: Path) -> None:
    run(["link", "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", f"/OUT:{REFERENCE_DLL}", f"/MAP:{REFERENCE_MAP}", str(object_file)])


def rva_from_map(symbol: str) -> int:
    text = REFERENCE_MAP.read_text()
    base = int(re.search(r"Preferred load address is ([0-9a-fA-F]+)", text).group(1), 16)
    address = re.search(rf"^\s*[0-9a-f]{{4}}:[0-9a-f]{{8}}\s+{re.escape(symbol)}\s+([0-9a-f]+)", text, re.M).group(1)
    return int(address, 16) - base


def matches(tool: list[str], object_file: Path, rva: int) -> bool:
    options = ["--module", str(REFERENCE_DLL), "--rva", hex(rva), "--obj", str(object_file), "--sym", FUNCTION]
    options += ["--strict-refs", "--symbols", str(SYMBOL_FILE), "--json"]
    return subprocess.run(tool + options, stdout=subprocess.DEVNULL).returncode == 0


def main() -> int:
    if not BYTEMATCH.is_file():
        print("Build bytematch first: cargo build --release --manifest-path bytematch/Cargo.toml", file=sys.stderr)
        return 1
    BUILD_DIR.mkdir(exist_ok=True)
    original = compile_source("greeting")
    changed = compile_source("greeting_changed")
    link_reference(original)
    SYMBOL_FILE.write_text(json.dumps({"symbols": {CALLED_FUNCTION: {"rva": rva_from_map(CALLED_FUNCTION)}}}))

    rva = rva_from_map(FUNCTION)
    as_expected = True
    for tool_name, tool in (("bytematch", [str(BYTEMATCH), "verify"]), ("recheck", [sys.executable, str(RECHECK)])):
        for source_name, object_file, expected in (("greeting.cpp", original, True), ("greeting_changed.cpp", changed, False)):
            result = matches(tool, object_file, rva)
            as_expected &= result == expected
            print(f"{tool_name:<10} {source_name:<21} {'match' if result else 'no match'}")
    return 0 if as_expected else 1


if __name__ == "__main__":
    raise SystemExit(main())
