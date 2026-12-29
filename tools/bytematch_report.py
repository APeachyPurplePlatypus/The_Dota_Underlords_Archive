"""Generate an objdiff v2 progress report (report.json) for ByteMatch and objdiff tooling."""
from __future__ import annotations

import argparse
import csv
import json
import struct
from collections import defaultdict
from pathlib import Path
from typing import Any

from proof_class import CONFIRMED, own_helper_functions, proof_class

MODULES: tuple[tuple[str, int], ...] = (
    ("client", 0),
    ("server", 1),
    ("host", 2),
)
REPORT_VERSION = 2
UNMATCHED_BUCKET_BYTES = 0x100000  # 1 MiB address buckets for unmatched/unconfirmed code


def f32(value: float) -> float:
    """Round a float to IEEE-754 single precision, matching objdiff/ByteMatch."""
    single = struct.unpack("<f", struct.pack("<f", float(value)))[0]
    return float(f"{single:.7g}")


def make_measures(
    *,
    total_code: int,
    matched_code: int,
    total_functions: int,
    matched_functions: int,
    total_units: int,
    complete_units: int = 0,
    complete_code: int = 0,
) -> dict[str, Any]:
    matched_code_pct = f32((matched_code / total_code) * 100.0) if total_code else 0.0
    matched_fn_pct = f32((matched_functions / total_functions) * 100.0) if total_functions else 0.0
    complete_code_pct = f32((complete_code / total_code) * 100.0) if total_code else 0.0
    return {
        "fuzzy_match_percent": matched_code_pct,
        "total_code": total_code,
        "matched_code": matched_code,
        "matched_code_percent": matched_code_pct,
        "total_data": 0,
        "matched_data": 0,
        "matched_data_percent": 0.0,
        "total_functions": total_functions,
        "matched_functions": matched_functions,
        "matched_functions_percent": matched_fn_pct,
        "complete_code": complete_code,
        "complete_code_percent": complete_code_pct,
        "complete_data": 0,
        "complete_data_percent": 0.0,
        "total_units": total_units,
        "complete_units": complete_units,
    }


def load_module_inventory(inventory_dir: Path, mod: str) -> list[tuple[int, int, str]]:
    """Load sorted (rva, size, cat) triples from TSV (data/inventory/{mod}.tsv) or JSON."""
    tsv_path = inventory_dir / f"{mod}.tsv"
    if tsv_path.is_file():
        funcs: list[tuple[int, int, str]] = []
        with tsv_path.open(encoding="utf8", newline="") as fh:
            for row in csv.DictReader(fh, delimiter="\t"):
                funcs.append((int(row["rva"], 0), int(row["size"]), row["cat"]))
        funcs.sort(key=lambda item: item[0])
        return funcs

    json_path = inventory_dir / f"functions-{mod}.dll.json"
    if json_path.is_file():
        raw = json.loads(json_path.read_bytes())["functions"]
        funcs = [(int(entry[0]), int(entry[1]), str(entry[2])) for entry in raw]
        funcs.sort(key=lambda item: item[0])
        return funcs

    raise FileNotFoundError(
        f"Missing inventory for {mod}.dll: expected {tsv_path} or {json_path}"
    )


def load_module_matches(root: Path, mod: str) -> dict[int, dict[str, Any]]:
    rows: dict[int, dict[str, Any]] = {}
    jsonl_path = root / "data" / "matches" / f"{mod}.jsonl"
    with jsonl_path.open(encoding="utf8") as fh:
        for line in fh:
            if not line.strip():
                continue
            row = json.loads(line)
            if row["module"] != f"{mod}.dll":
                raise ValueError(f"{jsonl_path}: unexpected module {row['module']!r}")
            rva = int(row["rva"])
            if rva in rows:
                raise ValueError(f"{jsonl_path}: duplicate RVA 0x{rva:x}")
            rows[rva] = row
    return rows


