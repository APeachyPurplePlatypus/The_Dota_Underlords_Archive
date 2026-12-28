# The Dota Underlords Archive

<<<<<<< HEAD
**110,099 of 147,704 functions matched** across the Windows x64 client, server and host in build 552. The matches cover **62.23% of inventoried code bytes**. There are 37,605 functions left to match.
=======
<<<<<<< HEAD
**110,052 of 147,704 functions matched** across the Windows x64 client, server and host in build 552. The matches cover **62.21% of inventoried code bytes**. There are 37,652 functions left to match.
=======
<<<<<<< HEAD
**110,041 of 147,704 functions matched** across the Windows x64 client, server and host in build 552. The matches cover **62.20% of inventoried code bytes**. There are 37,663 functions left to match.
=======
<<<<<<< HEAD
**110,024 of 147,704 functions matched** across the Windows x64 client, server and host in build 552. The matches cover **62.20% of inventoried code bytes**. There are 37,680 functions left to match.
=======
<<<<<<< HEAD
**110,005 of 147,704 functions matched** across the Windows x64 client, server and host in build 552. The matches cover **62.19% of inventoried code bytes**. There are 37,699 functions left to match.
=======
**110,000 of 147,704 functions matched** across the Windows x64 client, server and host in build 552. The matches cover **62.19% of inventoried code bytes**. There are 37,704 functions left to match.
>>>>>>> origin/main
>>>>>>> origin/main
>>>>>>> origin/main
>>>>>>> origin/main
>>>>>>> origin/main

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
<<<<<<< HEAD
| [Client](data/matches/client.jsonl) | 49,197 / 68,732 | 71.58% | 7,152,759 / 12,511,522 | 57.17% |
| [Server](data/matches/server.jsonl) | 44,523 / 61,900 | 71.93% | 7,482,907 / 12,283,439 | 60.92% |
| [Host](data/matches/host.jsonl) | 16,379 / 17,072 | 95.94% | 2,516,175 / 2,768,883 | 90.87% |
| **Total** | **110,099 / 147,704** | **74.54%** | **17,151,841 / 27,563,844** | **62.23%** |
=======
<<<<<<< HEAD
| [Client](data/matches/client.jsonl) | 49,158 / 68,732 | 71.52% | 7,148,710 / 12,511,522 | 57.14% |
| [Server](data/matches/server.jsonl) | 44,515 / 61,900 | 71.91% | 7,481,783 / 12,283,439 | 60.91% |
| [Host](data/matches/host.jsonl) | 16,379 / 17,072 | 95.94% | 2,516,175 / 2,768,883 | 90.87% |
| **Total** | **110,052 / 147,704** | **74.51%** | **17,146,668 / 27,563,844** | **62.21%** |
=======
<<<<<<< HEAD
| [Client](data/matches/client.jsonl) | 49,147 / 68,732 | 71.51% | 7,148,032 / 12,511,522 | 57.13% |
| [Server](data/matches/server.jsonl) | 44,515 / 61,900 | 71.91% | 7,481,783 / 12,283,439 | 60.91% |
| [Host](data/matches/host.jsonl) | 16,379 / 17,072 | 95.94% | 2,516,175 / 2,768,883 | 90.87% |
| **Total** | **110,041 / 147,704** | **74.50%** | **17,145,990 / 27,563,844** | **62.20%** |
=======
<<<<<<< HEAD
| [Client](data/matches/client.jsonl) | 49,130 / 68,732 | 71.48% | 7,146,278 / 12,511,522 | 57.12% |
| [Server](data/matches/server.jsonl) | 44,515 / 61,900 | 71.91% | 7,481,783 / 12,283,439 | 60.91% |
| [Host](data/matches/host.jsonl) | 16,379 / 17,072 | 95.94% | 2,516,175 / 2,768,883 | 90.87% |
| **Total** | **110,024 / 147,704** | **74.49%** | **17,144,236 / 27,563,844** | **62.20%** |
=======
<<<<<<< HEAD
| [Client](data/matches/client.jsonl) | 49,130 / 68,732 | 71.48% | 7,146,278 / 12,511,522 | 57.12% |
| [Server](data/matches/server.jsonl) | 44,496 / 61,900 | 71.88% | 7,480,409 / 12,283,439 | 60.90% |
| [Host](data/matches/host.jsonl) | 16,379 / 17,072 | 95.94% | 2,516,175 / 2,768,883 | 90.87% |
| **Total** | **110,005 / 147,704** | **74.48%** | **17,142,862 / 27,563,844** | **62.19%** |
=======
| [Client](data/matches/client.jsonl) | 49,129 / 68,732 | 71.48% | 7,146,044 / 12,511,522 | 57.12% |
| [Server](data/matches/server.jsonl) | 44,492 / 61,900 | 71.88% | 7,479,750 / 12,283,439 | 60.89% |
| [Host](data/matches/host.jsonl) | 16,379 / 17,072 | 95.94% | 2,516,175 / 2,768,883 | 90.87% |
| **Total** | **110,000 / 147,704** | **74.47%** | **17,141,969 / 27,563,844** | **62.19%** |
>>>>>>> origin/main
>>>>>>> origin/main
>>>>>>> origin/main
>>>>>>> origin/main
>>>>>>> origin/main

