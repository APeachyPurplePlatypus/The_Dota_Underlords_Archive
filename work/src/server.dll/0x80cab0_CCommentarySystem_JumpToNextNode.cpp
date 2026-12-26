// src: str "point_commentary_node"; public Source SDK game/server/commentarysystem.cpp (CCommentarySystem::JumpToNextNode,
//      CPointCommentaryNode::StopPlaying).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_commentary_system.h"
#include "source2/entity_handle_set.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_point_commentary.h"

enum { TELEPORT_NONE, TELEPORT_FADEOUT, TELEPORT_TELEPORT, TELEPORT_FADEIN }; // public Source SDK commentarysystem.cpp

inline void CPointCommentaryNode::StopPlaying()
{
    if (m_bActive) {
        FinishCommentary(true);
    }
}

static inline CBaseEntity* FindEntityByClassname(CBaseEntity* pStart, const char* pszClassname) { // public Source SDK entitylist.h
    CEntityByClassnameIterator iterator(pStart, pszClassname, 0, 0);
    return iterator.Next();
}

// server.dll:0x80cab0 (571 B)
void CCommentarySystem::JumpToNextNode(CBasePlayer* pPlayer)
{
    if (CurTime() < m_flNextTeleportTime || m_iTeleportStage != TELEPORT_NONE) {
        return;
    }

    CBaseEntity* pEnt = EntityInstanceFromHandle(g_pEntityList, m_hLastCommentaryNode);
    while ((pEnt = FindEntityByClassname(pEnt, "point_commentary_node")) != EntityInstanceFromHandle(g_pEntityList, m_hLastCommentaryNode)) {
        CPointCommentaryNode* pNode = dynamic_cast<CPointCommentaryNode*>(pEnt);
        if (pNode) {
            m_iTeleportStage = TELEPORT_FADEOUT;
            SetHandleFromEntity(m_hLastCommentaryNode, pNode);
            m_flNextTeleportTime = CurTime();

            // Stop any active nodes
            if (HandleIdentity(g_pEntityList, m_hActiveCommentaryNode)) {
                static_cast<CPointCommentaryNode*>(HandleIdentity(g_pEntityList, m_hActiveCommentaryNode)->m_pInstance)->StopPlaying();
            }
            return;
        }
    }
}
