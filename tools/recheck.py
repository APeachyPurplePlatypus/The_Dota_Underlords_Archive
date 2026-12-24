#!/usr/bin/env python3
"""Second, independent comparator for x64 functions.

Compares one compiled function (from a COFF .obj file or a linked PE file) with a
function in a reference binary. It shares no code with the Rust comparator
`bytematch`, so that a mistake in one tool does not go unnoticed. Only the Python
standard library is needed.

Checked:
  - every byte of the function, except the fields that a linker fills in
  - functions that are split into several chunks (`UNW_FLAG_CHAININFO`), as a whole
  - switch jump tables and byte tables stored in `.text`
  - section-relative TLS offsets, only inside a proven `gs:[0x58]` sequence
  - with `--strict-refs`: the targets of calls and data references, using a symbol
    file, the contents of constants and strings, imports and RTTI
"""
from __future__ import annotations

import argparse
import bisect
import hashlib
import json
import os
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

DEFAULT_REFERENCE_DIR = Path(os.environ.get("BYTEMATCH_REFERENCE_DIR") or ".")
DEFAULT_DATA_DIR = Path(os.environ.get("BYTEMATCH_DATA_DIR") or "data")

IMAGE_SCN_MEM_EXECUTE = 0x2000_0000
IMAGE_SCN_MEM_WRITE = 0x8000_0000
IMAGE_SCN_LNK_NRELOC_OVFL = 0x0100_0000

REL_ADDR64 = 1
REL_ADDR32NB = 3
REL_SECREL = 11
REL32_TYPES = frozenset({3, 4, 5, 6, 7, 8, 9, 11, 12, 13})

SKIP_PREFIXES = (
    ".", "$", "$unwind$", "$pdata$", "$cppxdata$", "$LN", "$state",
    "$tryMap", "$handlerMap", "$ip2state", "$chain$", "?dtor$", "?catch$", "?fin$",
)


def has_skipped_prefix(name: str) -> bool:
    return any(name.startswith(p) for p in SKIP_PREFIXES)


def parse_int(val: str) -> int:
    return int(val.strip(), 0)


# ============================================================================
# Pure-Python x86-64 Instruction Decoder (independent of iced-x86)
# ============================================================================

LEGACY_PREFIXES = frozenset({0x26, 0x2E, 0x36, 0x3E, 0x64, 0x65, 0x66, 0x67, 0xF0, 0xF2, 0xF3})

# 1-byte opcodes that take ModRM (0 = no imm, 1 = imm8, 2 = imm16/32)
_OP1_MODRM_IMM0 = frozenset({
    0x00, 0x01, 0x02, 0x03, 0x08, 0x09, 0x0A, 0x0B,
    0x10, 0x11, 0x12, 0x13, 0x18, 0x19, 0x1A, 0x1B,
    0x20, 0x21, 0x22, 0x23, 0x28, 0x29, 0x2A, 0x2B,
    0x30, 0x31, 0x32, 0x33, 0x38, 0x39, 0x3A, 0x3B,
    0x63, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F,
    0xD0, 0xD1, 0xD2, 0xD3, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF,
    0xFE, 0xFF,
})
_OP1_MODRM_IMM8 = frozenset({0x6B, 0x80, 0x82, 0x83, 0xC0, 0xC1, 0xC6})
_OP1_MODRM_IMMZ = frozenset({0x69, 0x81, 0xC7})

_OP1_IMM8 = frozenset({
    0x04, 0x0C, 0x14, 0x1C, 0x24, 0x2C, 0x34, 0x3C,
    0x6A, 0xA8, 0xCD, 0xE4, 0xE5, 0xE6, 0xE7,
})
_OP1_IMMZ = frozenset({0x05, 0x0D, 0x15, 0x1D, 0x25, 0x2D, 0x35, 0x3D, 0x68, 0xA9})

# 2-byte `0F xx` opcodes without ModRM
_OP2_NO_MODRM = frozenset({
    0x05, 0x06, 0x07, 0x08, 0x09, 0x0B, 0x0E,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x37,
    0x77, 0xA0, 0xA1, 0xA2, 0xA8, 0xA9, 0xAA,
    0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF,
})
_OP2_MODRM_IMM8 = frozenset({0x70, 0x71, 0x72, 0x73, 0xA4, 0xAC, 0xBA, 0xC2, 0xC4, 0xC5, 0xC6})


@dataclass
class X64Insn:
    offset: int
    length: int
    is_ip_rel: bool = False
    disp_off: int | None = None
    disp_size: int = 0
    disp_val: int = 0
    imm_off: int | None = None
    imm_size: int = 0
    imm_val: int = 0
    flow: str = "next"  # next, call, jmp, jcc, indirect, ret
    branch_target_off: int | None = None  # relative to stream base if near rel8/rel32
    is_lea: bool = False
    is_mov_rr: bool = False
    is_mov64_rr: bool = False
    is_indirect_call: bool = False
    clobber_mask: int = 0
    is_add_rr: bool = False
    is_mov_rm_load: bool = False  # mov reg, mem
    is_mov_reg_imm32: bool = False
    is_cmp_or_test: bool = False
    seg_gs: bool = False
    dst_reg: int | None = None  # 0..15 GP reg written (None if non-GP or mem dst)
    src_reg: int | None = None  # 0..15 GP reg for mov_rr
    has_mem: bool = False
    mem_base: int | None = None
    mem_index: int | None = None
    mem_scale: int = 0
    mem_size: int = 0


def _infer_mem_size(
    op_map: int, op: int, reg_field: int, rex_w: bool, has_66: bool, has_f2: bool, has_f3: bool, vex_l: int
) -> int:
    if op_map == 0:
        if op == 0x8D:  # LEA
            return 0
        if op in (0x00, 0x02, 0x08, 0x0A, 0x10, 0x12, 0x18, 0x1A, 0x20, 0x22, 0x28, 0x2A,
                  0x30, 0x32, 0x38, 0x3A, 0x80, 0x82, 0x84, 0x86, 0x88, 0x8A, 0xC0, 0xC6,
                  0xD0, 0xD2, 0xF6, 0xFE):
            return 1
        if op == 0x63:  # movsxd r64, r/m32
            return 4
        if op in (0xD8, 0xDA, 0xD9):
            return 4
        if op in (0xDC, 0xDD):
            return 8
        if op == 0xFF:
            return 8 if reg_field in (2, 4, 6) else (8 if rex_w else (2 if has_66 else 4))
        return 8 if rex_w else (2 if has_66 else 4)
    if op_map == 1:
        if op in (0xB6, 0xBE) or (0x90 <= op <= 0x9F):
            return 1
        if op in (0xB7, 0xBF):
            return 2
        if op in (0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x28, 0x29, 0x2A, 0x2B,
                  0x2C, 0x2D, 0x2E, 0x2F, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58,
                  0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x6F, 0x7F, 0xC2, 0xC6):
            if has_f3:
                return 4
            if has_f2:
                return 8
            if op in (0x2E, 0x2F):
                return 8 if has_66 else 4
            if op in (0x12, 0x13, 0x16, 0x17):
                return 8
            if op == 0x5A:  # cvtps2pd / cvtpd2ps
                return 16 if has_66 else 8
            return 32 if vex_l else 16
        if op in (0x6E, 0x7E):
            if has_f3:
                return 8
            return 8 if rex_w else 4
        if 0x60 <= op <= 0x76 or 0xD0 <= op <= 0xFF:
            return 32 if vex_l else 16
        return 8 if rex_w else (2 if has_66 else 4)
    if op_map in (2, 3):
        return 32 if vex_l else 16
    return 0


def decode_one_x64(code: bytes, pos: int) -> X64Insn:
    n = len(code)
    start = pos
    has_66 = has_67 = has_f2 = has_f3 = seg_gs = False
    while pos < n and code[pos] in LEGACY_PREFIXES:
        b = code[pos]
        if b == 0x66:
            has_66 = True
        elif b == 0x67:
            has_67 = True
        elif b == 0xF2:
            has_f2 = True
        elif b == 0xF3:
            has_f3 = True
        elif b == 0x65:
            seg_gs = True
        pos += 1

    rex_w = rex_r = rex_x = rex_b = 0
    vex_l = 0
    is_vex = False
    op_map = 0  # 0=1-byte, 1=0F, 2=0F38, 3=0F3A

    if pos < n and 0x40 <= code[pos] <= 0x4F:
        rex = code[pos]
        rex_w = (rex >> 3) & 1
        rex_r = (rex >> 2) & 1
        rex_x = (rex >> 1) & 1
        rex_b = rex & 1
        pos += 1
    elif pos + 1 < n and code[pos] in (0xC4, 0xC5):
        # VEX prefix in 64-bit mode (C4/C5 are invalid LES/LDS in 64-bit so unambiguously VEX)
        is_vex = True
        if code[pos] == 0xC5:
            v1 = code[pos + 1]
            rex_r = 0 if (v1 & 0x80) else 1
            vex_l = (v1 >> 2) & 1
            pp = v1 & 3
            if pp == 1:
                has_66 = True
            elif pp == 2:
                has_f3 = True
            elif pp == 3:
                has_f2 = True
            op_map = 1
            pos += 2
        else:
            if pos + 2 >= n:
                return X64Insn(start, n - start)
            v1 = code[pos + 1]
            v2 = code[pos + 2]
            rex_r = 0 if (v1 & 0x80) else 1
            rex_x = 0 if (v1 & 0x40) else 1
            rex_b = 0 if (v1 & 0x20) else 1
            op_map = v1 & 0x1F
            rex_w = (v2 >> 7) & 1
            vex_l = (v2 >> 2) & 1
            pp = v2 & 3
            if pp == 1:
                has_66 = True
            elif pp == 2:
                has_f3 = True
            elif pp == 3:
                has_f2 = True
            pos += 3

    if pos >= n:
        return X64Insn(start, n - start)

    op = code[pos]
    pos += 1
    if not is_vex and op == 0x0F:
        if pos >= n:
            return X64Insn(start, n - start)
        op2 = code[pos]
        pos += 1
        if op2 == 0x38:
            op_map = 2
            op = code[pos] if pos < n else 0
            pos = min(n, pos + 1)
        elif op2 == 0x3A:
            op_map = 3
            op = code[pos] if pos < n else 0
            pos = min(n, pos + 1)
        else:
            op_map = 1
            op = op2

    insn = X64Insn(start, 0, seg_gs=seg_gs)

    # Determine ModRM presence & immediate size
    has_modrm = False
    imm_sz = 0
    if op_map == 0:
        if op in _OP1_MODRM_IMM0:
            has_modrm = True
        elif op in _OP1_MODRM_IMM8:
            has_modrm = True
            imm_sz = 1
        elif op in _OP1_MODRM_IMMZ:
            has_modrm = True
            imm_sz = 2 if (has_66 and not rex_w) else 4
        elif op in (0xF6, 0xF7):
            has_modrm = True
        elif op in _OP1_IMM8:
            imm_sz = 1
        elif op in _OP1_IMMZ:
            imm_sz = 2 if (has_66 and not rex_w) else 4
        elif 0xB8 <= op <= 0xBF:
            imm_sz = 8 if rex_w else (2 if has_66 else 4)
            insn.dst_reg = (op - 0xB8) | (rex_b << 3)
            if imm_sz == 4:
                insn.is_mov_reg_imm32 = True
        elif 0xB0 <= op <= 0xB7:
            imm_sz = 1
            insn.dst_reg = (op - 0xB0) | (rex_b << 3)
        elif 0xA0 <= op <= 0xA3:
            imm_sz = 4 if has_67 else 8
        elif op in (0xC2, 0xCA):
            imm_sz = 2
            insn.flow = "ret"
        elif op in (0xC3, 0xCB, 0xCF):
            insn.flow = "ret"
        elif op == 0xC8:
            imm_sz = 3
        elif op == 0xE8:
            imm_sz = 4
            insn.flow = "call"
        elif op == 0xE9:
            imm_sz = 4
            insn.flow = "jmp"
        elif op == 0xEB:
            imm_sz = 1
            insn.flow = "jmp"
        elif 0x70 <= op <= 0x7F or 0xE0 <= op <= 0xE3:
            imm_sz = 1
            insn.flow = "jcc"
        elif 0x58 <= op <= 0x5F:
            insn.dst_reg = (op - 0x58) | (rex_b << 3)
        elif 0x91 <= op <= 0x97:
            insn.clobber_mask |= (1 << 0) | (1 << ((op - 0x90) | (rex_b << 3)))
        elif op == 0x98:
            insn.clobber_mask |= 1 << 0
        elif op == 0x99:
            insn.clobber_mask |= 1 << 2
        elif 0xA4 <= op <= 0xAF:
            insn.clobber_mask |= (1 << 0) | (1 << 1) | (1 << 6) | (1 << 7)
    elif op_map == 1:
        if 0x80 <= op <= 0x8F:
            imm_sz = 4
            insn.flow = "jcc"
        elif op in _OP2_NO_MODRM:
            has_modrm = False
            if 0xC8 <= op <= 0xCF:
                insn.dst_reg = (op - 0xC8) | (rex_b << 3)
            elif op == 0xA2:
                insn.clobber_mask |= (1 << 0) | (1 << 1) | (1 << 2) | (1 << 3)
            elif op == 0x31:
                insn.clobber_mask |= (1 << 0) | (1 << 2)
        elif op in _OP2_MODRM_IMM8:
            has_modrm = True
            imm_sz = 1
        else:
            has_modrm = True
    elif op_map == 2:
        has_modrm = True
    elif op_map == 3:
        has_modrm = True
        imm_sz = 1

    mod = reg_f = rm = 0
    if has_modrm and pos < n:
        modrm = code[pos]
        pos += 1
        mod = modrm >> 6
        reg_f = (modrm >> 3) & 7
        rm = modrm & 7
        if op_map == 0 and op == 0xF6 and reg_f in (0, 1):
            imm_sz = 1
        elif op_map == 0 and op == 0xF7 and reg_f in (0, 1):
            imm_sz = 2 if (has_66 and not rex_w) else 4

        if mod != 3:
            insn.has_mem = True
            insn.mem_size = _infer_mem_size(op_map, op, reg_f, bool(rex_w), has_66, has_f2, has_f3, vex_l)
            if rm == 4:
                if pos < n:
                    sib = code[pos]
                    pos += 1
                    scale = 1 << (sib >> 6)
                    idx = ((sib >> 3) & 7) | (rex_x << 3)
                    base = (sib & 7) | (rex_b << 3)
                    if idx != 4:
                        insn.mem_index = idx
                        insn.mem_scale = scale
                    if mod == 0 and (sib & 7) == 5:
                        insn.mem_base = None
                        insn.disp_off = pos - start
                        insn.disp_size = 4
                        if pos + 4 <= n:
                            insn.disp_val = struct.unpack_from("<i", code, pos)[0]
                        pos = min(n, pos + 4)
                    else:
                        insn.mem_base = base
                        if mod == 1:
                            insn.disp_off = pos - start
                            insn.disp_size = 1
                            if pos < n:
                                insn.disp_val = struct.unpack_from("<b", code, pos)[0]
                            pos = min(n, pos + 1)
                        elif mod == 2:
                            insn.disp_off = pos - start
                            insn.disp_size = 4
                            if pos + 4 <= n:
                                insn.disp_val = struct.unpack_from("<i", code, pos)[0]
                            pos = min(n, pos + 4)
            elif mod == 0 and rm == 5:
                insn.is_ip_rel = True
                insn.disp_off = pos - start
                insn.disp_size = 4
                if pos + 4 <= n:
                    insn.disp_val = struct.unpack_from("<i", code, pos)[0]
                pos = min(n, pos + 4)
            else:
                insn.mem_base = rm | (rex_b << 3)
                if mod == 1:
                    insn.disp_off = pos - start
                    insn.disp_size = 1
                    if pos < n:
                        insn.disp_val = struct.unpack_from("<b", code, pos)[0]
                    pos = min(n, pos + 1)
                elif mod == 2:
                    insn.disp_off = pos - start
                    insn.disp_size = 4
                    if pos + 4 <= n:
                        insn.disp_val = struct.unpack_from("<i", code, pos)[0]
                    pos = min(n, pos + 4)

        # Track semantic hints for __ImageBase, TLS guard, and flow control
        reg_full = reg_f | (rex_r << 3)
        rm_full = rm | (rex_b << 3)
        if op_map == 0:
            if op == 0x8D:
                insn.is_lea = True
                insn.dst_reg = reg_full
            elif op == 0x8B:
                if mod == 3:
                    insn.is_mov_rr = True
                    insn.is_mov64_rr = bool(rex_w)
                    insn.dst_reg = reg_full
                    insn.src_reg = rm_full
                else:
                    insn.is_mov_rm_load = True
                    insn.dst_reg = reg_full
            elif op == 0x89 and mod == 3:
                insn.is_mov_rr = True
                insn.is_mov64_rr = bool(rex_w)
                insn.dst_reg = rm_full
                insn.src_reg = reg_full
            elif op in (0x86, 0x87):
                insn.clobber_mask |= 1 << reg_full
                if mod == 3:
                    insn.clobber_mask |= 1 << rm_full
            elif op == 0x8F and mod == 3 and reg_f == 0:
                insn.dst_reg = rm_full
            elif op == 0xC7 and reg_f == 0 and mod == 3 and imm_sz == 4:
                insn.is_mov_reg_imm32 = True
                insn.dst_reg = rm_full
            elif op in (0x38, 0x39, 0x3A, 0x3B, 0x84, 0x85) or (
                op in (0x80, 0x81, 0x83) and reg_f == 7
            ) or (op in (0xF6, 0xF7) and reg_f in (0, 1)):
                insn.is_cmp_or_test = True
            elif op in (0xF6, 0xF7) and reg_f in (4, 5, 6, 7):
                insn.clobber_mask |= (1 << 0) | (1 << 2)
            elif op == 0xFF and reg_f in (2, 3, 4, 5):
                insn.flow = "indirect"
                if reg_f in (2, 3):
                    insn.is_indirect_call = True
            elif mod == 3 and op == 0x01:
                insn.is_add_rr = True
                insn.dst_reg = rm_full
                insn.src_reg = reg_full
            elif mod == 3 and op == 0x03:
                insn.is_add_rr = True
                insn.dst_reg = reg_full
                insn.src_reg = rm_full
            elif mod == 3 and op in (0x09, 0x11, 0x19, 0x21, 0x29, 0x31, 0x80, 0x81, 0x83,
                                     0xC0, 0xC1, 0xD0, 0xD1, 0xD2, 0xD3, 0xF6, 0xF7, 0xFE, 0xFF):
                insn.dst_reg = rm_full
            elif op in (0x02, 0x03, 0x0A, 0x0B, 0x12, 0x13, 0x1A, 0x1B, 0x22, 0x23, 0x2A, 0x2B,
                        0x32, 0x33, 0x63, 0x69, 0x6B, 0x8A):
                insn.dst_reg = reg_full
        elif op_map == 1:
            if op in (0xAF, 0xB6, 0xB7, 0xBC, 0xBD, 0xBE, 0xBF) or (0x40 <= op <= 0x4F):
                insn.dst_reg = reg_full
            elif op in (0xB0, 0xB1):
                insn.clobber_mask |= (1 << 0) | (1 << 2)
                if mod == 3:
                    insn.clobber_mask |= 1 << rm_full
            elif op == 0xC7 and reg_f == 1:
                insn.clobber_mask |= (1 << 0) | (1 << 2)
            elif mod == 3 and 0x90 <= op <= 0x9F:
                insn.dst_reg = rm_full

    if imm_sz > 0:
        insn.imm_off = pos - start
        insn.imm_size = imm_sz
        if pos + imm_sz <= n:
            if imm_sz == 1:
                insn.imm_val = struct.unpack_from("<b", code, pos)[0]
            elif imm_sz == 2:
                insn.imm_val = struct.unpack_from("<h", code, pos)[0]
            elif imm_sz == 4:
                insn.imm_val = struct.unpack_from("<i", code, pos)[0]
            elif imm_sz == 8:
                insn.imm_val = struct.unpack_from("<q", code, pos)[0]
        pos = min(n, pos + imm_sz)

    insn.length = pos - start
    if insn.flow in ("call", "jmp", "jcc") and insn.imm_size in (1, 4):
        insn.branch_target_off = (insn.offset + insn.length) + insn.imm_val
    return insn


