// src: str "C:\buildworker\dac_rel_win64\build\src\game\client\dac\dac_healthbars.cpp" (client.dll:0xe3da70);
//      MSVC STL <algorithm> std::sort helpers called from client.dll:0x69c9b5 (after CDACClientSimulation::GetVisibleUnits 0x673870):
//        client.dll:0x6b48e0 (932 B, std::_Sort_unchecked)
//        client.dll:0x6b87f0 (378 B, std::_Pop_heap_hole_by_index)
//        client.dll:0x6b8aa0 (291 B, std::_Med3_unchecked)
//      Sorts visible C_DAC_NPC* units by abs origin Y ascending, then X ascending.

#include <algorithm>

#include "source2/client_dac_npc.h"

struct CDACHealthBarUnitSortPred { // guess: name
    bool operator()(C_DAC_NPC* pA, C_DAC_NPC* pB) const {
        Vector vA = pA->m_pGameSceneNode->m_vecAbsOrigin;
        Vector vB = pB->m_pGameSceneNode->m_vecAbsOrigin;
        if (vA.y < vB.y)
            return true;
        else if (vB.y < vA.y)
            return false;
        else
            return vA.x < vB.x;
    }
};

template void std::sort<C_DAC_NPC**, CDACHealthBarUnitSortPred>(
    C_DAC_NPC**, C_DAC_NPC**, CDACHealthBarUnitSortPred);
