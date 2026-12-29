# Contributing & Agent Guide (`AGENTS.md`)

This document is a self-contained operational guide for human contributors and AI coding agents working on **The Dota Underlords Archive** (`APeachyPurplePlatypus/The_Dota_Underlords_Archive`).

The goal of this repository is to reconstruct authentic, readable C++ source code that compiles byte-identically to the shipped Windows x64 binaries of **Dota Underlords (PC, Steam Build 552, Nov 2023)**: `client.dll`, `server.dll`, and `host.dll` (**147,704** `.pdata` function entries / **27.56 MB** of code in scope).

---

## 1. Legal & Scope Boundaries

1. **Static analysis only (VAC-protected game).** Obtain `client.dll`, `server.dll`, and `host.dll` (Windows x64, Build 552) legally on your own machine and keep them read-only. Never modify the game installation, and never attach runtime debuggers, memory editors, or injectors to a live game process.
2. **Never commit copyrighted or machine-local artifacts.** This repository tracks reconstructed C++ sources, shared headers, match metadata, and verification tools only. Never commit or upload:
   - Shipped `.dll` / `.exe` binaries, `.obj` / `.pdb` / `.map` build outputs, or raw disassembly dumps.
   - Copied third-party or Valve SDK source files (write clean-room reconstructions backed by binary evidence).
   - Vendored external libraries (such as protobuf 3.5.1 sources) or personal paths/credentials.
3. **Windows x64 Build 552 only.** All match records in `data/matches/` target the Windows x64 MSVC build.

---

## 2. Repository Layout

| Path | Purpose |
|---|---|
| `bytematch/` | Rust byte-level comparator, disassembler, xref finder, and PE/COFF scanner (`bytematch.exe`) |
| `tools/recheck.py` | Independent Python second comparator (zero external dependencies) |
| `tools/proof_class.py` | Classifies match records into `confirmed`, `unbound`, or `own-helper` |
| `tools/test_proof_class.py` | Unit tests for `tools/proof_class.py` |
| `tools/progress.py` | Regenerates `docs/progress.svg` and prints module coverage totals from a local `.pdata` inventory |
| `data/matches/{client,server,host}.jsonl` | Match records sorted by decimal `rva` (one JSON object per line) |
| `data/matches/closures.json` | Canonical include-closure file lists keyed by 16-hex `closure_id` |
| `data/own-helper-rows.tsv` | Generated protobuf records that require a project helper file (excluded from confirmed headline totals) |
| `work/include/source2/` | Shared C++ class, struct, enum, and interface headers |
| `work/protos/` & `work/protos/gen/` | `.proto` schemas and unmodified `protoc 3.5.1` generated C++ files |
| `work/src/<module>/` | Standalone C++ translation units (`client.dll/`, `server.dll/`, `host.dll/`) |
| `work/src/tus/` | Multi-function translation units and `/GL` LTCG link groups (`*.cpp` + `*.group.json`) |
| `work/toolchain/shims/` | Build shims (e.g., `msvc_stl_hash_compare.h` for protobuf 3.5.1 on newer MSVC STL) |
| `docs/` | Comparator guides (`bytematch.md`, `usage.md`, `how-it-works.md`) and `progress.svg` |
| `example/` | Standalone smoke test verifying `bytematch` + `tools/recheck.py` against a tiny locally built DLL |

---

## 3. Environment Setup (Fresh Windows Machine)

### Prerequisites
- **OS:** Windows 10 or 11 (x64).
- **Git:** Configure LF line endings so source hashes match across machines (enforced by `.gitattributes`):
  ```powershell
  git config core.autocrlf false
  ```
