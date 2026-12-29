// src: RTTI CNavArea (server.dll:0xc794f8 slot 9, 0xbc2360, 555 B);
//      str ("CNavArea::PostLoad: Corrupt navigation ladder data. Cannot connect Navigation Areas.\n",
//           "CNavArea::PostLoad: Corrupt navigation data. Cannot connect Navigation Areas.\n");
//      imp:tier0.dll!Msg; public Source SDK game/server/nav_area.cpp CNavArea::PostLoad.

#include "source2/navlib_volumes.h"
#include "source2/mathlib/vector_inlines.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

static constexpr float HalfHumanHeight = 35.5f; // public Source SDK nav.h
static constexpr uint64_t NAV_WATER_CONTENTS_MASK = 0x3021; // src: server.dll:0xbc239c

NavErrorType CNavArea::PostLoad(CNavMesh* pNavMesh) {
    if (INavPhysicsInterface* pPhys = pNavMesh->m_pPhysicsInterface) {
        if (pPhys->GetPointContents(
                GetCenter() + Vector{ 0.0f, 0.0f, HalfHumanHeight }, NAV_WATER_CONTENTS_MASK)) {
            m_nAreaState84 |= 1;
        }
    }

    NavErrorType error = NAV_OK;

    for (int d = 0; d < 2; ++d) {
        NavLadderList_t** ppLadders = GetLadderList(d);
        if (ppLadders) {
            for (NavLadderConnect_t& connect : **ppLadders) {
                uint32_t id = connect.m_nID;
                if (pNavMesh->FindLadder(connect.m_pLadder) == -1) {
                    connect.m_pLadder = pNavMesh->GetLadderByID(id);
                }
                if (id && connect.m_pLadder == nullptr) {
                    Msg("CNavArea::PostLoad: Corrupt navigation ladder data. Cannot connect Navigation Areas.\n");
                    error = NAV_CORRUPT_DATA;
                }
            }
        }
    }

    for (int d = 0; d < NUM_DIRECTIONS; ++d) {
        uint32_t nCount = m_pConnect[d]->Count();
        for (uint32_t i = 0; i < nCount; ++i) {
            NavConnect_t& connect = m_pConnect[d]->m_aConnects[i];
            uint32_t id = connect.m_nID;
            connect.m_pArea = pNavMesh->GetNavAreaByID(id);
            if (id && connect.m_pArea == nullptr) {
                Msg("CNavArea::PostLoad: Corrupt navigation data. Cannot connect Navigation Areas.\n");
                error = NAV_CORRUPT_DATA;
            }
            if (connect.m_nEdge == -1) {
                connect.m_nEdge = static_cast<int8_t>(OppositeDirection(static_cast<NavDirType>(d)));
            }
        }
    }

    UpdateBlocked(false);
    return error;
}
