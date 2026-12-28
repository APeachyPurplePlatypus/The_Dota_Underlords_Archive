// src: public Source SDK game/server/commentarysystem.cpp (CPointCommentaryNode::PlayerActivated, InputStartCommentary, StopPlaying,
//      CCommentarySystem::GetActiveNode, SetActiveNode).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/entity_handle_parts.h"
#include "source2/entity_io.h"
#include "source2/server_commentary_system.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_gamestats.h"
#include "source2/server_point_commentary.h"

inline void CPointCommentaryNode::StopPlaying() {
    if (m_bActive)
        FinishCommentary(true);
}

inline CPointCommentaryNode* GetActiveNode(const CCommentarySystem* pCommentarySystem) {
    return static_cast<CPointCommentaryNode*>(EntityInstanceFromHandle(g_pEntityList, pCommentarySystem->m_hActiveCommentaryNode));
}

inline void SetActiveNode(CCommentarySystem* pCommentarySystem, CPointCommentaryNode* pNode) {
    SetHandlePartsFromEntity(pCommentarySystem->m_hActiveCommentaryNode, pNode);
    SetHandlePartsFromEntity(pCommentarySystem->m_hLastCommentaryNode, pNode);
}

// server.dll:0x80dd30 (195 B)
void CPointCommentaryNode::PlayerActivated() {
    gamestats->Event_Commentary();

    if (m_bActive) {
        StopPlaying();
    } else {
        StartCommentary();
        SetActiveNode(g_pCommentarySystem, this);
    }
}

// server.dll:0x810110 (314 B)
void CPointCommentaryNode::InputStartCommentary(inputdata_t& inputdata) {
    if (!m_bActive) {
        if (GetActiveNode(g_pCommentarySystem))
            GetActiveNode(g_pCommentarySystem)->StopPlaying();

        PlayerActivated();
    }
}