- **Rust (Cargo):** Current stable Rust toolchain for building `bytematch`.
- **Python 3.10+:** Standard library only; no `pip` packages are required for `tools/recheck.py`, `tools/proof_class.py`, or `tools/progress.py`.
- **GitHub CLI (`gh`):** Optional, recommended for inspecting open PRs and opening pull requests.
- **MSVC x64 Toolsets & Windows 10 SDK** (Visual Studio 2019 / Build Tools):
  - **Primary toolset (`game`, `engine`, `tier1`, `panorama`, `mathlib`, `gcsdk`, `pcre`, `snappy`, `tinyexr`):** MSVC **`14.29.30148`** (`cl.exe` / `c2.dll` `19.29.30148`, Visual Studio 2019 `16.11.24`–`16.11.26`).
    - Canonical `compiler_sha256`: `114e0dfb41ebafe4686b7607cd621a8f349c1fb26df9439b03a2beb0ccc9f40e`
    - Important: newer `14.29` point releases (such as `19.29.30159` / VS 16.11.27+) differ in back-end scheduling and lookup codegen. Always verify against `14.29.30148`.
  - **Generated protobuf / CRT (`protobuf_gen`, `crt_ucrt`):** MSVC **`14.29.30037`** (`19.29.30040`).
  - **Prebuilt VS 2015 static libraries (`libprotobuf`, `etc2comp`):** MSVC **`14.0`** (`19.00.24247`).
  - **Windows 10 SDK:** e.g., `10.0.22621.0` (`ucrt`, `um`, `shared` include directories).
  - **Optional (only for protobuf-dependent TUs):** Unmodified Protobuf `3.5.1` source headers placed locally at `work/vendor/protobuf-3.5.1/src` (untracked; never commit).

### Build `bytematch` and Run the Smoke Test

Open an **x64 Native Tools Command Prompt for VS** (matching the MSVC toolset you are targeting) and run from the repository root:

```bat
cargo build --release --manifest-path bytematch/Cargo.toml
python example/run_example.py
python -m unittest discover -s tools -p "test_*.py"
```

Expected smoke-test output:
```text
bytematch  greeting.cpp          match
bytematch  greeting_changed.cpp  no match
recheck    greeting.cpp          match
recheck    greeting_changed.cpp  no match
```

### Point Tools at Your Local Build 552 Binaries

Place copies of your legally obtained Build 552 `client.dll`, `server.dll`, and `host.dll` in a local directory outside the repository, then export `BYTEMATCH_REFERENCE_DIR` (or pass `--reference-dir` on every command):

```powershell
$env:BYTEMATCH_REFERENCE_DIR = "C:\path\to\build552\dlls"
```

If you maintain local symbol or label maps for `--strict-refs` and annotated disassembly (format documented in `docs/usage.md`), place them in `data/symbols/<module>.json` and `data/labels/<module>.json` (or set `BYTEMATCH_DATA_DIR` / pass `--symbols`). Never commit private symbol files that violate repository scope.

---

## 4. Canonical Compiler Profiles & Area Recipes

Every matched function must compile under the **one canonical recipe for its binary area**. Do not hunt for ad-hoc per-function toolsets or undocumented compiler switches.

### Base Compiler Profiles

| Profile | Base `cl.exe` Flags |
|---|---|
| `valve` | `/c /nologo /Gy /Gd /MT /Zc:wchar_t /Zc:forScope /O2 /DNDEBUG /GS- /EHs-c- /GR` |
| `protobuf` | `/c /nologo /Gy /Gd /MT /Zc:wchar_t /Zc:forScope /O2 /GS /EHsc /DNDEBUG` |

### Canonical Area Recipes

