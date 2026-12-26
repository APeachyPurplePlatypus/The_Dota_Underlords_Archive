// src: client.dll:0x2a9420 (CAnimGraphTraceFilter::ShouldHitEntity, 113 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define CLIENT_DLL
#include "source2/anim_graph_trace_filter.h"

bool CAnimGraphTraceFilter::ShouldHitEntity(CAnimGraphTraceEnt* pEnt) {
    if (!CAnimGraphTraceBase::ShouldHitEntity(pEnt)) {
        return false;
    }
    while (pEnt) {
        if (pEnt->IsIgnoredA()) {
            return false;
        }
        if (pEnt->m_bIsNPC) {
            return false;
        }
        if (pEnt->IsIgnoredB()) {
            return false;
        }
        AnimGraphTraceNode* pParent = pEnt->m_pGameSceneNode->m_pParent;
        pEnt = pParent ? pParent->m_pOwner : nullptr;
    }
    return true;
}