def decode_stream(code: bytes) -> list[X64Insn]:
    out: list[X64Insn] = []
    pos = 0
    n = len(code)
    while pos < n:
        ins = decode_one_x64(code, pos)
        if ins.length <= 0:
            break
        out.append(ins)
        pos += ins.length
    return out


def find_tls_secrel_offsets(code: bytes) -> set[int]:
    """Strictly locate SECREL operand offsets inside proven `gs:[0x58]` TLS guard sequences
    (both direct `[slot+imm_reg]`/`[slot+disp32]` and 2-insn `add slot, imm`/`add imm, slot`/`lea ptr, [slot+imm]`
    feeding a proven memory dereference `[ptr]`)."""
    out: set[int] = set()
    tls_array: tuple[int, int] | None = None  # (reg, insn_idx)
    tls_slot: tuple[int, int] | None = None
    tls_ptr: tuple[int, int, int] | None = None  # (ptr_reg, imm_off, insn_idx)
    imm_cands: dict[int, tuple[int, int]] = {}  # reg -> (imm_off_in_func, insn_idx)

    for idx, ins in enumerate(decode_stream(code)):
        if tls_array is not None and idx - tls_array[1] > 16:
            tls_array = None
        if tls_slot is not None and idx - tls_slot[1] > 12:
            tls_slot = None
        if tls_ptr is not None and idx - tls_ptr[2] > 12:
            tls_ptr = None
        imm_cands = {r: v for r, v in imm_cands.items() if idx - v[1] <= 16}

        set_arr = set_slot = set_ptr = set_imm = None

        # Dereference of proven 2-insn TLS pointer (`add slot, imm` / `lea ptr, [slot+imm]`)
        if (
            tls_ptr is not None
            and ins.has_mem
            and not ins.is_lea
            and not ins.is_ip_rel
            and ins.mem_base == tls_ptr[0]
            and ins.mem_index is None
            and ins.disp_val == 0
        ):
            out.add(tls_ptr[1])
            tls_ptr = None

        # Consume TLS slot
        if tls_slot is not None:
            sreg = tls_slot[0]
            if ins.is_add_rr and ins.dst_reg is not None and ins.src_reg is not None:
                r0, r1 = ins.dst_reg, ins.src_reg
                if r0 == sreg and r1 in imm_cands:
                    imm_off = imm_cands.pop(r1)[0]
                    tls_ptr = (r0, imm_off, idx)
                    set_ptr = r0
                elif r1 == sreg and r0 in imm_cands:
                    imm_off = imm_cands.pop(r0)[0]
                    tls_ptr = (r0, imm_off, idx)
                    set_ptr = r0
            elif ins.has_mem and not ins.is_ip_rel:
                if ins.mem_index is not None and ins.mem_scale == 1 and ins.disp_val == 0:
                    other = None
                    if ins.mem_base == sreg:
                        other = ins.mem_index
                    elif ins.mem_index == sreg:
                        other = ins.mem_base
                    if other is not None and other in imm_cands:
                        imm_off = imm_cands.pop(other)[0]
                        if ins.is_lea and ins.dst_reg is not None:
                            tls_ptr = (ins.dst_reg, imm_off, idx)
                            set_ptr = ins.dst_reg
                        else:
                            out.add(imm_off)
                elif (
                    not ins.is_lea
                    and ins.mem_base == sreg
                    and ins.mem_index is None
                    and ins.disp_size == 4
                    and ins.disp_off is not None
                ):
                    out.add(ins.offset + ins.disp_off)

        # Step A: `mov reg, gs:[0x58]`
        if (
            ins.is_mov_rm_load
            and ins.seg_gs
            and ins.dst_reg is not None
            and ins.mem_base is None
            and ins.mem_index is None
            and (ins.disp_val & 0xFFFFFFFF) == 0x58
        ):
            tls_array = (ins.dst_reg, idx)
            tls_slot = None
            imm_cands.pop(ins.dst_reg, None)
            set_arr = ins.dst_reg
        # Step B: `mov slot, [tls_array + idx*8]`
        elif (
            tls_array is not None
            and ins.is_mov_rm_load
            and not ins.is_ip_rel
            and ins.dst_reg is not None
            and ins.mem_base == tls_array[0]
            and ins.mem_index is not None
            and ins.mem_scale == 8
            and ins.disp_val == 0
        ):
            tls_slot = (ins.dst_reg, idx)
            set_slot = ins.dst_reg

        if ins.is_mov_reg_imm32 and ins.dst_reg is not None and ins.imm_off is not None:
            imm_cands[ins.dst_reg] = (ins.offset + ins.imm_off, idx)
            set_imm = ins.dst_reg

        if ins.flow != "next":
            tls_array = None
            tls_slot = None
            tls_ptr = None
            imm_cands.clear()
        elif ins.dst_reg is not None and not ins.is_cmp_or_test:
            w = ins.dst_reg
            if set_arr != w and tls_array is not None and tls_array[0] == w:
                tls_array = None
            if set_slot != w and tls_slot is not None and tls_slot[0] == w:
                tls_slot = None
            if set_ptr != w and tls_ptr is not None and tls_ptr[0] == w:
                tls_ptr = None
            if set_imm != w:
                imm_cands.pop(w, None)

    return out


# ============================================================================
# Independent PE64 + MSVC .map + COFF Parsers
# ============================================================================