| Area | Toolset | Profile | Area Flags | Optional Link / Omit Flags | Address Link Domains |
|---|---|---|---|---|---|
| `game` | `14.29.30148` | `valve` | `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-` | Link: `/GL` · Optional omit: `/d2OptimizeMagicStatics-`, `/fp:fast`, `/volatileMetadata-` | `server.dll < 0xb0fe80`, `client.dll < 0xa44650`, `host.dll 0x1b0000..0x2b0000` |
| `engine` | `14.29.30148` | `valve` | `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-` | Link: `/GL` · Optional omit: `/d2OptimizeMagicStatics-`, `/fp:fast`, `/volatileMetadata-` | Same link domains as `game` |
| `tier1` | `14.29.30148` | `valve` | `/Ob3 /fp:fast` | Link: `/GL` · Optional omit: `/fp:fast` | Static library domains (header templates inherit instantiation domain) |
| `panorama` | `14.29.30148` | `valve` | `/Ob3 /fp:fast` | Link: `/GL` · Optional omit: `/fp:fast` | `client.dll 0xaf5860..0xc00000` |
| `mathlib` | `14.29.30148` | `valve` | `/fp:fast` | Link: `/GL` | Mathlib static library |
| `gcsdk` | `14.29.30148` | `valve` | *(none)* | Link: `/GL` | GCSDK templates & shared objects |
| `protobuf_gen` | `14.29.30037` | `valve` | `/Ob3` | Link: `/GL` | Generated `.pb.cc` network messages |
| `libprotobuf` | `14.0` | `protobuf` | *(none)* | *(none — never `/GL`)* | Prebuilt VS 2015 `libprotobuf.lib` |
| `etc2comp` | `14.0` | `protobuf` | *(none)* | *(none)* | `0xa70840..0xa82000` |
| `pcre` | `14.29.30148` | `valve` | *(none)* | Link: `/GL` | PCRE 8.12 |
| `snappy` | `14.29.30148` | `valve` | `/Ob3` | Link: `/GL` | Snappy 1.1.7 |
| `tinyexr` | `14.29.30148` | `valve` | *(none)* | Link: `/GL` | TinyEXR |
| `crt_ucrt` | `14.29.30037` | `valve` | *(none)* | *(none)* | Static `/MT` CRT/UCRT |

### Flag Policy
- **Allowed include flags:** Repo-relative `/Iwork/include`, `/Iwork/include/source2`, `/Iwork/protos/gen`, `/Iwork/src/<module>/include`, and (when needed) `/Iwork/vendor/protobuf-3.5.1/src`. Never use absolute paths or out-of-repo `/I` / `/FI` paths.
- **Banned flags:**
  - All per-function `/d2*` flags (including `/d2inlS*` inline-budget overrides). The only allowed `/d2` switch is `/d2OptimizeMagicStatics-`, strictly inside the `game` and `engine` link domains above.
  - Compiler response files (`@...`).
- **MSVC `/GL` (LTCG) rule:** Use `/GL` + PE linking **only** when a plain non-`/GL` COFF compile genuinely fails because of whole-program optimization in the shipped binary (such as interprocedural dead-argument elimination, IPRA volatile-register preservation across a callee, single-caller global/constant specialization, or cross-TU global-load hoisting). Always test a plain non-`/GL` control build and note the exact mismatch in your PR description.

---

## 5. Code Quality, Authenticity, and Header Rules

Every contribution must be **authentic, maintainable C++** that faithfully represents the shipped binary.

### Strictly Forbidden
- Inline assembly, `__declspec(naked)`, raw byte emission, or hard-coded absolute addresses.
- Codegen-steering hacks: `#pragma optimize`, unannotated `volatile` locals, invented `__declspec(noinline)` / `__forceinline`, or barrier intrinsics.
- `HINT(...)` or `__assume(...)` additions (specifically forbidden in `CUtlVector::GrowVector` and container helpers).
- New `extern template` declarations, declaration-only explicit specializations, or body-less helper declarations added to block inlining, unless backed by explicit public SDK or library source evidence named in a comment.
- Fake/dummy stand-in classes (`CFake*`, `CStub*`, `CDummy*`), pasted inline class definitions inside `.cpp` files that duplicate shared headers, or fixed-offset `(char*)this + 0x...` casts where real typed struct members belong.
- Opaque filler byte arrays (`uint8_t m_Unknown[0x...]`) when the real fields can be observed from constructors, destructors, RTTI, schemas, or neighboring functions.
- Raw decompiler identifiers (`param_1`, `uVar3`, `local_18`, `undefined4`, `DAT_`, `LAB_`).
- Anonymous namespaces (`namespace { ... }`) for any recorded symbol: MSVC mangles a source-path hash (`?A0x...`) into anonymous-namespace symbols, breaking verification in other checkouts. Use `static` instead.
- Unmodified `protoc` files must never be patched or `#include`d directly inside a `.cpp` file; link generated `.pb.cc` files as separate objects when needed.

