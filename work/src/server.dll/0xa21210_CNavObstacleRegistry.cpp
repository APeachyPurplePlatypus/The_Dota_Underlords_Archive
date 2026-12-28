// src: server.dll:0xa21210 (CNavObstacleRegistry::~CNavObstacleRegistry, 276 B, 1 chunk),
//      server.dll:0xa21610 (CNavObstacleRegistry::RemoveIgnoredObstacle, 492 B, 3 chunks),
//      and server.dll:0xa21800 (CNavObstacleRegistry::OnObstacleRemoved, 586 B, 5 chunks);
//      class layout in work/include/source2/server_nav_obstruction_manager.h.
#define GAME_DLL
#include "source2/server_nav_obstruction_manager.h"
#include "source2/server_curtime.h"
#include "source2/navlib_volumes.h"

// src: public/tier1/generichash.h (HashInt64)
static inline uint32_t HashInt64(uint64_t h) {
    h = (~h) + (h << 21);
    h = h ^ (h >> 24);
    h = (h + (h << 3)) + (h << 8);
    h = h ^ (h >> 14);
    h = (h + (h << 2)) + (h << 4);
    h = h ^ (h >> 28);
    h = h + (h << 31);
    return static_cast<uint32_t>(h);
}

// server.dll:0xa21210 (276 B, 1 chunk)
CNavObstacleRegistry::~CNavObstacleRegistry() {}

// server.dll:0xa21610 (492 B, 3 chunks)
void CNavObstacleRegistry::RemoveIgnoredObstacle() {
    if (m_ObstacleMap.m_nCount == 0)
        return;
    int h = m_ObstacleMap.LookupKey(m_nUnknown128, HashInt64(m_nUnknown128));
    if (h != -1) {
        h = static_cast<int>(m_ObstacleMap.NextHandle(static_cast<unsigned int>(h)));
    }
    if (h == -1) {
        h = static_cast<int>(m_ObstacleMap.FirstHandle());
        if (h == -1)
            return;
    }
    m_nUnknown128 = m_ObstacleMap.m_table.Base()[h].m_KV.m_Key;
    INavObstacle* pObstacle = m_ObstacleMap.Element(static_cast<unsigned int>(h));
    if (!pObstacle)
        return;
    CBaseEntity* pEnt = dynamic_cast<CBaseEntity*>(pObstacle);
    bool bKeep = true;
    if (pEnt) {
        bKeep = (CurTime() > pEnt->m_flNavIgnoreUntilTime);
    }
    if (!bKeep) {
        RemoveObstacle(pObstacle);
    }
}

// server.dll:0xa21800 (586 B, 5 chunks)
void CNavObstacleRegistry::OnObstacleRemoved(uint64_t nObstacleId) {
    CUtlVectorFixedGrowable<uint64_t, 16> vecLinks;
    m_links.RemoveByObstacle(nObstacleId, &vecLinks);
    for (uint64_t nLink : vecLinks) {
        uint32_t nFromID = static_cast<uint32_t>((nLink >> 32) & 0xffffffu);
        int nFromEdge = static_cast<uint8_t>(nLink >> 56);
        int nToEdge = static_cast<uint8_t>(nLink >> 24);
        CNavArea* pFrom = g_pTheNavMesh->GetNavAreaByID(nFromID);
        CNavArea* pTo = g_pTheNavMesh->GetNavAreaByID(static_cast<uint32_t>(nLink & 0xffffffu));
        if (pFrom && pTo) {
            NavConnect_t* pEntry = pFrom->FindConnect(nFromEdge, pTo, nToEdge);
            if (pEntry) {
                pEntry->m_nBlocked = 0;
            }
        }
    }
}