def unit_name_for_src(mod: str, src: str) -> str:
    """Map a repo-relative source path to a clean hierarchical ByteMatch unit name."""
    norm = src.replace("\\", "/").lstrip("./")
    own_prefix = f"work/src/{mod}.dll/"
    if norm.startswith(own_prefix):
        rel = norm[len(own_prefix) :]
        stem = rel.rsplit(".", 1)[0] if "." in rel.rsplit("/", 1)[-1] else rel
        return f"{mod}/{stem}"
    if norm.startswith("work/src/tus/"):
        rel = norm[len("work/src/tus/") :]
        stem = rel.rsplit(".", 1)[0] if "." in rel.rsplit("/", 1)[-1] else rel
        return f"{mod}/tus/{stem}"
    if norm.startswith("work/protos/gen/"):
        rel = norm[len("work/protos/gen/") :]
        stem = rel.rsplit(".", 1)[0] if "." in rel.rsplit("/", 1)[-1] else rel
        return f"{mod}/protos/{stem}"
    if norm.startswith("work/protos/"):
        rel = norm[len("work/protos/") :]
        stem = rel.rsplit(".", 1)[0] if "." in rel.rsplit("/", 1)[-1] else rel
        return f"{mod}/protos/{stem}"
    if norm.startswith("work/vendor/"):
        rel = norm[len("work/vendor/") :]
        stem = rel.rsplit(".", 1)[0] if "." in rel.rsplit("/", 1)[-1] else rel
        return f"{mod}/vendor/{stem}"
    if norm.startswith("work/toolchain/"):
        base = norm.rsplit("/", 1)[-1]
        stem = base.rsplit(".", 1)[0] if "." in base else base
        return f"{mod}/crt/{stem}"
    if norm.startswith("work/src/"):
        # Cross-DLL twin implemented in another module's directory (e.g., server.dll source matching client.dll)
        rel = norm[len("work/src/") :]
        stem = rel.rsplit(".", 1)[0] if "." in rel.rsplit("/", 1)[-1] else rel
        return f"{mod}/shared/{stem}"
    stem = norm.rsplit(".", 1)[0] if "." in norm.rsplit("/", 1)[-1] else norm
    return f"{mod}/{stem}"


def unique_function_name(base_name: str, rva: int, used: set[str]) -> str:
    if base_name not in used:
        used.add(base_name)
        return base_name
    candidate = f"{base_name}@0x{rva:x}"
    if candidate not in used:
        used.add(candidate)
        return candidate
    suffix = 2
    while f"{candidate}_{suffix}" in used:
        suffix += 1
    final = f"{candidate}_{suffix}"
    used.add(final)
    return final


