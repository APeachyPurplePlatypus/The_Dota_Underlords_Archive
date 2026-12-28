// src: game/shared/dac/dac_defs.cpp (`host.dll:0x1b4550..0x1b46f7`, 423 B, 1 chunk)
// Reconstructed Source 2 Translation Unit: puzzle valid board positions KV3 array parser.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, flags=["/Ob3", "/d2OptimizeMagicStatics-", "/fp:fast", "/Iwork/include"]).

#include <stddef.h>
#include <stdint.h>

#include "source2/kv3_transfer_load.h"
#include "source2/dac_puzzle_setup.h"

extern "C" __declspec(dllimport) double V_atofloat64(const char* str);

// guess: name (parses [[x, y], ...] array of valid 8x4 player-side board tiles into a 32-bit mask;
//              negative x selects full row, negative y selects full column, both negative selects all tiles)
int32_t DACPuzzle_ParseValidBoardPositions(KeyValues3* pKV) {
    uint32_t nMask = 0;
    KeyValues3::ArrayIter it = pKV->GetArrayIter();
    for (KeyValues3* pElem; it.GetCurrent(pElem); it.Advance()) {
        KeyValues3* pX = pElem->GetArrayElementChecked(0);
        KeyValues3* pY = pElem->GetArrayElementChecked(1);
        int x = KV3_GetNumber<int>(pX);
        int y = KV3_GetNumber<int>(pY);
        if (y >= 4 || x >= 8) {
            continue;
        }
        if (x < 0) {
            if (y < 0) {
                nMask = 0xFFFFFFFFu;
            } else {
                nMask |= (0xFFu << (y * 8));
            }
        } else if (y < 0) {
            for (int r = 0; r < 4; ++r) {
                nMask |= (1 << x) << (r * 8);
            }
        } else {
            nMask |= (1 << (y * 8 + x));
        }
    }
    return static_cast<int32_t>(nMask);
}