class Pe64File:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.data = path.read_bytes()
        d = self.data
        if d[:2] != b"MZ":
            raise ValueError(f"{path}: bad DOS header")
        pe_off = struct.unpack_from("<I", d, 0x3C)[0]
        if d[pe_off : pe_off + 4] != b"PE\0\0":
            raise ValueError(f"{path}: bad PE header")
        coff = pe_off + 4
        nsec = struct.unpack_from("<H", d, coff + 2)[0]
        opt_sz = struct.unpack_from("<H", d, coff + 16)[0]
        opt = coff + 20
        if struct.unpack_from("<H", d, opt)[0] != 0x020B:
            raise ValueError(f"{path}: not PE32+")
        self.image_base = struct.unpack_from("<Q", d, opt + 24)[0]
        self.size_of_headers = struct.unpack_from("<I", d, opt + 60)[0]
        num_rvas = struct.unpack_from("<I", d, opt + 108)[0]
        self.data_dirs = [
            struct.unpack_from("<II", d, opt + 112 + i * 8) for i in range(min(num_rvas, 16))
        ]
        self.sections: list[dict] = []
        soff = opt + opt_sz
        for i in range(nsec):
            s = soff + i * 40
            nm = d[s : s + 8].split(b"\0", 1)[0].decode("latin1")
            vsz, va, rsz, rptr = struct.unpack_from("<IIII", d, s + 8)
            chars = struct.unpack_from("<I", d, s + 36)[0]
            self.sections.append(
                {"name": nm, "vsize": vsz, "va": va, "rsize": rsz, "rptr": rptr, "chars": chars}
            )
        self.first_va = min((s["va"] for s in self.sections), default=self.size_of_headers)
        self.pdata: list[tuple[int, int, int]] = []
        self.pdata_begins: list[int] = []
        self.imports: dict[int, str] = {}
        self.exports: list[tuple[int, str]] = []
        self.base_relocs: set[int] = set()
        self.tls_total_size: int | None = None
        self.tls_index_rva: int | None = None
        self._chains_cache: list[tuple[int, int, list[tuple[int, int, int]]]] | None = None
        self._parse_pdata()
        self._parse_exports()
        self._parse_imports()
        self._parse_base_relocs()
        self._parse_tls_dir()

    def _parse_tls_dir(self) -> None:
        if len(self.data_dirs) <= 9:
            return
        tls_rva, tls_sz = self.data_dirs[9]
        if not tls_rva or tls_sz < 40:
            return
        tb = self.read_rva(tls_rva, 40)
        if tb is None or len(tb) < 40:
            return
        s_va, e_va, idx_va, _cb_va, zfill, _chars = struct.unpack("<QQQQII", tb)
        if e_va >= s_va:
            tot = (e_va - s_va) + zfill
            if 0 < tot <= 0xFFFFFFFF:
                self.tls_total_size = tot
        if idx_va >= self.image_base and (idx_va - self.image_base) <= 0xFFFFFFFF:
            self.tls_index_rva = idx_va - self.image_base

    def rva_to_off(self, rva: int) -> int | None:
        if rva < self.first_va:
            return rva if rva < len(self.data) else None
        for s in self.sections:
            span = max(s["vsize"], s["rsize"])
            if s["va"] <= rva < s["va"] + span:
                delta = rva - s["va"]
                if delta < s["rsize"]:
                    off = s["rptr"] + delta
                    return off if off < len(self.data) else None
                return None
        return None

    def section_of_rva(self, rva: int) -> dict | None:
        for s in self.sections:
            span = max(s["vsize"], s["rsize"])
            if s["va"] <= rva < s["va"] + span:
                return s
        return None

    def section_raw_end_rva(self, rva: int) -> int | None:
        s = self.section_of_rva(rva)
        if s is None:
            return None
        return s["va"] + s["rsize"]

    def read_rva(self, rva: int, length: int) -> bytes | None:
        off = self.rva_to_off(rva)
        if off is None or off + length > len(self.data):
            return None
        return self.data[off : off + length]

    def read_zstr(self, rva: int, max_len: int = 1024) -> str | None:
        off = self.rva_to_off(rva)
        if off is None:
            return None
        end = self.data.find(b"\0", off, min(len(self.data), off + max_len))
        if end < 0:
            return None
        return self.data[off:end].decode("latin1")

    def _parse_pdata(self) -> None:
        psec = next((s for s in self.sections if s["name"] == ".pdata"), None)
        if not psec:
            return
        start = psec["rptr"]
        end = min(len(self.data), start + min(psec["rsize"], psec["vsize"]))
        funcs = []
        for off in range(start, end - 12 + 1, 12):
            b, e, u = struct.unpack_from("<III", self.data, off)
            if b != 0 and e > b:
                funcs.append((b, e, u))
        funcs.sort()
        self.pdata = funcs
        self.pdata_begins = [f[0] for f in funcs]

    def lookup_func(self, rva: int) -> tuple[int, int, int] | None:
        idx = bisect.bisect_right(self.pdata_begins, rva) - 1
        if idx < 0:
            return None
        f = self.pdata[idx]
        return f if f[0] <= rva < f[1] else None

    def next_pdata_rva(self, after_rva: int) -> int | None:
        idx = bisect.bisect_left(self.pdata_begins, after_rva)
        return self.pdata[idx][0] if idx < len(self.pdata) else None

    def unwind_chained_parent(self, uw_rva: int) -> tuple[int, int, int] | None:
        off = self.rva_to_off(uw_rva)
        if off is None or off + 4 > len(self.data):
            return None
        flags = self.data[off] >> 3
        if not (flags & 0x04):
            return None
        cnt = self.data[off + 2]
        padded = (cnt + 1) & ~1
        coff = off + 4 + padded * 2
        if coff + 12 > len(self.data):
            return None
        return struct.unpack_from("<III", self.data, coff)

    def coalesced_chains(self) -> list[tuple[int, int, list[tuple[int, int, int]]]]:
        if self._chains_cache is not None:
            return self._chains_cache
        by_root: dict[int, list[tuple[int, int, int]]] = {}
        for f in self.pdata:
            root = f
            for _ in range(16):
                parent = self.unwind_chained_parent(root[2])
                if parent is None or parent[0] == root[0]:
                    break
                pf = self.lookup_func(parent[0])
                if pf is not None and pf[0] == parent[0]:
                    root = pf
                else:
                    break
            by_root.setdefault(root[0], []).append(f)

        chains = []
        for root_b, chunks in by_root.items():
            if len(chunks) < 2:
                continue
            uniq = sorted(set(chunks))
            try:
                ri = next(i for i, c in enumerate(uniq) if c[0] == root_b)
            except StopIteration:
                continue
            contig = [uniq[ri]]
            cur_end = uniq[ri][1]
            for c in uniq[ri + 1 :]:
                if c[0] == cur_end:
                    cur_end = c[1]
                    contig.append(c)
                else:
                    break
            if len(contig) >= 2:
                chains.append((root_b, cur_end, contig))
        chains.sort()
        self._chains_cache = chains
        return chains

    def lookup_chain(self, rva: int) -> tuple[int, int, list[tuple[int, int, int]]] | None:
        for c in self.coalesced_chains():
            if c[0] <= rva < c[1]:
                return c
        return None

    def _parse_exports(self) -> None:
        if not self.data_dirs:
            return
        erva, esz = self.data_dirs[0]
        if not erva or not esz:
            return
        eoff = self.rva_to_off(erva)
        if eoff is None or eoff + 40 > len(self.data):
            return
        nfuncs, nnames, frva, nrva, orva = struct.unpack_from("<IIIII", self.data, eoff + 20)
        foff = self.rva_to_off(frva)
        noff = self.rva_to_off(nrva)
        ooff = self.rva_to_off(orva)
        if foff is None or noff is None or ooff is None:
            return
        for i in range(nnames):
            if noff + i * 4 + 4 > len(self.data) or ooff + i * 2 + 2 > len(self.data):
                break
            nm_rva = struct.unpack_from("<I", self.data, noff + i * 4)[0]
            ord_i = struct.unpack_from("<H", self.data, ooff + i * 2)[0]
            if ord_i >= nfuncs or foff + ord_i * 4 + 4 > len(self.data):
                continue
            fn_rva = struct.unpack_from("<I", self.data, foff + ord_i * 4)[0]
            if fn_rva == 0 or erva <= fn_rva < erva + esz:
                continue
            nm = self.read_zstr(nm_rva)
            if nm:
                self.exports.append((fn_rva, nm))

    def _parse_imports(self) -> None:
        if len(self.data_dirs) <= 1:
            return
        irva, isz = self.data_dirs[1]
        if not irva or not isz:
            return
        doff = self.rva_to_off(irva)
        if doff is None:
            return
        d = self.data
        while doff + 20 <= len(d):
            oft, _ts, _fwd, nrva, ft = struct.unpack_from("<IIIII", d, doff)
            if oft == 0 and nrva == 0 and ft == 0:
                break
            dll = self.read_zstr(nrva, 256) or ""
            toff = self.rva_to_off(oft if oft else ft)
            if toff is not None:
                idx = 0
                while toff + 8 <= len(d):
                    val = struct.unpack_from("<Q", d, toff)[0]
                    if val == 0:
                        break
                    iat_rva = ft + idx * 8
                    if val & 0x8000_0000_0000_0000:
                        self.imports[iat_rva] = f"{dll}!#{val & 0xFFFF}"
                    else:
                        nm = self.read_zstr((val & 0x7FFF_FFFF) + 2, 1024) or ""
                        self.imports[iat_rva] = f"{dll}!{nm}"
                    toff += 8
                    idx += 1
            doff += 20

    def _parse_base_relocs(self) -> None:
        if len(self.data_dirs) <= 5:
            return
        rrva, rsz = self.data_dirs[5]
        if not rrva or not rsz:
            return
        off = self.rva_to_off(rrva)
        if off is None:
            return
        end = min(len(self.data), off + rsz)
        while off + 8 <= end:
            page_rva, blk_sz = struct.unpack_from("<II", self.data, off)
            if blk_sz < 8 or off + blk_sz > end:
                break
            for i in range((blk_sz - 8) // 2):
                ent = struct.unpack_from("<H", self.data, off + 8 + i * 2)[0]
                if ent >> 12:
                    self.base_relocs.add(page_rva + (ent & 0xFFF))
            off += blk_sz

    def resolve_import_thunk(self, rva: int) -> tuple[int, str] | None:
        b = self.read_rva(rva, 7)
        if b is None:
            return None
        if b[0] == 0xFF and b[1] == 0x25:
            disp_off, ilen = 2, 6
        elif b[0] == 0x48 and b[1] == 0xFF and b[2] == 0x25:
            disp_off, ilen = 3, 7
        else:
            return None
        disp = struct.unpack_from("<i", b, disp_off)[0]
        iat_rva = (rva + ilen + disp) & 0xFFFFFFFF
        imp = self.imports.get(iat_rva)
        if imp is None:
            return None
        raw = imp.split("!", 1)[1] if "!" in imp else imp
        return iat_rva, raw


class MsvcMapFile:
    def __init__(self, preferred_base: int) -> None:
        self.preferred_base = preferred_base
        self.code_syms: list[tuple[int, str, bool, bool]] = []  # (rva, name, is_func, is_cil)
        self.code_by_rva: dict[int, list[tuple[str, bool, bool]]] = {}
        self.all_by_rva: dict[int, list[tuple[str, bool, bool]]] = {}
        self.code_rvas: list[int] = []

    @classmethod
    def load(cls, pe: Pe64File, map_path: Path | None) -> MsvcMapFile:
        m = cls(pe.image_base)
        if map_path is None:
            cand = pe.path.with_suffix(".map")
            if cand.exists():
                map_path = cand
        if map_path is not None:
            m._parse_text(map_path.read_text(encoding="latin1"))
        for rva, nm in pe.exports:
            if not has_skipped_prefix(nm):
                m._add(rva, nm, True, False, True)
        m.code_rvas = sorted(m.code_by_rva.keys())
        return m

    def _add(self, rva: int, name: str, is_func: bool, is_cil: bool, is_code: bool) -> None:
        lst_all = self.all_by_rva.setdefault(rva, [])
        if not any(x[0] == name for x in lst_all):
            lst_all.append((name, is_func, is_cil))
        if is_code:
            lst = self.code_by_rva.setdefault(rva, [])
            if not any(x[0] == name for x in lst):
                lst.append((name, is_func, is_cil))
                self.code_syms.append((rva, name, is_func, is_cil))

    def _parse_text(self, text: str) -> None:
        code_secs: set[int] = set()
        for raw in text.splitlines():
            line = raw.strip()
            if not line:
                continue
            if line.startswith("Preferred load address is "):
                try:
                    self.preferred_base = int(line.split()[-1], 16)
                except ValueError:
                    pass
                continue
            parts = line.split()
            if len(parts) < 3 or ":" not in parts[0]:
                continue
            sec_hex, _ = parts[0].split(":", 1)
            if len(sec_hex) != 4:
                continue
            try:
                sec_idx = int(sec_hex, 16)
            except ValueError:
                continue
            if len(parts) >= 4 and parts[1].endswith("H"):
                if parts[-1] == "CODE":
                    code_secs.add(sec_idx)
                continue
            if sec_idx == 0:
                continue
            name = parts[1]
            if has_skipped_prefix(name):
                continue
            try:
                va = int(parts[2], 16)
            except ValueError:
                continue
            delta = va - self.preferred_base
            if not (0 < delta <= 0xFFFFFFFF):
                continue
            is_func = len(parts) > 3 and parts[3] == "f"
            is_cil = "* CIL" in line
            self._add(delta, name, is_func, is_cil, is_func or (sec_idx in code_secs))

    def all_names_at_rva(self, rva: int) -> list[str]:
        items = self.all_by_rva.get(rva, [])
        return [x[0] for x in sorted(items, key=lambda t: (not t[1], t[2], t[0]))]

    def code_names_at_rva(self, rva: int) -> list[str]:
        items = self.code_by_rva.get(rva, [])
        return [x[0] for x in sorted(items, key=lambda t: (not t[1], t[2]))]

    def next_code_rva(self, after_rva: int) -> int | None:
        idx = bisect.bisect_right(self.code_rvas, after_rva)
        return self.code_rvas[idx] if idx < len(self.code_rvas) else None

    def find_symbol(self, needle: str) -> list[tuple[int, str]]:
        hits = [s for s in self.code_syms if needle in s[1]]
        fn_hits = [s for s in hits if s[2]]
        if fn_hits:
            hits = fn_hits
        if len(hits) > 1:
            exact = [s for s in hits if s[1] == needle]
            if exact:
                hits = exact
        by_rva: dict[int, tuple[int, str, bool]] = {}
        for rva, nm, _isf, is_cil in hits:
            cur = by_rva.get(rva)
            if cur is None or (nm != needle, is_cil) < (cur[1] != needle, cur[2]):
                by_rva[rva] = (rva, nm, is_cil)
        return [(r, nm) for r, nm, _ in sorted(by_rva.values())]


class CoffFile:
    def __init__(self, path: Path) -> None:
        self.path = path
        self.data = path.read_bytes()
        d = self.data
        if len(d) < 20:
            raise ValueError("truncated COFF header")
        self.machine, nsec, _ts, symptr, nsyms, opthdr, _chars = struct.unpack_from("<HHIIIHH", d, 0)
        if self.machine == 0 and nsec == 0xFFFF:
            raise ValueError("COFF BigObj not supported")
        self.strtab = b""
        if nsyms > 0:
            st = symptr + nsyms * 18
            if st + 4 <= len(d):
                sz = struct.unpack_from("<I", d, st)[0]
                self.strtab = d[st : min(len(d), st + sz)]
        self.sections: list[dict] = []
        sh = 20 + opthdr
        for i in range(nsec):
            off = sh + i * 40
            raw_nm = d[off : off + 8]
            nm = self._decode_secname(raw_nm)
            rsize, rptr, relptr = struct.unpack_from("<III", d, off + 16)
            nreloc = struct.unpack_from("<H", d, off + 32)[0]
            chars = struct.unpack_from("<I", d, off + 36)[0]
            self.sections.append(
                {
                    "name": nm,
                    "rsize": rsize,
                    "rptr": rptr,
                    "relptr": relptr,
                    "nreloc": nreloc,
                    "chars": chars,
                }
            )
        self.symbols: list[dict | None] = [None] * nsyms
        i = 0
        while i < nsyms:
            off = symptr + i * 18
            raw_nm = d[off : off + 8]
            val, sec, sty, sc, naux = struct.unpack_from("<IhHBB", d, off + 8)
            self.symbols[i] = {
                "name": self._decode_symname(raw_nm),
                "value": val,
                "sec": sec,
                "type": sty,
                "class": sc,
                "naux": naux,
            }
            i += 1 + naux

    def _read_strtab(self, off: int) -> str:
        if off >= len(self.strtab):
            return ""
        end = self.strtab.find(b"\0", off)
        if end < 0:
            end = len(self.strtab)
        return self.strtab[off:end].decode("latin1")

    def _decode_secname(self, raw: bytes) -> str:
        if raw.startswith(b"/"):
            digits = raw[1:].split(b"\0", 1)[0].decode("ascii", errors="ignore").strip()
            if digits.isdigit():
                return self._read_strtab(int(digits))
        return raw.split(b"\0", 1)[0].decode("latin1")

    def _decode_symname(self, raw: bytes) -> str:
        if raw[:4] == b"\0\0\0\0":
            return self._read_strtab(struct.unpack_from("<I", raw, 4)[0])
        return raw.split(b"\0", 1)[0].decode("latin1")

    def section_data(self, secidx0: int) -> bytes:
        s = self.sections[secidx0]
        return self.data[s["rptr"] : min(len(self.data), s["rptr"] + s["rsize"])]

    def relocs(self, secidx0: int) -> list[tuple[int, int, int]]:
        s = self.sections[secidx0]
        p = s["relptr"]
        if p == 0:
            return []
        cnt = s["nreloc"]
        if (s["chars"] & IMAGE_SCN_LNK_NRELOC_OVFL) and cnt == 0xFFFF:
            cnt = max(0, struct.unpack_from("<I", self.data, p)[0] - 1)
            p += 10
        out = []
        for i in range(cnt):
            off = p + i * 10
            if off + 10 > len(self.data):
                break
            out.append(struct.unpack_from("<IIH", self.data, off))
        return out

    def find_symbol(self, needle: str) -> list[int]:
        hits = []
        for i, s in enumerate(self.symbols):
            if s and 1 <= s["sec"] <= len(self.sections) and not has_skipped_prefix(s["name"]):
                if needle in s["name"]:
                    hits.append(i)
        fn = [i for i in hits if (self.symbols[i]["type"] & 0x20)]
        chosen = fn if fn else hits
        if len(chosen) > 1:
            exact = [i for i in chosen if self.symbols[i]["name"] == needle]
            if len(exact) == 1:
                return exact
            cand = exact if exact else chosen
            if len(cand) == 2:
                s0, s1 = self.symbols[cand[0]], self.symbols[cand[1]]
                if s0["name"] == s1["name"] and s0["name"].startswith("??__F"):
                    sec0 = self.sections[s0["sec"] - 1]["name"]
                    sec1 = self.sections[s1["sec"] - 1]["name"]
                    if sec0 == ".text$yd" and sec1 == ".text$di":
                        return [cand[0]]
                    if sec0 == ".text$di" and sec1 == ".text$yd":
                        return [cand[1]]
        return chosen

    def next_symbol_offset(self, sym_idx: int) -> int | None:
        sym = self.symbols[sym_idx]
        start = sym["value"]
        cands = [
            s["value"]
            for s in self.symbols
            if s
            and s["sec"] == sym["sec"]
            and s["value"] > start
            and s["class"] != 6
            and ((s["type"] & 0x20) or s["class"] == 2)
            and not has_skipped_prefix(s["name"])
        ]
        return min(cands) if cands else None

    def obj_code_sha256(self, sym_idx: int) -> str:
        """SHA-256 over the code and relocations of a symbol; same value as `bytematch`."""
        sym = self.symbols[sym_idx]
        secidx = sym["sec"] - 1
        secdata = self.section_data(secidx)
        val = sym["value"]
        ends = [
            s["value"]
            for s in self.symbols
            if s and s["sec"] == sym["sec"] and s["value"] > val and (s["type"] >> 4) == 2
        ]
        end = min(min(ends) if ends else len(secdata), len(secdata))
        code = bytearray(secdata[val:end])
        rels = []
        for vaddr, symi, typ in self.relocs(secidx):
            if not (val <= vaddr < end):
                continue
            s = self.symbols[symi] if symi < len(self.symbols) else None
            tn = s["name"] if s else f"#{symi}"
            if s and s["class"] == 3 and s["sec"] > 0 and (s["type"] >> 4) == 0 and tn.startswith("."):
                sname = self.sections[s["sec"] - 1]["name"]
                if tn == sname:
                    tn = sname
            w = 8 if (self.machine == 0x8664 and typ == REL_ADDR64) else 4
            lo = vaddr - val
            hi = min(len(code), lo + w)
            code[lo:hi] = b"\0" * (hi - lo)
            rels.append((lo, typ, tn))
        h = hashlib.sha256()
        h.update(bytes(code))
        for lo, typ, tn in sorted(rels):
            h.update(f"|{lo}:{typ}:{tn}".encode())
        return h.hexdigest()

    def extract_jump_table(
        self, secidx0: int, sym_sec: int, start: int, length: int, sec_relocs: list[tuple[int, int, int]]
    ) -> list[tuple[int, int]]:
        secdata = self.section_data(secidx0)
        end = start + length
        entries: list[tuple[int, int]] = []
        for ro, symi, rtype in sec_relocs:
            if rtype != REL_ADDR32NB or ro < start or ro + 4 > end:
                continue
            rel_off = ro - start
            if rel_off & 3:
                continue
            ts = self.symbols[symi] if symi < len(self.symbols) else None
            if not ts or ts["sec"] != sym_sec:
                continue
            addend = struct.unpack_from("<I", secdata, ro)[0]
            abs_tgt = (ts["value"] + addend) & 0xFFFFFFFF
            if start <= abs_tgt < ro:
                entries.append((rel_off, abs_tgt - start))
        if not entries:
            return []
        entries = sorted(set(entries))
        min_jt = entries[0][0]
        entry_offs = {e[0] for e in entries}
        for ro, _symi, rtype in sec_relocs:
            if start + min_jt <= ro < end:
                if rtype != REL_ADDR32NB or (ro - start) not in entry_offs:
                    return []
        return entries

    def extract_func(self, sym_idx: int, expected_size: int):
        sym = self.symbols[sym_idx]
        secidx = sym["sec"] - 1
        secdata = self.section_data(secidx)
        start = sym["value"]
        nxt = self.next_symbol_offset(sym_idx)
        end_bound = min(nxt if nxt is not None else len(secdata), len(secdata))
        raw = secdata[start:end_bound] if start <= end_bound else b""
        # Trim trailing 0xCC padding on COMDAT functions (no next symbol)
        obj_code = raw
        if nxt is None and len(obj_code) > expected_size:
            end = len(obj_code)
            while end > expected_size and obj_code[end - 1] == 0xCC:
                end -= 1
            obj_code = obj_code[:end]
        if nxt is not None and len(obj_code) > expected_size + 64:
            obj_code = obj_code[: expected_size + 64]

        raw_relocs = self.relocs(secidx)
        jtab = self.extract_jump_table(secidx, sym["sec"], start, len(obj_code), raw_relocs)
        code_end = jtab[0][0] if jtab else len(obj_code)
        has_secrel = any(
            rt == REL_SECREL and start <= ro < start + code_end for ro, _, rt in raw_relocs
        )
        tls_valid = find_tls_secrel_offsets(obj_code[:code_end]) if has_secrel else set()
        rel_offs: list[int] = []
        for ro, _si, rt in raw_relocs:
            if rt not in REL32_TYPES or not (start <= ro < start + code_end):
                continue
            lo = ro - start
            if rt == REL_SECREL and lo not in tls_valid:
                continue
            rel_offs.append(lo)
        return obj_code, sorted(set(rel_offs)), jtab, raw_relocs


# ============================================================================
# Ground-Truth Symbol Map + Strict Reference Verification
# ============================================================================

class GroundSymbolMap:
    def __init__(self, by_name: dict[str, tuple[int, str]], by_rva: dict[int, list[tuple[str, str]]]):
        self.by_name = by_name
        self.by_rva = by_rva

    @classmethod
    def load(cls, path: Path) -> GroundSymbolMap:
        doc = json.loads(path.read_text(encoding="utf-8"))
        sym_dict = doc["symbols"] if isinstance(doc.get("symbols"), dict) else doc
        by_name: dict[str, tuple[int, str]] = {}
        by_rva: dict[int, list[tuple[str, str]]] = {}
        for name, val in sym_dict.items():
            if isinstance(val, int):
                rva, kind = val, "unknown"
            elif isinstance(val, str):
                rva, kind = int(val, 0), "unknown"
            elif isinstance(val, dict) and "rva" in val:
                rva = int(str(val["rva"]), 0)
                kind = str(val.get("kind", "unknown"))
            else:
                continue
            by_name[name] = (rva, kind)
            by_rva.setdefault(rva, []).append((name, kind))
        return cls(by_name, by_rva)

    def rtti_at_rva(self, rva: int) -> str | None:
        for nm, k in self.by_rva.get(rva, []):
            if k.startswith("rtti_"):
                return nm
        return None


def is_rtti_name(name: str) -> bool:
    return name.startswith(("??_7", "??_R0", "??_R1", "??_R2", "??_R3", "??_R4"))


def expand_msvc_rtti_backrefs(name: str) -> str:
    """Expand MSVC digit backreferences ('0'..'9') in ??_7 / ??_R4 vtable/COL mangled names."""
    if name.startswith("??_7"):
        plen = 4
    elif name.startswith("??_R4"):
        plen = 5
    else:
        return name
    rest = name[plen:]
    spos = rest.find("@@6B")
    if spos < 0:
        return name
    cls_part = rest[:spos]
    sub_part = rest[spos + 4 :]

    backrefs: list[str] = []
    i = 0
    n = len(cls_part)
    while i < n:
        if cls_part[i : i + 2] == "?$":
            start = i
            i += 2
            depth = 1
            while i < n and depth > 0:
                if cls_part[i : i + 2] == "?$":
                    depth += 1
                    i += 2
                elif cls_part[i : i + 2] == "@@":
                    depth -= 1
                    i += 2
                else:
                    i += 1
            if len(backrefs) < 10:
                backrefs.append(cls_part[start:i])
            if i < n and cls_part[i] == "@":
                i += 1
        elif cls_part[i].isdigit() or cls_part[i] == "@":
            i += 1
        else:
            start = i
            while i < n and cls_part[i] != "@":
                i += 1
            if i > start and len(backrefs) < 10:
                backrefs.append(cls_part[start:i])
            if i < n and cls_part[i] == "@":
                i += 1

    out = [name[: plen + spos + 4]]
    j = 0
    m = len(sub_part)
    while j < m:
        ch = sub_part[j]
        if ch == "@":
            out.append("@")
            j += 1
        elif "0" <= ch <= "9":
            idx = ord(ch) - ord("0")
            if idx < len(backrefs):
                out.append(backrefs[idx] + "@")
            else:
                out.append(ch)
            j += 1
        elif sub_part[j : j + 2] == "?$":
            start = j
            j += 2
            depth = 1
            while j < m and depth > 0:
                if sub_part[j : j + 2] == "?$":
                    depth += 1
                    j += 2
                elif sub_part[j : j + 2] == "@@":
                    depth -= 1
                    j += 2
                else:
                    j += 1
            tok = sub_part[start:j]
            out.append(tok)
            if len(backrefs) < 10:
                backrefs.append(tok)
            if j < m and sub_part[j] == "@":
                out.append("@")
                j += 1
        else:
            start = j
            while j < m and sub_part[j] != "@":
                j += 1
            tok = sub_part[start:j]
            out.append(tok)
            if tok and len(backrefs) < 10:
                backrefs.append(tok)
            if j < m and sub_part[j] == "@":
                out.append("@")
                j += 1
    return "".join(out)


def is_mi_primary_rtti_match(cand_name: str, ship_rtti: str) -> bool:
    """True when MSVC MI primary vtable/COL `??_7<Cls>@@6B<Subobj>@` matches shipped `??_7<Cls>@@6B@`."""
    if not ship_rtti.startswith(("??_7", "??_R4")):
        return False
    if ship_rtti.endswith("@@6B@"):
        mi_prefix = ship_rtti[:-1]
        return (
            cand_name.startswith(mi_prefix)
            and len(cand_name) > len(mi_prefix) + 1
            and cand_name.endswith("@")
        )
    return False


def parse_vtable_or_col_symbol(name: str) -> tuple[bool, str, str] | None:
    """Parse expanded MSVC `??_7`/`??_R4` symbol into `(is_col, owner_td_core, subobject_body)`."""
    if name.startswith("??_7"):
        is_col, p = False, 4
    elif name.startswith("??_R4"):
        is_col, p = True, 5
    else:
        return None
    rest = name[p:]
    split_pos = rest.rfind("@@6B")
    if split_pos < 0:
        return None
    owner_core = rest[:split_pos] + "@@"
    sub_part = rest[split_pos + 4 :]
    if not sub_part.endswith("@"):
        return None
    return is_col, owner_core, sub_part[:-1]


def _strip_rtti_td_prefix(td: str) -> str | None:
    for pfx in (".?AV", ".?AU", ".?AT"):
        if td.startswith(pfx):
            return td[4:]
    return None


def pe_rtti_vtable_match(shipped_pe: Pe64File, cand_eff: str, ship_target_rva: int) -> bool | None:
    """Validate `??_7`/`??_R4` directly against shipped PE x64 RTTI COL + CHD + BaseClassArray."""
    parsed = parse_vtable_or_col_symbol(cand_eff)
    if parsed is None:
        return None
    is_col, owner_core, sub_body = parsed
    if is_col:
        col_rva = ship_target_rva
    else:
        if ship_target_rva < 8:
            return None
        raw_ptr = shipped_pe.read_rva(ship_target_rva - 8, 8)
        if raw_ptr is None or len(raw_ptr) < 8:
            return None
        col_va = struct.unpack("<Q", raw_ptr)[0]
        if col_va < shipped_pe.image_base or (col_va - shipped_pe.image_base) > 0xFFFFFFFF:
            return None
        col_rva = col_va - shipped_pe.image_base

    cb = shipped_pe.read_rva(col_rva, 24)
    if cb is None or len(cb) < 24:
        return None
    sig, offset, _cd_off, td_rva, chd_rva, self_rva = struct.unpack("<IIIIII", cb)
    if sig != 1 or self_rva != col_rva:
        return None

    td = shipped_pe.read_zstr(td_rva + 16, 1024)
    if td is None:
        return None
    ship_owner = _strip_rtti_td_prefix(td)
    if ship_owner is None:
        return None
    if owner_core != ship_owner:
        return False
    if sub_body == "":
        return offset == 0

    hb = shipped_pe.read_rva(chd_rva, 16)
    if hb is None or len(hb) < 16:
        return None
    _hsig, _hattr, num_bases, bca_rva = struct.unpack("<IIII", hb)
    if num_bases == 0 or num_bases > 512:
        return None

    bases: list[tuple[str, int, int, int]] = []
    for i in range(num_bases):
        eb = shipped_pe.read_rva(bca_rva + i * 4, 4)
        if eb is None or len(eb) < 4:
            return None
        bcd_rva = struct.unpack("<I", eb)[0]
        bb = shipped_pe.read_rva(bcd_rva, 24)
        if bb is None or len(bb) < 24:
            return None
        b_td_rva, num_contained, mdisp, pdisp, _vdisp, _battr = struct.unpack("<IIiiiI", bb)
        b_td = shipped_pe.read_zstr(b_td_rva + 16, 1024)
        if b_td is None:
            return None
        b_core = _strip_rtti_td_prefix(b_td)
        if b_core is None:
            return None
        bases.append((b_core, num_contained, mdisp, pdisp))

    valid_subobjs: set[str] = set()
    for t in range(1, len(bases)):
        _core, _ncon, mdisp, pdisp = bases[t]
        if pdisp == -1 and mdisp >= 0 and mdisp == offset:
            valid_subobjs.add(bases[t][0])
            for a in range(1, t):
                if t <= a + bases[a][1]:
                    valid_subobjs.add(bases[a][0])

    n = len(sub_body)
    dp = [False] * (n + 1)
    dp[0] = True
    for i in range(n):
        if not dp[i]:
            continue
        for v in valid_subobjs:
            if v and sub_body.startswith(v, i):
                dp[i + len(v)] = True
    return dp[n]


def extract_ascii_zstr(buf: bytes, off: int, allow_empty: bool) -> bytes | None:
    if off >= len(buf):
        return None
    end_lim = min(len(buf), off + 4096)
    nul = buf.find(b"\0", off, end_lim)
    if nul < 0:
        return None
    if nul == off and not allow_empty:
        return None
    s = buf[off:nul]
    if not all((0x20 <= b < 0x7F) or b in (9, 10, 13) for b in s):
        return None
    return buf[off : nul + 1]


def extract_utf16_zstr(buf: bytes, off: int) -> bytes | None:
    lim = min(len(buf), off + 4096)
    p = off
    while p + 2 <= lim:
        if buf[p] == 0 and buf[p + 1] == 0:
            return buf[off : p + 2]
        p += 2
    return None


def const_width_from_name(name: str) -> int | None:
    if name.startswith("__real@"):
        hx = name[7:]
        if len(hx) == 8:
            return 4
        if len(hx) == 16:
            return 8
    if name.startswith("__xmm@"):
        return 16
    if name.startswith("__ymm@"):
        return 32
    return None


def check_symbol_map(
    cand_name: str,
    addend: int,
    shipped_pe: Pe64File,
    ship_target_rva: int,
    smap: GroundSymbolMap,
) -> tuple[str, str | None, int | None]:
    """Return ('resolved' | 'mismatch' | 'unresolved', reason, expected_rva)."""
    cand_exp = expand_msvc_rtti_backrefs(cand_name) if is_rtti_name(cand_name) else ""
    map_hit = smap.by_name.get(cand_name)
    if map_hit is None and cand_exp and cand_exp != cand_name:
        map_hit = smap.by_name.get(cand_exp)

    if map_hit is not None:
        rva, _kind = map_hit
        exp = (rva + addend) & 0xFFFFFFFF
        if exp == ship_target_rva:
            return "resolved", None, exp
        if cand_name.startswith("__imp_"):
            th = shipped_pe.resolve_import_thunk(ship_target_rva)
            if th and th[1] == cand_name[6:]:
                return "resolved", None, exp
        else:
            imp = shipped_pe.imports.get(ship_target_rva)
            if imp and (imp.split("!", 1)[1] if "!" in imp else imp) == cand_name:
                return "resolved", None, exp
        return (
            "mismatch",
            f"symbol `{cand_name}` maps to 0x{exp:06x}, shipped references 0x{ship_target_rva:06x}",
            exp,
        )

    if cand_name == "_tls_index" and addend == 0 and shipped_pe.tls_index_rva is not None:
        exp_idx = shipped_pe.tls_index_rva
        if ship_target_rva == exp_idx:
            return "resolved", None, exp_idx
        return (
            "mismatch",
            f"_tls_index expected PE TLS index RVA 0x{exp_idx:06x}, shipped references 0x{ship_target_rva:06x}",
            exp_idx,
        )

    if cand_name.startswith("__imp_"):
        stripped = cand_name[6:]
        imp = shipped_pe.imports.get(ship_target_rva)
        if imp is not None:
            raw = imp.split("!", 1)[1] if "!" in imp else imp
            if raw == stripped:
                return "resolved", None, None
            return (
                "mismatch",
                f"import `{cand_name}` disagrees with shipped IAT `{imp}` at 0x{ship_target_rva:06x}",
                None,
            )
        return (
            "mismatch",
            f"import `{cand_name}` points to non-IAT RVA 0x{ship_target_rva:06x}",
            None,
        )

    th = shipped_pe.resolve_import_thunk(ship_target_rva)
    if th and th[1] == cand_name:
        return "resolved", None, None

    if is_rtti_name(cand_name):
        if addend == 0:
            cand_eff = cand_exp if cand_exp else cand_name
            pe_match = pe_rtti_vtable_match(shipped_pe, cand_eff, ship_target_rva)
            if pe_match is True:
                return "resolved", None, None
            if pe_match is False:
                return (
                    "mismatch",
                    f"RTTI `{cand_name}` disagrees with shipped PE RTTI at 0x{ship_target_rva:06x}",
                    None,
                )
        srtti = smap.rtti_at_rva(ship_target_rva)
        if srtti is not None:
            if (
                srtti == cand_name
                or (cand_exp and srtti == cand_exp)
                or is_mi_primary_rtti_match(cand_name, srtti)
                or (cand_exp and is_mi_primary_rtti_match(cand_exp, srtti))
            ):
                return "resolved", None, None
            return (
                "mismatch",
                f"RTTI `{cand_name}` disagrees with shipped `{srtti}` at 0x{ship_target_rva:06x}",
                None,
            )

    return "unresolved", None, None


# ============================================================================
# Independent Byte + Jump-Table Comparators (COFF & PE)
# ============================================================================

def compare_code_bytes(
    shipped: bytes,
    cand: bytes,
    reloc_offs: set[int],
    fixups: dict[int, int] | None = None,
    shipped_rva: int = 0,
    shipped_func_len: int = 0,
    ext_branch_offs: set[int] | None = None,
) -> tuple[bool, int, int, int, str | None]:
    """Compare decoded instruction streams strictly outside relocation & fixup 4-byte slots."""
    ins_s = decode_stream(shipped)
    ins_c = decode_stream(cand)
    n_s, n_c = len(ins_s), len(ins_c)
    s_end_rva = (shipped_rva + shipped_func_len) & 0xFFFFFFFF

    for i in range(min(n_s, n_c)):
        a, b = ins_s[i], ins_c[i]
        ba = shipped[a.offset : a.offset + a.length]
        bb = bytearray(cand[b.offset : b.offset + b.length])
        ext_bad = False

        for ro in reloc_offs:
            if b.offset <= ro < b.offset + b.length:
                rel = ro - b.offset
                if rel + 4 <= b.length:
                    if a.length == b.length and rel + 4 <= a.length:
                        if ext_branch_offs and ro in ext_branch_offs:
                            s_disp = struct.unpack_from("<i", ba, rel)[0]
                            s_tgt = (shipped_rva + a.offset + a.length + s_disp) & 0xFFFFFFFF
                            if shipped_rva <= s_tgt < s_end_rva:
                                ext_bad = True
                                continue
                        bb[rel : rel + 4] = ba[rel : rel + 4]
                    else:
                        bb[rel : rel + 4] = b"\0\0\0\0"

        if fixups:
            for fo, rel_rva in fixups.items():
                if b.offset <= fo < b.offset + b.length:
                    rel = fo - b.offset
                    if rel + 4 <= b.length:
                        bb[rel : rel + 4] = struct.pack("<I", (shipped_rva + rel_rva) & 0xFFFFFFFF)

        if ext_bad or bytes(bb) != ba:
            return False, i, n_s, n_c, f"mismatch at insn {i} (+0x{a.offset:x})"

    if n_s != n_c or len(shipped) != len(cand):
        return False, min(n_s, n_c), n_s, n_c, f"length/insn count mismatch ({len(shipped)} vs {len(cand)})"
    return True, n_s, n_s, n_c, None


def compare_with_jtab(
    shipped: bytes,
    shipped_rva: int,
    cand: bytes,
    reloc_offs: list[int],
    jtab: list[tuple[int, int]],
    fixups: dict[int, int] | None = None,
    shipped_func_len: int = 0,
    ext_branch_offs: set[int] | None = None,
) -> tuple[bool, int, int, int, str | None]:
    if not jtab or len(shipped) != len(cand):
        return compare_code_bytes(
            shipped, cand, set(reloc_offs), fixups, shipped_rva, shipped_func_len or len(shipped), ext_branch_offs
        )
    code_end = jtab[0][0]
    if code_end > len(shipped):
        return compare_code_bytes(
            shipped, cand, set(reloc_offs), fixups, shipped_rva, shipped_func_len or len(shipped), ext_branch_offs
        )
    ok, insn_i, n_s, n_c, err = compare_code_bytes(
        shipped[:code_end],
        cand[:code_end],
        {r for r in reloc_offs if r < code_end},
        {k: v for k, v in (fixups or {}).items() if k < code_end},
        shipped_rva,
        shipped_func_len or len(shipped),
        ext_branch_offs,
    )
    if not ok:
        return ok, insn_i, n_s, n_c, err

    pos = code_end
    jidx = 0
    while pos < len(shipped):
        if jidx < len(jtab) and jtab[jidx][0] == pos:
            _, tgt_off = jtab[jidx]
            jidx += 1
            if pos + 4 > len(shipped):
                return False, n_s, n_s, n_c, f"truncated jtab at +0x{pos:x}"
            got = struct.unpack_from("<I", shipped, pos)[0]
            exp = (shipped_rva + tgt_off) & 0xFFFFFFFF
            if got != exp:
                return False, n_s, n_s, n_c, f"jtab[+0x{pos:x}] got 0x{got:08x}, expected 0x{exp:08x}"
            pos += 4
        else:
            if shipped[pos] != cand[pos]:
                return False, n_s, n_s, n_c, f"tail[+0x{pos:x}] got 0x{shipped[pos]:02x}, expected 0x{cand[pos]:02x}"
            pos += 1
    if jidx != len(jtab):
        return False, n_s, n_s, n_c, "unmatched jtab entry"
    return True, n_s, n_s, n_c, None


# ============================================================================
# LTCG PE Function Analysis (independent)
# ============================================================================

_VOLATILE_GP_MASK = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 8) | (1 << 9) | (1 << 10) | (1 << 11)


