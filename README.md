# The Dota Underlords Archive

**110,183 of 147,704 functions matched** across the Windows x64 client, server and host in build 552. The matches cover **62.27% of inventoried code bytes**. There are 37,521 functions left to match.

![Function coverage by address for the client, server and host](docs/progress.svg)

Each row runs from lower to higher addresses. Each of its 64 blocks represents roughly the same number of functions within that module. Brighter blocks have a higher share of matches.

## What the three DLLs do

A DLL is a library of code that Windows loads for a program. This archive tracks three libraries from Dota Underlords. The shop shows how the client and server divide the work.

- **`client.dll` handles what players see and interact with.** When the match moves to a new phase, the client [updates the round number and phase labels in the shop](work/src/client.dll/0x218790_CDAC_UI_Shop_OnMatchStateChanged.cpp).
- **`server.dll` runs the rules of the match.** It [collects the units on offer and their shop slots](work/src/server.dll/0x1aa4c0_CDACGameRules_GetAvailableShopUnits.cpp). It also [checks whether the match should end](work/src/server.dll/0x1ab520_CDACGameRules_DoesGameMeetEndCriteria.cpp).
- **`host.dll` connects game systems to the Source 2 engine.** It [registers settings at startup](work/src/host.dll/0x1e6080_CGameSystem2HostHook.cpp) and [disconnects game systems at shutdown](work/src/host.dll/0x1e6130_CGameSystem2HostHook_Shutdown.cpp).

## Matches by module

| Match records | Functions matched | Coverage | Code bytes matched | Byte coverage |
|---|---:|---:|---:|---:|
| [Client](data/matches/client.jsonl) | 49,211 / 68,732 | 71.60% | 7,155,732 / 12,511,522 | 57.19% |
| [Server](data/matches/server.jsonl) | 44,556 / 61,900 | 71.98% | 7,488,462 / 12,283,439 | 60.96% |
| [Host](data/matches/host.jsonl) | 16,416 / 17,072 | 96.16% | 2,518,495 / 2,768,883 | 90.96% |
| **Total** | **110,183 / 147,704** | **74.60%** | **17,162,689 / 27,563,844** | **62.27%** |

The dashboard counts each inventoried function once per module and relative virtual address. Byte coverage weights larger functions more heavily. These figures measure matching progress and do not indicate how much of the game is playable.

## How to read a match

The records distinguish **28,070** matches with fully resolved references, **75,383** with masked references and **6,730** unbound records. The totals include all three tiers. A single C++ function can span several inventory entries. Use the `chain_root` field to group them and `src` to find the source when available.

- Browse [reconstructed C++](work/src), [shared headers](work/include/source2) and [generated C++](work/protos/gen).
- Check [source dependencies](data/matches/closures.json) using the record’s `closure_id`.
- Read the [bytematch guide](docs/bytematch.md) to compare compiled code or run the standalone example.

The initial snapshot combined local revisions `f900adf8` and `31d13d1a`. Some records refer to external dependencies, local toolchains or generated groups. The archive excludes reference binaries, build outputs, private logs and vendored libraries.

To refresh the graphic after updating the match records, run `python tools/progress.py PATH_TO_LOCAL_INVENTORY` from the repository root.