### Narrow Approved Exceptions (Complete List — Do Not Expand Without Review)
- `_ReadWriteBarrier()` only at sites present in the public Source SDK, annotated with `// src:` and `// RULE-EXCEPTION: pragma-steering, <SDK file and function>`.
- `#pragma float_control(precise, on, push)` / `pop` only on comparison operators (`==` / `!=`) of small float vectors.
- Existing narrow `__forceinline` sites (`GetViewEffects`, `WorldToBoardCell`, `CurTime`, `ReadClientCurTime`, `PlayEditSound`, scene object transform setter, mesh bounds / `GetMeshGroupMask`, interpolation history `Purge`), `RemoveBoneFlags(volatile uint32_t&, uint32_t)`, and `size_t nBytes = sizeof(T)` in `CUtlVector::FastRemove`.

### RTTI, Vtable, Naming, and Layout Discipline
- **Verify the real owning class.** Inspect every vtable in the reference DLL that contains the target RVA. Do not attribute an inherited base-class method (such as `C_BaseModelEntity::UpdateOnRemove`) to a leaf subclass just because that subclass's vtable also points to it.
- **Verify virtuality and vtable slot.** Check whether the target is referenced from a vtable slot and match `virtual` / `override` (`UEAA...`) vs non-virtual (`QEAA...`) exactly. Name the slot in the base class rather than adding a mismatched non-virtual member under a guessed name.
- **Provenance comments.** Use real binary names whenever available and tag provenance concisely (`// src: RTTI`, `// src: str`, `// src: schema`, `// src: VScript`, `// src: datamap`, `// src: export`). Check VScript registration builders, datamap tables, and string literals before inventing names. When a symbol is genuinely unnamed in the binary, choose a clear descriptive name tagged with `// src: guess - <concise behavior>`.
- **Verify struct layouts with `static_assert`.** Add `static_assert(offsetof(Class, m_Field) == 0x..., "...")` and (when complete) `static_assert(sizeof(Class) == 0x..., "...")`.

### Shared Header & ODR Safety
- **One canonical definition per type.** Never define the same class, struct, enum, or global incompatibly in two headers under `work/include/`. Search `work/include/` before declaring any type.
- **Zero duplicate declarations inside a header.** After rebasing or merging changes under `work/include/`, ensure no class, member, or function is declared twice.
- **Test multi-header inclusion in both orders.** Whenever adding or editing a header under `work/include/source2/`, compile a small check translation unit with MSVC `14.29.30148` that `#include`s your header together with related headers in **both orders** (`A` then `B`, and `B` then `A`) to catch hidden ODR or template-specialization collisions.
- **Regression-test existing consumers.** Find all existing `.cpp` files under `work/src/` that transitively include any header you modified (search `data/matches/closures.json`) and re-verify them with both comparators before opening a PR.

---

## 6. End-to-End Matching Workflow

### Step 1: Pick an Unmatched Target
1. Check `data/matches/<module>.jsonl` (matching on decimal `rva`) to confirm the target RVA is not already matched (or is an `unbound` record needing a clean recipe).
2. Check open GitHub PRs (`gh pr list --state open`) to avoid duplicating active work.
3. High-leverage priorities:
   - Whole functions (including all contiguous `UNW_FLAG_CHAININFO` `.pdata` chunks).
   - Twin families shared across `client.dll`, `server.dll`, and `host.dll` (verify semantics and references on each copy independently).
   - Classes whose shared headers already exist under `work/include/source2/`.

### Step 2: Inspect the Binary Function
Use `bytematch` to read disassembly, unwind chunks, callees, data references, and callers:

```powershell
$BM = ".\bytematch\target\release\bytematch.exe"
& $BM disasm --module server.dll --rva 0x32e460
& $BM packet --module server.dll --rva 0x32e460 --callers
& $BM xrefs --module server.dll --target-rva 0x32e460
```

Verify:
- Whether the function spans multiple chained `.pdata` chunks (all chunks must be matched together as one whole function).
- Calling convention, owning class, virtuality/vtable slot, field offsets, string constants, and callees.