def _step_ib_mask(mask: int, brva: int, ins: X64Insn) -> int:
    if ins.is_lea and ins.is_ip_rel and ins.dst_reg is not None:
        if ((brva + ins.offset + ins.length + ins.disp_val) & 0xFFFFFFFF) == 0:
            return mask | (1 << ins.dst_reg)
        return mask & ~(1 << ins.dst_reg)
    if ins.is_mov64_rr and ins.dst_reg is not None and ins.src_reg is not None:
        if (mask >> ins.src_reg) & 1:
            return mask | (1 << ins.dst_reg)
        return mask & ~(1 << ins.dst_reg)
    if ins.flow == "call" or ins.is_indirect_call:
        return mask & ~_VOLATILE_GP_MASK
    out = mask & ~ins.clobber_mask
    if ins.dst_reg is not None and not ins.is_cmp_or_test:
        out &= ~(1 << ins.dst_reg)
    return out


def _compute_cfg_must_ib(
    insns: list[X64Insn], func_start: int, fixups: dict[int, int], jtab: list[tuple[int, int]]
) -> list[int]:
    n = len(insns)
    if n == 0:
        return []
    off_to_idx = {ins.offset: i for i, ins in enumerate(insns)}
    jtab_offs = {off for off, _ in jtab}
    jt_starts = sorted({rel for rel in fixups.values() if rel in jtab_offs})
    jt_by_start: dict[int, list[int]] = {}
    all_jtab_tgts_set: set[int] = set()
    for idx_s, st in enumerate(jt_starts):
        nxt = jt_starts[idx_s + 1] if idx_s + 1 < len(jt_starts) else (1 << 30)
        tgts = sorted({off_to_idx[tgt] for off, tgt in jtab if st <= off < nxt and tgt in off_to_idx})
        jt_by_start[st] = tgts
        all_jtab_tgts_set.update(tgts)
    all_jtab_tgts = sorted(all_jtab_tgts_set)

    ind_targets: dict[int, list[int]] = {}
    for i, ins in enumerate(insns):
        if ins.flow == "indirect" and not ins.is_indirect_call:
            found = None
            for back in range(1, 13):
                if i - back < 0:
                    break
                prev = insns[i - back]
                if prev.flow != "next":
                    break
                for fo, rel_rva in fixups.items():
                    if prev.offset <= fo < prev.offset + prev.length and rel_rva in jt_by_start:
                        found = jt_by_start[rel_rva]
                        break
                if found is not None:
                    break
            ind_targets[i] = found if found is not None else all_jtab_tgts

    leaders = {0}
    for i, ins in enumerate(insns):
        if ins.flow in ("jmp", "jcc") and ins.branch_target_off is not None:
            ti = off_to_idx.get(ins.branch_target_off)
            if ti is not None:
                leaders.add(ti)
            if i + 1 < n:
                leaders.add(i + 1)
        elif ins.flow == "ret" or (ins.flow == "indirect" and not ins.is_indirect_call):
            if i + 1 < n:
                leaders.add(i + 1)
    leaders.update(all_jtab_tgts)
    leaders_sorted = sorted(leaders)
    blk_of = {s: bi for bi, s in enumerate(leaders_sorted)}
    blocks = [
        (s, leaders_sorted[bi + 1] if bi + 1 < len(leaders_sorted) else n)
        for bi, s in enumerate(leaders_sorted)
    ]
    nb = len(blocks)
    preds: list[list[int]] = [[] for _ in range(nb)]

    def add_edge(u: int, v: int) -> None:
        if u not in preds[v]:
            preds[v].append(u)

    for bi, (_s, e) in enumerate(blocks):
        last = insns[e - 1]
        if last.flow == "ret":
            pass
        elif last.flow == "jmp":
            if last.branch_target_off is not None and last.branch_target_off in off_to_idx:
                add_edge(bi, blk_of[off_to_idx[last.branch_target_off]])
        elif last.flow == "jcc":
            if last.branch_target_off is not None and last.branch_target_off in off_to_idx:
                add_edge(bi, blk_of[off_to_idx[last.branch_target_off]])
            if bi + 1 < nb:
                add_edge(bi, bi + 1)
        elif last.flow == "indirect" and not last.is_indirect_call:
            for ti in ind_targets.get(e - 1, []):
                add_edge(bi, blk_of[ti])
        else:
            if bi + 1 < nb:
                add_edge(bi, bi + 1)

    in_m: list[int | None] = [None] * nb
    out_m: list[int | None] = [None] * nb
    in_m[0] = 0
    for _ in range(64):
        changed = False
        for bi, (s, e) in enumerate(blocks):
            if bi > 0:
                pvals = [out_m[p] for p in preds[bi] if out_m[p] is not None]
                if not pvals:
                    continue
                nm = pvals[0]
                for pv in pvals[1:]:
                    nm &= pv
                if in_m[bi] != nm:
                    in_m[bi] = nm
                    changed = True
            if in_m[bi] is None:
                continue
            m = in_m[bi]
            for i in range(s, e):
                m = _step_ib_mask(m, func_start, insns[i])
            if out_m[bi] != m:
                out_m[bi] = m
                changed = True
        if not changed:
            break

    insn_in = [0] * n
    for bi, (s, e) in enumerate(blocks):
        m = in_m[bi] if in_m[bi] is not None else 0
        for i in range(s, e):
            insn_in[i] = m
            m = _step_ib_mask(m, func_start, insns[i])
    return insn_in


