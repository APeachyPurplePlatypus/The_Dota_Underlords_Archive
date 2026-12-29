# The Dota Underlords Archive

[![ByteMatch Code](https://bytematch.dev/APeachyPurplePlatypus/The_Dota_Underlords_Archive.svg?label=Code&measure=matched_code_percent)](https://bytematch.dev/APeachyPurplePlatypus/The_Dota_Underlords_Archive)
[![ByteMatch Functions](https://bytematch.dev/APeachyPurplePlatypus/The_Dota_Underlords_Archive.svg?label=Functions&measure=matched_functions)](https://bytematch.dev/APeachyPurplePlatypus/The_Dota_Underlords_Archive)

**99,301 of 147,704 functions confirmed** across the Windows x64 client, server and host in build 552. They cover **55.29% of inventoried code bytes**.

Not counted in these figures: 6,730 records without a build recipe and 7,165 records of generated protobuf code that match only beside a helper file of the project. 34,508 functions have no record yet.

![Function coverage by address for the client, server and host](docs/progress.svg)

Each row runs from lower to higher addresses. Each of its 64 blocks represents roughly the same number of functions within that module. Brighter blocks have a higher share of confirmed functions.

## What the three DLLs do

A DLL is a library of code that Windows loads for a program. This archive tracks three libraries from Dota Underlords. The shop shows how the client and server divide the work.

- **`client.dll` handles what players see and interact with.** When the match moves to a new phase, the client [updates the round number and phase labels in the shop](work/src/client.dll/0x218790_CDAC_UI_Shop_OnMatchStateChanged.cpp).
- **`server.dll` runs the rules of the match.** It [collects the units on offer and their shop slots](work/src/server.dll/0x1aa4c0_CDACGameRules_GetAvailableShopUnits.cpp). It also [checks whether the match should end](work/src/server.dll/0x1ab520_CDACGameRules_DoesGameMeetEndCriteria.cpp).
- **`host.dll` connects game systems to the Source 2 engine.** It [registers settings at startup](work/src/host.dll/0x1e6080_CGameSystem2HostHook.cpp) and [disconnects game systems at shutdown](work/src/host.dll/0x1e6130_CGameSystem2HostHook_Shutdown.cpp).

## Matches by module

| Match records | Functions confirmed | Coverage | Code bytes confirmed | Byte coverage | No build recipe | Only with a helper file |
|---|---:|---:|---:|---:|---:|---:|
| [Client](data/matches/client.jsonl) | 45,114 / 68,732 | 65.64% | 6,437,947 / 12,511,522 | 51.46% | 3,029 | 2,556 |
| [Server](data/matches/server.jsonl) | 40,299 / 61,900 | 65.10% | 6,683,774 / 12,283,439 | 54.41% | 2,953 | 2,665 |
| [Host](data/matches/host.jsonl) | 13,888 / 17,072 | 81.35% | 2,117,633 / 2,768,883 | 76.48% | 748 | 1,944 |
| **Total** | **99,301 / 147,704** | **67.23%** | **15,239,354 / 27,563,844** | **55.29%** | **6,730** | **7,165** |

The dashboard counts each inventoried function once per module and relative virtual address. Byte coverage weights larger functions more heavily. These figures measure matching progress and do not indicate how much of the game is playable.

## How to read a match

The confirmed records are 28,497 matches with fully resolved references and 70,804 with masked references. [`tools/proof_class.py`](tools/proof_class.py) decides which records count, and [this list](data/own-helper-rows.tsv) names those that need a helper file. A listed record counts again once it is bound to a recipe without extra sources. A single C++ function can span several inventory entries. Use the `chain_root` field to group them and `src` to find the source when available.

- Browse [reconstructed C++](work/src), [shared headers](work/include/source2) and [generated C++](work/protos/gen).
- Check [source dependencies](data/matches/closures.json) using the record’s `closure_id`.
- Read the [bytematch guide](docs/bytematch.md) to compare compiled code or run the standalone example.

The initial snapshot combined local revisions `f900adf8` and `31d13d1a`. Some records refer to external dependencies, local toolchains or generated groups. The archive excludes reference binaries, build outputs, private logs and vendored libraries.

To refresh the graphic after updating the match records, run `python tools/progress.py PATH_TO_LOCAL_INVENTORY` from the repository root.

## Shoutouts

- **[The Open Decompilation Library (ODL)](https://odl.hashemlabs.com)** — community-maintained, compiler-verified codegen knowledge base and A/B probe library for matching decompilation. ODL's documented MSVC codegen rules and cross-project findings directly support matching functions in this archive.
- **[ByteMatch](https://bytematch.dev)** ([project dashboard](https://bytematch.dev/APeachyPurplePlatypus/The_Dota_Underlords_Archive)) — open-source (GPL-3.0) matching decompilation progress tracker, unit explorer, source viewer, and live badge service powered by `objdiff` reports.
