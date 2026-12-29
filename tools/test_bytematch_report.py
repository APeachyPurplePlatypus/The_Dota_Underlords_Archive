"""Tests for tools/bytematch_report.py."""
import json
import tempfile
import unittest
from pathlib import Path

import bytematch_report


class ByteMatchReportTests(unittest.TestCase):
    def _write_synthetic_repo(self, root: Path) -> None:
        (root / "data" / "inventory").mkdir(parents=True)
        (root / "data" / "matches").mkdir(parents=True)
        (root / "work" / "src" / "client.dll").mkdir(parents=True)
        (root / "work" / "src" / "tus").mkdir(parents=True)
        (root / "work" / "src" / "server.dll").mkdir(parents=True)
        (root / "work" / "src" / "host.dll").mkdir(parents=True)

        (root / "work" / "src" / "client.dll" / "0x1000_Foo.cpp").write_text("void Foo() {}\n", encoding="utf8")
        (root / "work" / "src" / "tus" / "shared_bar.cpp").write_text("void Bar() {}\n", encoding="utf8")
        (root / "work" / "src" / "server.dll" / "0x2000_Baz.cpp").write_text("void Baz() {}\n", encoding="utf8")
        (root / "work" / "src" / "host.dll" / "0x3000_Qux.cpp").write_text("void Qux() {}\n", encoding="utf8")

        (root / "data" / "own-helper-rows.tsv").write_text(
            "module\trva\nclient.dll\t0x1300\n",
            encoding="utf8",
            newline="\n",
        )

        (root / "data" / "inventory" / "client.tsv").write_text(
            "rva\tsize\tcat\n"
            "0x1000\t100\tgame\n"
            "0x1064\t40\tgame\n"
            "0x1200\t60\tgame\n"
            "0x1300\t80\tprotobuf\n"
            "0x1400\t120\tengine\n",
            encoding="utf8",
            newline="\n",
        )
        (root / "data" / "inventory" / "server.tsv").write_text(
            "rva\tsize\tcat\n"
            "0x2000\t200\tgame\n"
            "0x2100\t50\tgame\n",
            encoding="utf8",
            newline="\n",
        )
        (root / "data" / "inventory" / "host.tsv").write_text(
            "rva\tsize\tcat\n"
            "0x3000\t150\tengine\n",
            encoding="utf8",
            newline="\n",
        )

        # client: 0x1000 + 0x1064 are multi-chunk confirmed sharing same sym;
        #         0x1200 is unbound (must NOT count);
        #         0x1300 is own-helper with extra_srcs (must NOT count);
        #         0x1400 is unmatched.
        client_rows = [
            {
                "module": "client.dll",
                "rva": 0x1000,
                "src": "work/src/client.dll/0x1000_Foo.cpp",
                "sym": "?Foo@@YAXXZ",
                "toolset": "14.29.30148",
                "ref_tier": "exact-refs",
            },
            {
                "module": "client.dll",
                "rva": 0x1064,
                "src": "work/src/client.dll/0x1000_Foo.cpp",
                "sym": "?Foo@@YAXXZ",
                "toolset": "14.29.30148",
                "ref_tier": "exact-refs",
            },
            {
                "module": "client.dll",
                "rva": 0x1200,
                "ref_tier": "unbound",
            },
            {
                "module": "client.dll",
                "rva": 0x1300,
                "src": "work/src/tus/shared_bar.cpp",
                "sym": "?Bar@@YAXXZ",
                "toolset": "14.29.30148",
                "extra_srcs": ["helper.cpp"],
                "ref_tier": "masked",
            },
        ]
        (root / "data" / "matches" / "client.jsonl").write_text(
            "\n".join(json.dumps(r) for r in client_rows) + "\n",
            encoding="utf8",
            newline="\n",
        )
        (root / "data" / "matches" / "server.jsonl").write_text(
            json.dumps(
                {
                    "module": "server.dll",
                    "rva": 0x2000,
                    "src": "work/src/server.dll/0x2000_Baz.cpp",
                    "sym": "?Baz@@YAXXZ",
                    "toolset": "14.29.30148",
                    "ref_tier": "masked",
                }
            )
            + "\n",
            encoding="utf8",
            newline="\n",
        )
        (root / "data" / "matches" / "host.jsonl").write_text(
            json.dumps(
                {
                    "module": "host.dll",
                    "rva": 0x3000,
                    "src": "work/src/host.dll/0x3000_Qux.cpp",
                    "sym": "?Qux@@YAXXZ",
                    "toolset": "14.29.30148",
                    "ref_tier": "exact-refs",
                }
            )
            + "\n",
            encoding="utf8",
            newline="\n",
        )

    def test_synthetic_report_invariants_and_proof_class_filtering(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self._write_synthetic_repo(root)

            report = bytematch_report.build_report(root)
            bytematch_report.validate_report(report, root=root)

            self.assertEqual(report["version"], 2)
            top = report["measures"]
            # Confirmed only: client(100+40=140, 2 fns) + server(200, 1 fn) + host(150, 1 fn)
            self.assertEqual(top["total_code"], 800)
            self.assertEqual(top["matched_code"], 490)
            self.assertEqual(top["total_functions"], 8)
            self.assertEqual(top["matched_functions"], 4)
            self.assertEqual(top["complete_code"], 0)
            self.assertEqual(top["complete_units"], 0)
            self.assertEqual(top["total_data"], 0)

            cats = {c["id"]: c["measures"] for c in report["categories"]}
            self.assertEqual(cats["client"]["matched_functions"], 2)
            self.assertEqual(cats["client"]["total_functions"], 5)
            self.assertEqual(cats["client"]["matched_code"], 140)
            self.assertEqual(cats["client"]["total_code"], 400)
            self.assertEqual(cats["server"]["matched_code"], 200)
            self.assertEqual(cats["host"]["matched_code"], 150)

            by_unit = {u["name"]: u for u in report["units"]}
            foo_unit = by_unit["client/0x1000_Foo"]
            self.assertEqual(foo_unit["metadata"]["source_path"], "work/src/client.dll/0x1000_Foo.cpp")
            self.assertFalse(foo_unit["metadata"]["complete"])
            self.assertEqual([fn["name"] for fn in foo_unit["functions"]], ["?Foo@@YAXXZ", "?Foo@@YAXXZ@0x1064"])

    def test_unit_name_normalization(self) -> None:
        self.assertEqual(
            bytematch_report.unit_name_for_src("client", "work/src/client.dll/0x1000_Foo.cpp"),
            "client/0x1000_Foo",
        )
        self.assertEqual(
            bytematch_report.unit_name_for_src("server", "work/src/tus/entity_reg.cpp"),
            "server/tus/entity_reg",
        )
        self.assertEqual(
            bytematch_report.unit_name_for_src("host", "work/protos/gen/netmessages.pb.cc"),
            "host/protos/netmessages.pb",
        )
        self.assertEqual(
            bytematch_report.unit_name_for_src("client", "work/src/server.dll/0x9bc320_Partner.cpp"),
            "client/shared/server.dll/0x9bc320_Partner",
        )
        self.assertEqual(
            bytematch_report.unit_name_for_src("client", "work/vendor/protobuf-3.5.1/src/google/protobuf/arena.cc"),
            "client/vendor/protobuf-3.5.1/src/google/protobuf/arena",
        )
        self.assertEqual(
            bytematch_report.unit_name_for_src(
                "client", "work/toolchain/msvc-14.29.30037/VC/Tools/MSVC/14.29.30037/lib/x64/libcmt.lib"
            ),
            "client/crt/libcmt",
        )


if __name__ == "__main__":
    unittest.main()