def build_report(root: Path, inventory_dir: Path | None = None) -> dict[str, Any]:
    inv_dir = inventory_dir if inventory_dir is not None else (root / "data" / "inventory")
    own_helper = own_helper_functions(root)

    units: list[dict[str, Any]] = []
    categories: list[dict[str, Any]] = []

    grand_total_code = 0
    grand_matched_code = 0
    grand_total_funcs = 0
    grand_matched_funcs = 0
    grand_total_units = 0

    for mod, mod_id in MODULES:
        module_dll = f"{mod}.dll"
        inventory = load_module_inventory(inv_dir, mod)
        rows = load_module_matches(root, mod)

        inv_rvas = {rva for rva, _, _ in inventory}
        missing = [rva for rva in rows if rva not in inv_rvas]
        if missing:
            raise ValueError(f"{module_dll}: {len(missing)} matched RVAs absent from inventory")

        matched_by_src: dict[str, list[tuple[int, int, dict[str, Any]]]] = defaultdict(list)
        unconfirmed_by_bucket: dict[tuple[str, int], list[tuple[int, int]]] = defaultdict(list)

        mod_total_code = 0
        mod_matched_code = 0
        mod_total_funcs = len(inventory)
        mod_matched_funcs = 0

        for rva, size, cat in inventory:
            mod_total_code += size
            row = rows.get(rva)
            if row is not None and proof_class(row, own_helper) == CONFIRMED:
                mod_matched_code += size
                mod_matched_funcs += 1
                src = str(row["src"]).replace("\\", "/")
                matched_by_src[src].append((rva, size, row))
            else:
                bucket = rva // UNMATCHED_BUCKET_BYTES
                unconfirmed_by_bucket[(cat or "unattributed", bucket)].append((rva, size))

        mod_units_count = 0
        used_unit_names: set[str] = set()

        for src in sorted(matched_by_src):
            entries = sorted(matched_by_src[src], key=lambda item: item[0])
            base_unit = unit_name_for_src(mod, src)
            u_name = base_unit
            idx = 2
            while u_name in used_unit_names:
                u_name = f"{base_unit}_{idx}"
                idx += 1
            used_unit_names.add(u_name)

            u_code = sum(sz for _, sz, _ in entries)
            u_funcs = len(entries)
            used_fn_names: set[str] = set()
            fn_items: list[dict[str, Any]] = []
            for rva, size, row in entries:
                sym = str(row.get("sym") or "").strip() or f"sub_{rva:08x}"
                item_name = unique_function_name(sym, rva, used_fn_names)
                fn_items.append(
                    {
                        "name": item_name,
                        "size": size,
                        "fuzzy_match_percent": 100.0,
                        "address": rva,
                        "metadata": {
                            "virtual_address": rva,
                        },
                    }
                )

            unit_meta: dict[str, Any] = {
                "complete": False,
                "module_name": module_dll,
                "module_id": mod_id,
                "progress_categories": [mod],
                "auto_generated": False,
            }
            if (root / src).is_file():
                unit_meta["source_path"] = src

            units.append(
                {
                    "name": u_name,
                    "measures": make_measures(
                        total_code=u_code,
                        matched_code=u_code,
                        total_functions=u_funcs,
                        matched_functions=u_funcs,
                        total_units=1,
                    ),
                    "sections": [],
                    "functions": fn_items,
                    "metadata": unit_meta,
                }
            )
            mod_units_count += 1

        for (cat, bucket) in sorted(unconfirmed_by_bucket):
            entries = sorted(unconfirmed_by_bucket[(cat, bucket)], key=lambda item: item[0])
            lo = bucket * UNMATCHED_BUCKET_BYTES
            hi = lo + UNMATCHED_BUCKET_BYTES - 1
            u_name = f"{mod}/unmatched/{cat}/0x{lo:06x}-0x{hi:06x}"
            u_code = sum(sz for _, sz in entries)
            u_funcs = len(entries)
            fn_items = [
                {
                    "name": f"sub_{rva:08x}",
                    "size": size,
                    "fuzzy_match_percent": 0.0,
                    "address": rva,
                    "metadata": {
                        "virtual_address": rva,
                    },
                }
                for rva, size in entries
            ]
            units.append(
                {
                    "name": u_name,
                    "measures": make_measures(
                        total_code=u_code,
                        matched_code=0,
                        total_functions=u_funcs,
                        matched_functions=0,
                        total_units=1,
                    ),
                    "sections": [],
                    "functions": fn_items,
                    "metadata": {
                        "complete": False,
                        "module_name": module_dll,
                        "module_id": mod_id,
                        "progress_categories": [mod],
                        "auto_generated": True,
                    },
                }
            )
            mod_units_count += 1

        categories.append(
            {
                "id": mod,
                "name": module_dll,
                "measures": make_measures(
                    total_code=mod_total_code,
                    matched_code=mod_matched_code,
                    total_functions=mod_total_funcs,
                    matched_functions=mod_matched_funcs,
                    total_units=mod_units_count,
                ),
            }
        )

        grand_total_code += mod_total_code
        grand_matched_code += mod_matched_code
        grand_total_funcs += mod_total_funcs
        grand_matched_funcs += mod_matched_funcs
        grand_total_units += mod_units_count

    return {
        "version": REPORT_VERSION,
        "measures": make_measures(
            total_code=grand_total_code,
            matched_code=grand_matched_code,
            total_functions=grand_total_funcs,
            matched_functions=grand_matched_funcs,
            total_units=grand_total_units,
        ),
        "categories": categories,
        "units": units,
    }