### Step 3: Write the C++ Source
- Place standalone translation units under `work/src/<module>/0x<rva>_<Class>_<Method>.cpp` (lowercase hex RVA, e.g. `work/src/host.dll/0x1e6080_CGameSystem2HostHook.cpp`).
- Place multi-function / LTCG unity groups under `work/src/tus/<descriptive_name>.cpp` alongside a `<descriptive_name>.group.json` manifest documenting `src`, `toolset`, `profile`, `flags`, `note`, and `members` (follow existing `work/src/tus/*.group.json` files).
- Save all `.h` and `.cpp` files with **UTF-8 (no BOM) and LF line endings**.

### Step 4: Compile (COFF Object or `/GL` Linked PE)

**Standard COFF object (`game` / `engine` canonical example on MSVC `14.29.30148`):**
```bat
cl /c /nologo /Gy /Gd /MT /Zc:wchar_t /Zc:forScope /O2 /DNDEBUG /GS- /EHs-c- /GR ^
   /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- ^
   /Iwork/include /Foout.obj work\src\server.dll\0x32e460_Example.cpp
```

**LTCG (`/GL`) linked PE (only when a plain non-`/GL` object fails):**
```bat
cl /c /nologo /Gy /Gd /MT /Zc:wchar_t /Zc:forScope /O2 /DNDEBUG /GS- /EHs-c- /GR ^
   /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- ^
   /Iwork/include /Foout.obj work\src\tus\example_ltcg.cpp

link /nologo /DLL /NOENTRY /LTCG /OPT:REF /OPT:ICF ^
     /EXPORT:?MyFunc@@YAXXZ /MAP:out.map /OUT:out.dll out.obj
```
(Keep build outputs like `out.obj`, `out.dll`, and `out.map` out of Git; `.gitignore` ignores `*.obj`, `*.dll`, `*.exe`, `*.pdb`, `*.map`.)

### Step 5: Dual-Verify with Both Independent Comparators (`--strict-refs`)

A match is valid **only when BOTH `bytematch` (Rust) and `tools/recheck.py` (Python) agree** with exit code `0`, `"match": true`, and `"refs_mismatched": 0`:

**For a COFF `.obj`:**
```powershell
.\bytematch\target\release\bytematch.exe verify --module server.dll --rva 0x32e460 --obj out.obj --sym "?FullMangledName@@..." --strict-refs --json
python tools\recheck.py --module server.dll --rva 0x32e460 --obj out.obj --sym "?FullMangledName@@..." --strict-refs --json
```

**For a `/GL` linked PE:**
```powershell
.\bytematch\target\release\bytematch.exe verify --module server.dll --rva 0x32e460 --pe out.dll --map out.map --sym "?FullMangledName@@..." --strict-refs --json
python tools\recheck.py --module server.dll --rva 0x32e460 --pe out.dll --map out.map --sym "?FullMangledName@@..." --strict-refs --json
```

Confirm from both JSON outputs:
- `"match": true` and identical `size` / `obj_size` / `obj_code_sha256` (and `pe_rva` for linked builds).
- `"refs_mismatched": 0` (check `refs_resolved`, `refs_total`, `refs_unresolved`, and `ref_tier`: `exact-refs` when all references resolve and match, `masked` when some references are unresolved).
- For chained functions, all `chain_chunks` match as one contiguous function.
- Optional twin scan: run `bytematch scan-obj --module <other.dll> --obj out.obj` (or `scan-pe`), then independently verify semantics and `--strict-refs` on any candidate twin before recording it.

### Step 6: Record Matches in `data/matches/`

Each matched `.pdata` entry (including every chunk of a chained function) gets one compact single-line JSON record in `data/matches/{client,server,host}.jsonl`, **kept strictly sorted by ascending decimal `rva`** (no duplicate RVAs):

```json
{
  "area": "game",
  "band": "129-256",
  "build_scope": "tu",
  "cat": "game",
  "closure_id": "8e725399542a4895",
  "comparator": "bytematch+recheck",
  "compiler_sha256": "114e0dfb41ebafe4686b7607cd621a8f349c1fb26df9439b03a2beb0ccc9f40e",
  "date": "2026-12-28",
  "flags": ["/Ob3", "/d2OptimizeMagicStatics-", "/fp:fast", "/volatileMetadata-", "/Iwork/include"],
  "model": "<your-model-or-human>",
  "module": "host.dll",
  "obj_code_sha256": "<from bytematch/recheck --json>",
  "profile": "valve",
  "recipe_status": "on-recipe",
  "ref_tier": "exact-refs",
  "refs_resolved": 4,
  "refs_total": 4,
  "refs_unresolved": 0,
  "rva": 1990784,
  "size": 110,
  "src": "work/src/host.dll/0x1e6080_CGameSystem2HostHook.cpp",
  "src_sha256": "<closure sha256>",
  "src_sha256_kind": "closure",
  "sym": "?Init@CGameSystem2HostHook@@UEAA_NXZ",
  "toolset": "14.29.30148",
  "verified_at": "2026-12-28T00:00:00+00:00"
}
```

