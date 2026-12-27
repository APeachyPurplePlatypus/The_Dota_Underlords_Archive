# The Dota Underlords Archive

**109,256 of 147,704 functions matched** across the Windows x64 client, server and host in build 552. The matches cover **61.72% of inventoried code bytes**. There are 38,448 functions left to match.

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
| [Client](data/matches/client.jsonl) | 48,765 / 68,732 | 70.95% | 7,098,673 / 12,511,522 | 56.74% |
| [Server](data/matches/server.jsonl) | 44,112 / 61,900 | 71.26% | 7,396,691 / 12,283,439 | 60.22% |
| [Host](data/matches/host.jsonl) | 16,379 / 17,072 | 95.94% | 2,516,037 / 2,768,883 | 90.87% |
| **Total** | **109,256 / 147,704** | **73.97%** | **17,011,401 / 27,563,844** | **61.72%** |

The dashboard counts each inventoried function once per module and relative virtual address. Byte coverage weights larger functions more heavily. These figures measure matching progress and do not indicate how much of the game is playable.

## How to read a match

The records distinguish **28,014** matches with fully resolved references, **74,499** with masked references and **6,743** unbound records. The totals include all three tiers. A single C++ function can span several inventory entries. Use the `chain_root` field to group them and `src` to find the source when available.

- Browse [reconstructed C++](work/src), [shared headers](work/include/source2) and [generated C++](work/protos/gen).
- Check [source dependencies](data/matches/closures.json) using the record’s `closure_id`.
- Read the [bytematch guide](docs/bytematch.md) to compare compiled code or run the standalone example.

The initial snapshot combined local revisions `f900adf8` and `31d13d1a`. Some records refer to external dependencies, local toolchains or generated groups. The archive excludes reference binaries, build outputs, private logs and vendored libraries.

To refresh the graphic after updating the match records, run `python tools/progress.py PATH_TO_LOCAL_INVENTORY` from the repository root.
