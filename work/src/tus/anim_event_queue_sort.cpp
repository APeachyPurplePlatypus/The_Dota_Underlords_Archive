// src: server.dll:0x71fb90 / client.dll:0x610d00 (766 B x2 = 1,532 B, std::_Sort_unchecked)
//      and server.dll:0x720600 / client.dll:0x614c50 (390 B x2 = 780 B, std::_Sort_heap_unchecked);
//      called by CBaseAnimatingController::DispatchAnimEvents (server.dll:0x6fd8c0 @ 0x6fdc9a) and
//      CBaseAnimatingOverlayController (server.dll:0x700a90 @ 0x700f4b) to sort animevent_t indices
//      by eventtime (+0x14) and tie-break nOrder (+0x28).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include <algorithm>
#include <stddef.h>
#include <stdint.h>

#include "source2/server_anim_event.h"

// guess: enclosing function name instantiating the shipped lambda std::sort specialization
void SortAnimEventQueueIndices(int* pFirst, int* pLast, const animevent_t* pEvents) {
    std::sort(pFirst, pLast, [pEvents](const int& a, const int& b) {
        float flA = pEvents[a].eventtime;
        float flB = pEvents[b].eventtime;
        if (flA == flB)
            return pEvents[a].nOrder < pEvents[b].nOrder;
        return flA < flB;
    });
}