The dashboard counts each inventoried function once per module and relative virtual address. Byte coverage weights larger functions more heavily. These figures measure matching progress and do not indicate how much of the game is playable.

## How to read a match

<<<<<<< HEAD
The records distinguish **28,053** matches with fully resolved references, **75,316** with masked references and **6,730** unbound records. The totals include all three tiers. A single C++ function can span several inventory entries. Use the `chain_root` field to group them and `src` to find the source when available.
=======
<<<<<<< HEAD
The records distinguish **28,052** matches with fully resolved references, **75,270** with masked references and **6,730** unbound records. The totals include all three tiers. A single C++ function can span several inventory entries. Use the `chain_root` field to group them and `src` to find the source when available.
=======
<<<<<<< HEAD
The records distinguish **28,052** matches with fully resolved references, **75,259** with masked references and **6,730** unbound records. The totals include all three tiers. A single C++ function can span several inventory entries. Use the `chain_root` field to group them and `src` to find the source when available.
=======
<<<<<<< HEAD
The records distinguish **28,052** matches with fully resolved references, **75,242** with masked references and **6,730** unbound records. The totals include all three tiers. A single C++ function can span several inventory entries. Use the `chain_root` field to group them and `src` to find the source when available.
=======
<<<<<<< HEAD
The records distinguish **28,051** matches with fully resolved references, **75,224** with masked references and **6,730** unbound records. The totals include all three tiers. A single C++ function can span several inventory entries. Use the `chain_root` field to group them and `src` to find the source when available.
=======
The records distinguish **28,051** matches with fully resolved references, **75,219** with masked references and **6,730** unbound records. The totals above include all three tiers. Each JSONL line describes one function. Look up its source using the `src` field when available.
>>>>>>> origin/main
>>>>>>> origin/main
>>>>>>> origin/main
>>>>>>> origin/main
>>>>>>> origin/main

- Browse [reconstructed C++](work/src), [shared headers](work/include/source2) and [generated C++](work/protos/gen).
- Check [source dependencies](data/matches/closures.json) using the record’s `closure_id`.
- Read the [bytematch guide](docs/bytematch.md) to compare compiled code or run the standalone example.

The initial snapshot combined local revisions `f900adf8` and `31d13d1a`. Some records refer to external dependencies, local toolchains or generated groups. The archive excludes reference binaries, build outputs, private logs and vendored libraries.

To refresh the graphic after updating the match records, run `python tools/progress.py PATH_TO_LOCAL_INVENTORY` from the repository root.