def validate_report(report: dict[str, Any], root: Path | None = None) -> None:
    """Validate internal invariants expected by objdiff and ByteMatch."""
    if report.get("version") != REPORT_VERSION:
        raise AssertionError(f"Expected version {REPORT_VERSION}, got {report.get('version')!r}")

    seen_units: set[str] = set()
    cat_totals: dict[str, list[int]] = defaultdict(lambda: [0, 0, 0, 0, 0])

    for u in report["units"]:
        name = u["name"]
        if not name or name in seen_units:
            raise AssertionError(f"Invalid or duplicate unit name: {name!r}")
        seen_units.add(name)

        meta = u.get("metadata") or {}
        if root is not None and meta.get("source_path"):
            sp = root / meta["source_path"]
            if not sp.is_file():
                raise AssertionError(f"Unit {name!r} points to missing source_path {meta['source_path']!r}")

        m = u["measures"]
        fns = u["functions"]
        seen_fns: set[str] = set()
        fn_code = 0
        fn_matched_code = 0
        fn_matched_cnt = 0
        for fn in fns:
            fn_name = fn["name"]
            if not fn_name or fn_name in seen_fns:
                raise AssertionError(f"Duplicate/empty function name {fn_name!r} in unit {name!r}")
            seen_fns.add(fn_name)
            fn_code += fn["size"]
            if fn["fuzzy_match_percent"] >= 100.0:
                fn_matched_code += fn["size"]
                fn_matched_cnt += 1

        if (m["total_code"], m["matched_code"], m["total_functions"], m["matched_functions"]) != (
            fn_code,
            fn_matched_code,
            len(fns),
            fn_matched_cnt,
        ):
            raise AssertionError(f"Unit {name!r} measures disagree with its functions")

        for cid in meta.get("progress_categories") or []:
            bucket = cat_totals[cid]
            bucket[0] += m["total_code"]
            bucket[1] += m["matched_code"]
            bucket[2] += m["total_functions"]
            bucket[3] += m["matched_functions"]
            bucket[4] += m["total_units"]

    grand = [0, 0, 0, 0, 0]
    for cat in report["categories"]:
        cm = cat["measures"]
        expected = tuple(cat_totals[cat["id"]])
        actual = (
            cm["total_code"],
            cm["matched_code"],
            cm["total_functions"],
            cm["matched_functions"],
            cm["total_units"],
        )
        if actual != expected:
            raise AssertionError(f"Category {cat['id']!r} mismatch: {actual} != {expected}")
        for i in range(5):
            grand[i] += actual[i]

    tm = report["measures"]
    top_actual = (
        tm["total_code"],
        tm["matched_code"],
        tm["total_functions"],
        tm["matched_functions"],
        tm["total_units"],
    )
    if top_actual != tuple(grand):
        raise AssertionError(f"Top-level measures mismatch: {top_actual} != {tuple(grand)}")


def main() -> int:
    root = Path(__file__).resolve().parents[1]
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--inventory",
        type=Path,
        default=None,
        help="Inventory directory (defaults to data/inventory/ TSVs; also accepts functions-*.dll.json).",
    )
    parser.add_argument(
        "-o",
        "--out",
        type=Path,
        default=Path("build/report.json"),
        help="Output path for the objdiff v2 JSON progress report.",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="Run structural, rollup, and source_path checks before writing.",
    )
    args = parser.parse_args()

    report = build_report(root, args.inventory)
    if args.check:
        validate_report(report, root=root)

    out_path = args.out if args.out.is_absolute() else (root / args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(
        json.dumps(report, separators=(",", ":"), ensure_ascii=True) + "\n",
        encoding="utf8",
        newline="\n",
    )

    m = report["measures"]
    print(
        f"Wrote {out_path} ({out_path.stat().st_size:,} bytes): "
        f"{m['matched_functions']:,}/{m['total_functions']:,} functions ({m['matched_functions_percent']:.2f}%), "
        f"{m['matched_code']:,}/{m['total_code']:,} bytes ({m['matched_code_percent']:.2f}%), "
        f"{m['total_units']:,} units across {len(report['categories'])} categories"
    )
    for cat in report["categories"]:
        cm = cat["measures"]
        print(
            f"  {cat['name']:10s} {cm['matched_functions']:6,}/{cm['total_functions']:6,} "
            f"({cm['matched_functions_percent']:6.2f}%)  "
            f"{cm['matched_code']:10,}/{cm['total_code']:10,} B ({cm['matched_code_percent']:6.2f}%)"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