def analyze_pe_func(
    raw: bytes,
    func_start: int,
    func_end: int,
    tail_end: int,
    sec_ranges: list[tuple[int, int]] | None = None,
):
    pdata_len = min(len(raw), max(0, func_end - func_start))
    avail_len = min(len(raw), max(0, tail_end - func_start))
    eff_func_end = func_start + pdata_len
    eff_tail_end = func_start + avail_len

    insns_p1 = decode_stream(raw[:pdata_len])
    insn_starts = [func_start + ins.offset for ins in insns_p1]
    ib_regs: set[int] = set()
    reg_moves: list[tuple[int, int]] = []
    cand_refs: list[tuple[int, int | None, int | None, int, int, bool]] = []

    for ins in insns_p1:
        ip = func_start + ins.offset
        next_ip = ip + ins.length
        if ins.is_lea and ins.is_ip_rel and ins.dst_reg is not None:
            if ((next_ip + ins.disp_val) & 0xFFFFFFFF) == 0:
                ib_regs.add(ins.dst_reg)
        elif ins.is_mov_rr and ins.dst_reg is not None and ins.src_reg is not None:
            reg_moves.append((ins.dst_reg, ins.src_reg))

        if (
            not ins.is_ip_rel
            and ins.has_mem
            and ins.disp_size == 4
            and ins.disp_off is not None
            and ins.mem_base is not None
            and ins.mem_base != 4  # allow RBP when proven in ib_regs via lea rbp,[0]; never RSP
        ):
            disp_u = ins.disp_val & 0xFFFFFFFF
            if func_start < disp_u < eff_tail_end:
                is_lea_base = ins.is_lea and ins.mem_index is None
                scale = ins.mem_scale if ins.mem_index is not None else 0
                if scale in (1, 4) or is_lea_base:
                    cand_refs.append(
                        (ins.offset + ins.disp_off, ins.mem_base, ins.mem_index, disp_u, scale, is_lea_base)
                    )

    if ib_regs:
        for _ in range(3):
            changed = False
            for dst, src in reg_moves:
                if src in ib_regs and dst not in ib_regs:
                    ib_regs.add(dst)
                    changed = True
            if not changed:
                break

    jt_starts: list[int] = []
    cand_bt: set[int] = set()
    for _doff, base, idx, disp_u, scale, is_lea_base in cand_refs:
        if (scale == 4 or is_lea_base) and base in ib_regs:
            if (disp_u & 3) == 0 and disp_u not in jt_starts:
                jt_starts.append(disp_u)
        elif scale == 1 and (base in ib_regs or idx in ib_regs):
            cand_bt.add(disp_u)
    jt_starts.sort()

    confirmed_jt: set[int] = set()
    jtab: list[tuple[int, int]] = []
    max_jt_end = 0
    for jt_rva in jt_starts:
        valid_tgts = {r for r in insn_starts if r < jt_rva}
        if not valid_tgts:
            continue
        pos = jt_rva
        local: list[tuple[int, int]] = []
        while pos + 4 <= eff_tail_end:
            off = pos - func_start
            val = struct.unpack_from("<I", raw, off)[0]
            if val not in valid_tgts:
                break
            local.append((off, val - func_start))
            pos += 4
        if len(local) >= 2 or (len(local) == 1 and (jt_rva + 4) in cand_bt):
            confirmed_jt.add(jt_rva)
            max_jt_end = max(max_jt_end, pos)
            jtab.extend(local)
    jtab = sorted(set(jtab))

    code_end_rva = min(func_start + jtab[0][0], eff_func_end) if jtab else eff_func_end
    code_end_len = code_end_rva - func_start

    fixups: dict[int, int] = {}
    has_post_bt = False
    max_bt_start = 0
    if jtab:
        for doff, base, idx, disp_u, scale, is_lea_base in cand_refs:
            if doff >= code_end_len:
                continue
            if (scale == 4 or is_lea_base) and base in ib_regs and disp_u in confirmed_jt:
                fixups[doff] = disp_u - func_start
            elif scale == 1 and (base in ib_regs or idx in ib_regs) and code_end_rva <= disp_u < eff_tail_end:
                fixups[doff] = disp_u - func_start
                if disp_u >= max_jt_end:
                    has_post_bt = True
                    max_bt_start = max(max_bt_start, disp_u)

    if not jtab or max_jt_end <= eff_func_end:
        cmp_len = pdata_len
    elif not has_post_bt:
        cmp_len = max_jt_end - func_start
    else:
        end = avail_len
        min_end = min(avail_len, (max_bt_start - func_start) + 1)
        while end > min_end and raw[end - 1] == 0xCC:
            end -= 1
        cmp_len = end

    # Pass 2: collect relocs on [0..code_end_len)
    relocs: dict[int, str] = {}  # off -> "rip" | "ext" | "tls"
    reloc_targets: dict[int, int] = {}  # off -> built_target_rva
    insns_code = decode_stream(raw[:code_end_len])
    for ins in insns_code:
        if ins.is_ip_rel and ins.disp_size == 4 and ins.disp_off is not None:
            ro = ins.offset + ins.disp_off
            relocs[ro] = "rip"
            reloc_targets[ro] = (func_start + ins.offset + ins.length + ins.disp_val) & 0xFFFFFFFF
        if ins.flow in ("call", "jmp") and ins.imm_size == 4 and ins.imm_off is not None:
            tgt = (func_start + ins.offset + ins.length + ins.imm_val) & 0xFFFFFFFF
            if tgt < func_start or tgt >= eff_func_end:
                ro = ins.offset + ins.imm_off
                relocs[ro] = "ext"
                reloc_targets[ro] = tgt
    if sec_ranges and ib_regs:
        insn_in = _compute_cfg_must_ib(insns_code, func_start, fixups, jtab)
        for i, ins in enumerate(insns_code):
            m = insn_in[i]
            if m == 0 or ins.is_ip_rel or not ins.has_mem or ins.disp_size != 4 or ins.disp_off is None:
                continue
            ro = ins.offset + ins.disp_off
            if ro in fixups:
                continue
            base_is_ib = ins.mem_base is not None and bool((m >> ins.mem_base) & 1)
            idx_is_ib = ins.mem_index is not None and ins.mem_scale == 1 and bool((m >> ins.mem_index) & 1)
            if not base_is_ib and not idx_is_ib:
                continue
            disp_u = ins.disp_val & 0xFFFFFFFF
            if func_start <= disp_u < eff_tail_end:
                continue
            if any(lo <= disp_u < hi for lo, hi in sec_ranges):
                relocs[ro] = "rva"
                reloc_targets[ro] = disp_u
    for tls_off in find_tls_secrel_offsets(raw[:code_end_len]):
        relocs[tls_off] = "tls"

    return {
        "cmp_len": cmp_len,
        "code_end": code_end_len,
        "relocs": relocs,
        "reloc_targets": reloc_targets,
        "fixups": fixups,
        "jtab": jtab,
        "insns_code": insns_code,
    }