Key metadata rules:
- **Linked (`/GL`) rows** also include `"build_scope": "linked"`, `"ltcg": true`, `"link_mode": "pe"`, and `"pe_rva": "0x..."`.
- **Chained function rows** include `"chain_root": <decimal root rva>` and `"chain_size": <total bytes across all chunks>` (all chunks share the function's `sym`, `src`, `obj_code_sha256`, and `closure_id`).
- **Size `band` buckets:** `1-16`, `17-32`, `33-64`, `65-128`, `129-256`, `257-512`, `513-1024`, `1025-2048`, `2049+`.
- **Canonical `data/matches/closures.json` & `src_sha256` formula:**
  1. Collect `closure`: the sorted list of repo-relative forward-slash paths (`work/...`) containing the source file itself plus every recursively `#include "..."`d in-repo header (and any tracked `/FI` file).
  2. Compute `closure_id`:
     ```python
     payload = json.dumps(closure, separators=(",", ":"), ensure_ascii=False).encode("utf-8")
     closure_id = hashlib.sha256(payload).hexdigest()[:16]
     ```
  3. Compute `src_sha256` (with LF bytes for every file in `closure`):
     - If `len(closure) == 1`: raw SHA-256 hex digest of that single file.
     - Otherwise:
       ```python
       h = hashlib.sha256()
       h.update(b"closure:v1\n")
       for rel_path in closure:
           h.update(f"{rel_path}:{sha256_file(rel_path)}\n".encode("utf-8"))
       src_sha256 = h.hexdigest()
       ```
  4. Insert `closure_id: closure` into `data/matches/closures.json` (sorted keys, 2-space indent, LF endings). Every `closure_id` referenced in `data/matches/*.jsonl` must exist in `closures.json`, with no unreferenced orphan entries added.
- **Zero bleed & preserve credit:**
  - Never modify unrelated rows in `data/matches/*.jsonl` or unrelated entries in `closures.json`.
  - If a header edit requires re-verifying/rebinding an existing row authored by someone else, **preserve its original `model`, `date`, and `obj_code_sha256`** (update only `src_sha256` / `closure_id` / `verified_at` and set `"binding_source": "rebind"`).
- **Proof class check:** Confirm your new rows classify as `confirmed` under `tools/proof_class.py` (`is_bound(row)` is true and no extra helper file is needed).

---

## 7. Debugging Stubborn Codegen Diffs (Optional)

When a near-miss function has the right logic and struct layout but differs in register choice, instruction scheduling, loop rotation, stack slots, or tail-call selection:

- **Open Decompilation Library (ODL):** Query MSVC x64 codegen rules at `https://odl.hashemlabs.com/` (sections `x64/msvc-19.29`, `x64/msvc-19.16`, `x64/msvc-19.38`, `x64/msvc-19.00`, `x64/msvc-17.00`, `mw/source2`, `mw/protobuf-3.5`).
- **Strict privacy boundary:** Never send game bytes, disassembly, RVAs, DLL names, or proprietary class/function identifiers to any external library or web service. Send only generic compiler symptom keywords (e.g., `register-swap`, `frame-size`, `load-order`, `tail-call`) or minimal clean-room synthetic C++ snippets.
- **Avoid sunk-cost loops:** If a function remains blocked after ~5 honest structural tries, check whether a missing `/GL` callee, wrong virtuality/class layout, or unmodeled inline helper is the true cause rather than adding hacks.

---

## 8. Git & Pull Request Workflow

### 1. Branch Cleanly from Latest `main`

```powershell
# Fork the repo on GitHub if you do not have direct push access, then:
git fetch origin main
git checkout -b <area>/<short-topic> origin/main
```

Use concise, descriptive branch names such as `client/heropedia-sort`, `server/scene-event-check`, or `host/gamemanager-cleanup`.

### 2. Keep Commits Clean and Scoped
- Separate shared header changes from new match implementations and match-record updates when practical (e.g., `headers: ...`, `match: ...`, `matches: ...`).
- **Do not edit `README.md` or `docs/progress.svg` in normal feature PRs.** Concurrent PRs merge frequently, so editing dashboard totals on a feature branch causes merge conflicts or silently overwrites newer counts. (Coverage graphics are refreshed directly against latest `main` via `python tools/progress.py <path-to-inventory>`.)
- Check `git diff --stat origin/main...HEAD` before pushing: verify zero unintended file changes, zero build artifacts, zero merge conflict markers (`<<<<<<<`, `=======`, `>>>>>>>`), and LF line endings.

### 3. Pre-PR Verification Checklist

Before marking a PR Ready for review, verify every item:

- [ ] Every new and rebound row passes **both** `bytematch verify --strict-refs` and `tools/recheck.py --strict-refs` with `refs_mismatched == 0` and exact `obj_code_sha256`.
- [ ] Every row uses the canonical toolset, profile, and flags for its area (`recipe_status: "on-recipe"`), with no banned `/d2*` flags, no `__assume`/`HINT`, no `#pragma optimize`, and no anonymous-namespace recorded symbols.
- [ ] Every `/GL` LTCG match has a confirmed non-`/GL` failure demonstrating why LTCG is required.
- [ ] Owning classes, virtuality (`override` vs non-virtual), vtable slots, and struct field layouts (`static_assert`s) are verified against the reference DLL's disassembly and RTTI — no unjustified opaque filler arrays.
- [ ] Any new or modified header under `work/include/` compiles cleanly alongside related headers in **both include orders** with zero ODR collisions, and existing consumers pass `--strict-refs` regression checks without losing original `model`/`date` attribution.
- [ ] `data/matches/{client,server,host}.jsonl` remain RVA-sorted with zero duplicate RVAs and zero unrelated edits; `data/matches/closures.json` has zero bleed, zero missing `closure_id`s, and zero unreferenced orphan closures.
- [ ] Branch merges cleanly onto current `origin/main` (`git merge-tree --write-tree origin/main HEAD` exits 0).

### 4. Open the Pull Request

Push your branch and open a PR against `main`:

```powershell
git push -u origin <area>/<short-topic>

gh pr create --base main ^
  --title "<module>: match <concise summary>" ^
  --body-file pr_body.md
```

Use `--draft` while full verification or rebasing is still in progress, and mark Ready for review (`gh pr ready <num>`) once the checklist above is complete.

Include the following in your PR description:
1. **Summary table:** Module, RVA, function name, byte size, row count, and reference tier (`exact-refs` vs `masked`) for every matched function.
2. **Build & verification proof:** Compiler toolset (`14.29.30148`, etc.), flags, confirmation that both `bytematch --strict-refs` and `tools/recheck.py --strict-refs` passed, and consumer regression counts for any modified shared headers.
3. **LTCG note (if `/GL` is used):** Exact size or first-diff failure of the plain non-`/GL` control build.
4. **Assumptions & attribution:** Any inferred names/layouts (`// src: guess`) and the model or human attribution (`model` field in JSONL).

### 5. What Reviewers Check Before Merging
Reviewers independently check out every PR branch and verify:
1. Disassembly, RTTI, vtable slot/virtuality, and real owning-class accuracy against Build 552 DLLs.
2. Dual-comparator (`bytematch` + `tools/recheck.py`) `--strict-refs` pass on all new, rebound, and header-affected rows, plus exact `obj_code_sha256` / `src_sha256` / `compiler_sha256` provenance.
3. Cross-header ODR safety (both include orders) and absence of unjustified filler arrays, placeholder hacks, or forbidden flags.
4. Canonical `closures.json`, preserved credit on rebound rows, zero bleed, and clean mergeability onto `main`.