def pe_obj_code_sha256(built_code: bytes, info: dict, built_map: MsvcMapFile) -> str:
    code = bytearray(built_code)
    tags: list[tuple[int, str, str]] = []
    for off, kind in info["relocs"].items():
        hi = min(len(code), off + 4)
        code[off:hi] = b"\0" * (hi - off)
        if kind == "tls":
            nm = "tls_secrel"
        else:
            trva = info["reloc_targets"].get(off)
            if trva == 0:
                nm = "__ImageBase"
            elif trva is not None:
                nms = built_map.all_names_at_rva(trva)
                nm = nms[0] if nms else ""
            else:
                nm = ""
        tags.append((off, kind, nm))
    for off, rel_rva in info["fixups"].items():
        hi = min(len(code), off + 4)
        code[off:hi] = b"\0" * (hi - off)
        tags.append((off, "fixup", f"+0x{rel_rva:x}"))
    for off, tgt_off in info["jtab"]:
        hi = min(len(code), off + 4)
        code[off:hi] = b"\0" * (hi - off)
        tags.append((off, "jtab", f"+0x{tgt_off:x}"))
    h = hashlib.sha256()
    h.update(bytes(code))
    for off, kind, nm in sorted(tags):
        h.update(f"|{off}:{kind}:{nm}".encode())
    return h.hexdigest()


# ============================================================================
# Strict Reference Checkers (COFF & PE)
# ============================================================================

def verify_coff_refs(
    coff: CoffFile,
    sym_idx: int,
    obj_code: bytes,
    code_end: int,
    raw_relocs: list[tuple[int, int, int]],
    shipped_pe: Pe64File,
    shipped_bytes: bytes,
    shipped_rva: int,
    smap: GroundSymbolMap,
) -> dict:
    sym = coff.symbols[sym_idx]
    start = sym["value"]
    tls_valid = find_tls_secrel_offsets(obj_code[:code_end])
    insns = decode_stream(obj_code[:code_end])

    resolved = 0
    unresolved = 0
    mismatches: list[dict] = []
    tu_cache: dict[tuple[int, int], bool] = {}
    tls_sym_vals: dict[str, int] = {}

    for ro, symi, rtype in raw_relocs:
        if rtype not in REL32_TYPES or not (start <= ro < start + code_end):
            continue
        rel_off = ro - start
        if rel_off + 4 > len(shipped_bytes) or rel_off + 4 > len(obj_code):
            continue
        ts = coff.symbols[symi] if symi < len(coff.symbols) else None
        cand_name = ts["name"] if ts else ""

        if rtype == REL_SECREL:
            sv = struct.unpack_from("<I", shipped_bytes, rel_off)[0]
            if rel_off not in tls_valid:
                mismatches.append({
                    "offset": rel_off,
                    "kind": "tls",
                    "cand_sym": cand_name,
                    "shipped_rva": f"0x{sv:06x}",
                    "reason": "SECREL reloc 11 outside verified gs:[0x58] TLS guard",
                })
            elif shipped_pe.tls_total_size and sv + 4 > shipped_pe.tls_total_size:
                mismatches.append({
                    "offset": rel_off,
                    "kind": "tls",
                    "cand_sym": cand_name,
                    "shipped_rva": f"0x{sv:06x}",
                    "reason": f"SECREL offset 0x{sv:x} exceeds shipped .tls template size 0x{shipped_pe.tls_total_size:x}",
                })
            elif cand_name in tls_sym_vals:
                if tls_sym_vals[cand_name] == sv:
                    resolved += 1
                else:
                    pv = tls_sym_vals[cand_name]
                    mismatches.append({
                        "offset": rel_off,
                        "kind": "tls",
                        "cand_sym": cand_name,
                        "shipped_rva": f"0x{sv:06x}",
                        "expected_rva": f"0x{pv:06x}",
                        "reason": f"inconsistent SECREL offset for `{cand_name}`: expected 0x{pv:x}, got 0x{sv:x}",
                    })
            else:
                tls_sym_vals[cand_name] = sv
                resolved += 1
            continue

        ins = next((x for x in insns if x.offset <= rel_off < x.offset + x.length), None)
        if ins is None:
            unresolved += 1
            continue

        if rtype == REL_ADDR32NB:
            sv = struct.unpack_from("<I", shipped_bytes, rel_off)[0]
            addend = struct.unpack_from("<i", obj_code, rel_off)[0]
            if ts and ts["sec"] == sym["sec"]:
                toff = ts["value"] + addend - start
                if toff >= 0:
                    exp = (shipped_rva + toff) & 0xFFFFFFFF
                    if sv == exp:
                        resolved += 1
                    else:
                        mismatches.append({
                            "offset": rel_off,
                            "kind": "data",
                            "cand_sym": cand_name,
                            "shipped_rva": f"0x{sv:06x}",
                            "expected_rva": f"0x{exp:06x}",
                            "reason": f"ADDR32NB intra-section mismatch (expected 0x{exp:06x})",
                        })
                    continue
            st, reason, exp = check_symbol_map(cand_name, addend, shipped_pe, sv, smap)
            if st == "resolved":
                resolved += 1
            elif st == "mismatch":
                mismatches.append({
                    "offset": rel_off, "kind": "data", "cand_sym": cand_name,
                    "shipped_rva": f"0x{sv:06x}",
                    **({"expected_rva": f"0x{exp:06x}"} if exp is not None else {}),
                    "reason": reason,
                })
            else:
                unresolved += 1
            continue

        # REL32..REL32_5
        ship_disp = struct.unpack_from("<i", shipped_bytes, rel_off)[0]
        ship_tgt = (shipped_rva + ins.offset + ins.length + ship_disp) & 0xFFFFFFFF
        addend = struct.unpack_from("<i", obj_code, rel_off)[0]

        if cand_name == "__ImageBase":
            if ship_tgt == 0:
                resolved += 1
            else:
                mismatches.append({
                    "offset": rel_off, "kind": "data", "cand_sym": "__ImageBase",
                    "shipped_rva": f"0x{ship_tgt:06x}", "expected_rva": "0x000000",
                    "reason": f"__ImageBase expected 0, got 0x{ship_tgt:06x}",
                })
            continue

        # Path A: read-only constant / string literal in COFF
        const_done = False
        if ts and 1 <= ts["sec"] <= len(coff.sections):
            tsec_idx = ts["sec"] - 1
            tsec = coff.sections[tsec_idx]
            doff = ts["value"] + addend
            if (
                not (tsec["chars"] & (IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_WRITE))
                and not is_rtti_name(cand_name)
                and not cand_name.startswith("__imp_")
                and ins.flow != "indirect"
                and ship_tgt not in shipped_pe.imports
                and 0 <= doff < len(coff.section_data(tsec_idx))
            ):
                sdata = coff.section_data(tsec_idx)
                srels = coff.relocs(tsec_idx)

                def has_rel(st_off: int, ln: int) -> bool:
                    return any(ro + 4 > st_off and ro < st_off + ln for ro, _, _ in srels)

                cand_bytes: bytes | None = None
                ckind = "data"
                if cand_name.startswith("??_C@_0"):
                    cand_bytes = extract_ascii_zstr(sdata, doff, True)
                    if cand_bytes is not None:
                        ckind = "string"
                elif cand_name.startswith("??_C@_1"):
                    cand_bytes = extract_utf16_zstr(sdata, doff)
                    if cand_bytes is not None:
                        ckind = "string"
                if cand_bytes is None:
                    w = const_width_from_name(cand_name)
                    if w is not None and doff + w <= len(sdata):
                        cand_bytes = sdata[doff : doff + w]
                    elif not ins.is_lea and 0 < ins.mem_size <= 64 and doff + ins.mem_size <= len(sdata):
                        cand_bytes = sdata[doff : doff + ins.mem_size]
                    elif ins.is_lea:
                        cand_bytes = extract_ascii_zstr(sdata, doff, False)
                        ckind = "string"

                if cand_bytes is not None and not has_rel(doff, len(cand_bytes)):
                    sb = shipped_pe.read_rva(ship_tgt, len(cand_bytes))
                    if sb == cand_bytes:
                        resolved += 1
                    else:
                        mismatches.append({
                            "offset": rel_off, "kind": ckind, "cand_sym": cand_name,
                            "shipped_rva": f"0x{ship_tgt:06x}",
                            "reason": f"{ckind} constant `{cand_name}` bytes differ at 0x{ship_tgt:06x}",
                        })
                    const_done = True
        if const_done:
            continue

        # Path B: ground-truth symbol map + IAT + RTTI reverse
        st, reason, exp = check_symbol_map(cand_name, addend, shipped_pe, ship_tgt, smap)
        if st == "resolved":
            resolved += 1
            continue
        if st == "mismatch":
            mismatches.append({
                "offset": rel_off, "kind": "function" if ins.flow in ("call", "jmp") else "data",
                "cand_sym": cand_name, "shipped_rva": f"0x{ship_tgt:06x}",
                **({"expected_rva": f"0x{exp:06x}"} if exp is not None else {}),
                "reason": reason,
            })
            continue

        # Path C: same-TU defined function consistency
        if ts and ts["sec"] >= 1 and (ts["type"] & 0x20):
            if symi == sym_idx:
                if ship_tgt == shipped_rva:
                    resolved += 1
                else:
                    mismatches.append({
                        "offset": rel_off, "kind": "function", "cand_sym": cand_name,
                        "shipped_rva": f"0x{ship_tgt:06x}",
                        "expected_rva": f"0x{shipped_rva:06x}",
                        "reason": f"self-recursive TU function `{cand_name}` expected 0x{shipped_rva:06x}, shipped calls 0x{ship_tgt:06x}",
                    })
            else:
                key = (symi, ship_tgt)
                if key not in tu_cache:
                    tu_cache[key] = _verify_same_tu_coff(coff, symi, shipped_pe, ship_tgt)
                if tu_cache[key]:
                    resolved += 1
                else:
                    unresolved += 1
            continue

        unresolved += 1

    return _summarize_refs(resolved, unresolved, mismatches)


def _verify_same_tu_coff(coff: CoffFile, symi: int, shipped_pe: Pe64File, ship_tgt: int) -> bool:
    ch = shipped_pe.lookup_chain(ship_tgt)
    if ch is not None:
        if ch[0] != ship_tgt:
            return False
        s_begin, s_size = ch[0], ch[1] - ch[0]
    else:
        f = shipped_pe.lookup_func(ship_tgt)
        if f is None or f[0] != ship_tgt:
            return False
        s_begin, s_size = f[0], f[1] - f[0]
    ocode, rels, jtab, _ = coff.extract_func(symi, s_size)
    cmp_len = len(ocode) if (jtab and jtab[0][0] == s_size and len(ocode) > s_size) else s_size
    sb = shipped_pe.read_rva(s_begin, cmp_len)
    if sb is None:
        return False
    ok, *_ = compare_with_jtab(sb, s_begin, ocode, rels, jtab)
    return ok


def verify_pe_refs(
    built_pe: Pe64File,
    built_start: int,
    built_code: bytes,
    info: dict,
    built_map: MsvcMapFile,
    shipped_pe: Pe64File,
    shipped_bytes: bytes,
    shipped_rva: int,
    smap: GroundSymbolMap,
) -> dict:
    code_end = info["code_end"]
    insns = info["insns_code"]
    resolved = 0
    unresolved = 0
    mismatches: list[dict] = []
    tu_cache: dict[tuple[int, int], bool] = {}
    pe_tls_vals: dict[int, int] = {}

    for rel_off in sorted(info["relocs"]):
        kind = info["relocs"][rel_off]
        if rel_off >= code_end or rel_off + 4 > len(shipped_bytes):
            continue
        if kind == "tls":
            sv = struct.unpack_from("<I", shipped_bytes, rel_off)[0]
            bv = struct.unpack_from("<I", built_code, rel_off)[0]
            if shipped_pe.tls_total_size and sv + 4 > shipped_pe.tls_total_size:
                mismatches.append({
                    "offset": rel_off,
                    "kind": "tls",
                    "cand_sym": f"tls+0x{bv:x}",
                    "shipped_rva": f"0x{sv:06x}",
                    "reason": f"PE TlsSecRel offset 0x{sv:x} exceeds shipped .tls template size 0x{shipped_pe.tls_total_size:x}",
                })
            elif bv in pe_tls_vals:
                if pe_tls_vals[bv] == sv:
                    resolved += 1
                else:
                    pv = pe_tls_vals[bv]
                    mismatches.append({
                        "offset": rel_off,
                        "kind": "tls",
                        "cand_sym": f"tls+0x{bv:x}",
                        "shipped_rva": f"0x{sv:06x}",
                        "expected_rva": f"0x{pv:06x}",
                        "reason": f"inconsistent PE TlsSecRel offset for built tls+0x{bv:x}: expected 0x{pv:x}, got 0x{sv:x}",
                    })
            else:
                pe_tls_vals[bv] = sv
                resolved += 1
            continue
        ins = next((x for x in insns if x.offset <= rel_off < x.offset + x.length), None)
        if ins is None:
            unresolved += 1
            continue

        built_tgt = info["reloc_targets"][rel_off]
        if kind == "rva":
            ship_tgt = struct.unpack_from("<I", shipped_bytes, rel_off)[0]
            if shipped_pe.section_of_rva(ship_tgt) is None:
                cnames_bad = built_map.all_names_at_rva(built_tgt)
                primary_bad = cnames_bad[0] if cnames_bad else f"pe:0x{built_tgt:06x}"
                mismatches.append({
                    "offset": rel_off,
                    "kind": "data",
                    "cand_sym": primary_bad,
                    "shipped_rva": f"0x{ship_tgt:06x}",
                    "reason": f"ImageBaseRva target 0x{ship_tgt:06x} is outside shipped PE sections",
                })
                continue
        else:
            ship_disp = struct.unpack_from("<i", shipped_bytes, rel_off)[0]
            ship_tgt = (shipped_rva + ins.offset + ins.length + ship_disp) & 0xFFFFFFFF

        if built_tgt == 0:
            if ship_tgt == 0:
                resolved += 1
            else:
                mismatches.append({
                    "offset": rel_off, "kind": "data", "cand_sym": "__ImageBase",
                    "shipped_rva": f"0x{ship_tgt:06x}", "expected_rva": "0x000000",
                    "reason": f"__ImageBase expected 0, got 0x{ship_tgt:06x}",
                })
            continue

        cnames = built_map.all_names_at_rva(built_tgt)
        primary = cnames[0] if cnames else f"pe:0x{built_tgt:06x}"

        # Path A: read-only constant / string in built PE .rdata
        const_done = False
        bsec = built_pe.section_of_rva(built_tgt)
        if (
            bsec is not None
            and not (bsec["chars"] & (IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_WRITE))
            and not any(is_rtti_name(n) or n.startswith("__imp_") for n in cnames)
            and ins.flow != "indirect"
            and ship_tgt not in shipped_pe.imports
            and not (ins.mem_index is not None and not cnames)
        ):
            boff = built_pe.rva_to_off(built_tgt)
            sec_lim = min(len(built_pe.data), bsec["rptr"] + bsec["rsize"])
            if boff is not None and boff < sec_lim:
                def has_brel(ln: int) -> bool:
                    return any(r in built_pe.base_relocs for r in range(max(0, built_tgt - 7), built_tgt + ln))

                cand_bytes: bytes | None = None
                ckind = "data"
                if any(n.startswith("??_C@_0") for n in cnames):
                    cand_bytes = extract_ascii_zstr(built_pe.data[:sec_lim], boff, True)
                    if cand_bytes is not None:
                        ckind = "string"
                elif any(n.startswith("??_C@_1") for n in cnames):
                    cand_bytes = extract_utf16_zstr(built_pe.data[:sec_lim], boff)
                    if cand_bytes is not None:
                        ckind = "string"
                if cand_bytes is None:
                    w = next((const_width_from_name(n) for n in cnames if const_width_from_name(n)), None)
                    if w is not None and boff + w <= sec_lim:
                        cand_bytes = built_pe.data[boff : boff + w]
                    elif not ins.is_lea and 0 < ins.mem_size <= 64 and boff + ins.mem_size <= sec_lim:
                        cand_bytes = built_pe.data[boff : boff + ins.mem_size]
                    elif ins.is_lea:
                        cand_bytes = extract_ascii_zstr(built_pe.data[:sec_lim], boff, False)
                        ckind = "string"

                if cand_bytes is not None and not has_brel(len(cand_bytes)):
                    sb = shipped_pe.read_rva(ship_tgt, len(cand_bytes))
                    if sb == cand_bytes:
                        resolved += 1
                    else:
                        mismatches.append({
                            "offset": rel_off, "kind": ckind, "cand_sym": primary,
                            "shipped_rva": f"0x{ship_tgt:06x}",
                            "reason": f"PE {ckind} constant at 0x{built_tgt:06x} differs from shipped at 0x{ship_tgt:06x}",
                        })
                    const_done = True
        if const_done:
            continue

        # Path B: ground-truth symbol map + IAT + RTTI
        sym_res = False
        sym_mm = None
        for cname in cnames:
            st, reason, exp = check_symbol_map(cname, 0, shipped_pe, ship_tgt, smap)
            if st == "resolved":
                sym_res = True
                break
            if st == "mismatch" and sym_mm is None:
                sym_mm = {
                    "offset": rel_off, "kind": "function" if ins.flow in ("call", "jmp") else "data",
                    "cand_sym": cname, "shipped_rva": f"0x{ship_tgt:06x}",
                    **({"expected_rva": f"0x{exp:06x}"} if exp is not None else {}),
                    "reason": reason,
                }
        if sym_res:
            resolved += 1
            continue
        if sym_mm is not None:
            mismatches.append(sym_mm)
            continue

        # Path C: same-TU compiled .pdata function (excludes .pdata-less auto-stubs)
        if built_pe.lookup_func(built_tgt) is not None:
            if built_tgt == built_start:
                if ship_tgt == shipped_rva:
                    resolved += 1
                else:
                    mismatches.append({
                        "offset": rel_off, "kind": "function", "cand_sym": primary,
                        "shipped_rva": f"0x{ship_tgt:06x}",
                        "expected_rva": f"0x{shipped_rva:06x}",
                        "reason": f"self-recursive PE function expected 0x{shipped_rva:06x}, shipped calls 0x{ship_tgt:06x}",
                    })
            else:
                key = (built_tgt, ship_tgt)
                if key not in tu_cache:
                    tu_cache[key] = _verify_same_tu_pe(built_pe, built_tgt, shipped_pe, ship_tgt)
                if tu_cache[key]:
                    resolved += 1
                else:
                    unresolved += 1
            continue

        unresolved += 1

    return _summarize_refs(resolved, unresolved, mismatches)


def _verify_same_tu_pe(built_pe: Pe64File, btgt: int, shipped_pe: Pe64File, stgt: int) -> bool:
    bch = built_pe.lookup_chain(btgt)
    if bch is not None:
        if bch[0] != btgt:
            return False
        b_begin, b_end = bch[0], bch[1]
    else:
        bf = built_pe.lookup_func(btgt)
        if bf is None or bf[0] != btgt:
            return False
        b_begin, b_end = bf[0], bf[1]

    sch = shipped_pe.lookup_chain(stgt)
    if sch is not None:
        if sch[0] != stgt:
            return False
        s_begin, s_size = sch[0], sch[1] - sch[0]
    else:
        sf = shipped_pe.lookup_func(stgt)
        if sf is None or sf[0] != stgt:
            return False
        s_begin, s_size = sf[0], sf[1] - sf[0]

    if b_end - b_begin != s_size:
        return False
    sec_end = built_pe.section_raw_end_rva(b_begin) or b_end
    next_pd = built_pe.next_pdata_rva(b_end) or sec_end
    tail_end = max(b_end, min(next_pd, sec_end, b_end + 8192))
    raw = built_pe.read_rva(b_begin, tail_end - b_begin)
    if raw is None:
        return False
    sec_ranges = [(s["va"], s["va"] + max(s["vsize"], s["rsize"])) for s in built_pe.sections]
    info = analyze_pe_func(raw, b_begin, b_end, tail_end, sec_ranges)
    bcode = raw[: info["cmp_len"]]
    cmp_len = len(bcode) if (info["jtab"] and info["jtab"][0][0] == s_size and len(bcode) > s_size) else s_size
    sb = shipped_pe.read_rva(s_begin, cmp_len)
    if sb is None:
        return False
    ext_offs = {o for o, k in info["relocs"].items() if k == "ext"}
    ok, *_ = compare_with_jtab(
        sb, s_begin, bcode, sorted(info["relocs"].keys()), info["jtab"],
        fixups=info["fixups"], shipped_func_len=s_size, ext_branch_offs=ext_offs,
    )
    return ok


def _summarize_refs(resolved: int, unresolved: int, mismatches: list[dict]) -> dict:
    mm = len(mismatches)
    tot = resolved + unresolved + mm
    if mm > 0:
        tier = "ref-mismatch"
    elif unresolved == 0:
        tier = "exact-refs"
    else:
        tier = "masked"
    return {
        "ref_tier": tier,
        "refs_total": tot,
        "refs_resolved": resolved,
        "refs_unresolved": unresolved,
        "refs_mismatched": mm,
        "ref_mismatches": mismatches,
    }


def _unstrict_refs(reloc_count: int) -> dict:
    return {
        "ref_tier": "exact-refs" if reloc_count == 0 else "masked",
        "refs_total": reloc_count,
        "refs_resolved": 0,
        "refs_unresolved": reloc_count,
        "refs_mismatched": 0,
        "ref_mismatches": [],
    }


# ============================================================================
# Top-Level Verification Entrypoints
# ============================================================================

def load_shipped(reference_dir: Path, module: str) -> Pe64File:
    p = Path(module)
    full = p if (p.is_absolute() or p.exists()) else (reference_dir / module)
    return Pe64File(full)


def load_symbols_opt(data_dir: Path, module: str, strict_refs: bool, symbols: Path | None) -> GroundSymbolMap | None:
    if symbols is not None:
        return GroundSymbolMap.load(symbols)
    if strict_refs:
        base = Path(module).name
        return GroundSymbolMap.load(data_dir / "symbols" / f"{base}.json")
    return None


def verify_obj(
    shipped_pe: Pe64File,
    module: str,
    rva: int,
    obj_path: Path,
    sym_needle: str,
    smap: GroundSymbolMap | None,
) -> tuple[int, dict]:
    f = shipped_pe.lookup_func(rva)
    if f is None:
        raise ValueError(f"rva 0x{rva:x} not in .pdata")

    coff = CoffFile(obj_path)
    hits = coff.find_symbol(sym_needle)
    if not hits:
        raise ValueError(f"symbol not found: {sym_needle}")
    if len(hits) > 1:
        raise ValueError(f"ambiguous symbol: {[coff.symbols[i]['name'] for i in hits]}")
    sym_idx = hits[0]
    sym_name = coff.symbols[sym_idx]["name"]
    obj_sha = coff.obj_code_sha256(sym_idx)

    # Full chain mandatory when rva is part of a coalesced CHAININFO chain!
    ch = shipped_pe.lookup_chain(rva)
    if ch is not None:
        target_begin = ch[0]
        fsize = ch[1] - ch[0]
        chain_chunks = [f"0x{c[0]:06x}({c[1] - c[0]}B)" for c in ch[2]]
    else:
        target_begin = f[0]
        fsize = f[1] - f[0]
        chain_chunks = None

    obj_code, rel_offs, jtab, raw_relocs = coff.extract_func(sym_idx, fsize)
    cmp_len = len(obj_code) if (jtab and jtab[0][0] == fsize and len(obj_code) > fsize) else fsize
    shipped = shipped_pe.read_rva(target_begin, cmp_len)
    if shipped is None:
        raise ValueError(f"shipped bytes unavailable for 0x{target_begin:06x}")

    ok, insn_i, n_s, n_o, err = compare_with_jtab(shipped, target_begin, obj_code, rel_offs, jtab)
    if ok and smap is not None:
        code_end = jtab[0][0] if jtab else len(obj_code)
        rsum = verify_coff_refs(coff, sym_idx, obj_code, code_end, raw_relocs, shipped_pe, shipped, target_begin, smap)
        if rsum["refs_mismatched"] > 0:
            ok = False
    else:
        rsum = _unstrict_refs(len(rel_offs))

    out = {
        "comparator": "recheck.py",
        "module": module,
        "sym": sym_name,
        "rva": target_begin,
        "size": fsize,
        "obj_size": len(obj_code),
        "relocs": len(rel_offs),
        "ref_tier": rsum["ref_tier"],
        "refs_total": rsum["refs_total"],
        "refs_resolved": rsum["refs_resolved"],
        "refs_unresolved": rsum["refs_unresolved"],
        "refs_mismatched": rsum["refs_mismatched"],
        "obj_code_sha256": obj_sha,
        "match": ok,
        "insn": insn_i,
        "n_s": n_s,
        "n_o": n_o,
    }
    if rsum["ref_mismatches"]:
        out["ref_mismatches"] = rsum["ref_mismatches"]
    if chain_chunks is not None:
        out["chain_chunks"] = chain_chunks
    if err is not None:
        out["error"] = err
    return (0 if ok else 1), out


def verify_pe(
    shipped_pe: Pe64File,
    module: str,
    rva: int,
    pe_path: Path,
    pe_rva_opt: int | None,
    map_path: Path | None,
    sym_opt: str | None,
    smap: GroundSymbolMap | None,
) -> tuple[int, dict]:
    sf = shipped_pe.lookup_func(rva)
    if sf is None:
        raise ValueError(f"rva 0x{rva:x} not in .pdata")
    sch = shipped_pe.lookup_chain(rva)

    built_pe = Pe64File(pe_path)
    built_map = MsvcMapFile.load(built_pe, map_path)

    if pe_rva_opt is not None:
        target_pe_rva = pe_rva_opt
        nms = built_map.code_names_at_rva(pe_rva_opt)
        sym_name = nms[0] if nms else f"sub_0x{pe_rva_opt:06x}"
    elif sym_opt is not None:
        hits = built_map.find_symbol(sym_opt)
        if not hits:
            raise ValueError(f"symbol not found in PE map/exports: {sym_opt}")
        if len(hits) > 1:
            raise ValueError(f"ambiguous PE symbol: {hits}")
        target_pe_rva, sym_name = hits[0]
    else:
        raise ValueError("with --pe, provide --pe-rva or [--map] --sym")

    # Full chain mandatory when shipped rva is part of a coalesced CHAININFO chain!
    if sch is not None:
        s_begin, s_end = sch[0], sch[1]
        chain_chunks = [f"0x{c[0]:06x}({c[1] - c[0]}B)" for c in sch[2]]
    else:
        s_begin, s_end = sf[0], sf[1]
        chain_chunks = None
    s_pdata_sz = s_end - s_begin

    bch = built_pe.lookup_chain(target_pe_rva)
    if bch is not None and bch[0] == target_pe_rva:
        b_begin, b_end = bch[0], bch[1]
    elif built_pe.lookup_func(target_pe_rva) is not None:
        bf = built_pe.lookup_func(target_pe_rva)
        b_begin, b_end = bf[0], bf[1]
    else:
        sec_end = built_pe.section_raw_end_rva(target_pe_rva)
        if sec_end is None:
            raise ValueError(f"pe-rva 0x{target_pe_rva:x} not mapped in built PE")
        next_m = built_map.next_code_rva(target_pe_rva) or sec_end
        next_p = built_pe.next_pdata_rva(target_pe_rva + 1) or sec_end
        raw_end = min(next_m, next_p, sec_end)
        raw_leaf = built_pe.read_rva(target_pe_rva, raw_end - target_pe_rva) or b""
        end_i = len(raw_leaf)
        while end_i > s_pdata_sz and raw_leaf[end_i - 1] == 0xCC:
            end_i -= 1
        b_begin, b_end = target_pe_rva, target_pe_rva + end_i

    sec_end = built_pe.section_raw_end_rva(b_begin) or b_end
    next_pd = built_pe.next_pdata_rva(b_end) or sec_end
    tail_end = max(b_end, min(next_pd, sec_end, b_end + 8192))
    raw = built_pe.read_rva(b_begin, tail_end - b_begin)
    if raw is None:
        raise ValueError(f"built PE bytes unavailable for 0x{b_begin:06x}")
    sec_ranges = [(s["va"], s["va"] + max(s["vsize"], s["rsize"])) for s in built_pe.sections]
    info = analyze_pe_func(raw, b_begin, b_end, tail_end, sec_ranges)
    built_code = raw[: info["cmp_len"]]
    b_pdata_sz = b_end - b_begin
    cmp_len = (
        len(built_code)
        if (info["jtab"] and info["jtab"][0][0] == b_pdata_sz and len(built_code) > b_pdata_sz and s_pdata_sz == b_pdata_sz)
        else s_pdata_sz
    )
    shipped = shipped_pe.read_rva(s_begin, cmp_len)
    if shipped is None:
        raise ValueError(f"shipped bytes unavailable for 0x{s_begin:06x}")

    ext_offs = {o for o, k in info["relocs"].items() if k == "ext"}
    ok, insn_i, n_s, n_o, err = compare_with_jtab(
        shipped, s_begin, built_code, sorted(info["relocs"].keys()), info["jtab"],
        fixups=info["fixups"], shipped_func_len=s_pdata_sz, ext_branch_offs=ext_offs,
    )
    obj_sha = pe_obj_code_sha256(built_code, info, built_map)

    if ok and smap is not None:
        rsum = verify_pe_refs(
            built_pe, b_begin, built_code, info, built_map, shipped_pe, shipped, s_begin, smap
        )
        if rsum["refs_mismatched"] > 0:
            ok = False
    else:
        rsum = _unstrict_refs(len(info["relocs"]))

    out = {
        "comparator": "recheck.py",
        "module": module,
        "sym": sym_name,
        "rva": s_begin,
        "pe_rva": f"0x{b_begin:06x}",
        "size": s_pdata_sz,
        "obj_size": len(built_code),
        "relocs": len(info["relocs"]),
        "ref_tier": rsum["ref_tier"],
        "refs_total": rsum["refs_total"],
        "refs_resolved": rsum["refs_resolved"],
        "refs_unresolved": rsum["refs_unresolved"],
        "refs_mismatched": rsum["refs_mismatched"],
        "obj_code_sha256": obj_sha,
        "match": ok,
        "insn": insn_i,
        "n_s": n_s,
        "n_o": n_o,
    }
    if rsum["ref_mismatches"]:
        out["ref_mismatches"] = rsum["ref_mismatches"]
    if chain_chunks is not None:
        out["chain_chunks"] = chain_chunks
    if err is not None:
        out["error"] = err
    return (0 if ok else 1), out


def main() -> int:
    ap = argparse.ArgumentParser(description="Compare a compiled x64 function with a reference binary")
    ap.add_argument("--reference-dir", type=Path, default=DEFAULT_REFERENCE_DIR)
    ap.add_argument("--data-dir", type=Path, default=DEFAULT_DATA_DIR)
    ap.add_argument("--module", required=True)
    ap.add_argument("--rva", required=True, type=parse_int)
    ap.add_argument("--obj", type=Path, default=None)
    ap.add_argument("--pe", type=Path, default=None)
    ap.add_argument("--pe-rva", type=parse_int, default=None)
    ap.add_argument("--map", type=Path, default=None)
    ap.add_argument("--sym", default=None)
    ap.add_argument("--strict-refs", action="store_true")
    ap.add_argument("--symbols", type=Path, default=None)
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()

    try:
        if bool(args.obj) == bool(args.pe):
            raise ValueError("provide exactly one of --obj or --pe")
        shipped_pe = load_shipped(args.reference_dir, args.module)
        smap = load_symbols_opt(args.data_dir, args.module, args.strict_refs, args.symbols)
        if args.obj is not None:
            if not args.sym:
                raise ValueError("with --obj, --sym is required")
            code, out = verify_obj(shipped_pe, args.module, args.rva, args.obj, args.sym, smap)
        else:
            code, out = verify_pe(
                shipped_pe, args.module, args.rva, args.pe, args.pe_rva, args.map, args.sym, smap
            )
    except Exception as e:
        print(f"error: {e}", file=sys.stderr)
        return 1

    print(json.dumps(out, indent=2))
    return code


if __name__ == "__main__":
    raise SystemExit(main())
