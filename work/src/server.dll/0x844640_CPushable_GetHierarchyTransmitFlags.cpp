// src: RTTI (.?AVCPushable@@ slot 18 / +0x90 in server.dll:0x844640, 112 B);
//      schema (work/schemas/server.dll.json via work/include/source2/server_pushable.h);
//      same hierarchy transmit pattern as CGenericFlexCycler (server.dll:0x43ba50) with bit 0x4.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_pushable.h"

static inline uint32_t Pushable_GetBaseHierarchyTransmitFlags(CBaseEntity* pSelf) {
    CGameSceneNode* pParent = pSelf->m_pGameSceneNode->m_pParent;
    if (pParent && pParent->m_pOwner) {
        CBaseEntity* pOwner = static_cast<CBaseEntity*>(pParent->m_pOwner);
        uint32_t nFlags = pOwner->GetHierarchyTransmitFlags() & 0x8Fu;
        if (pOwner->IsPlayer()) {
            return nFlags | 0x80u;
        }
        return nFlags;
    }
    return 0x80u;
}

// server.dll:0x844640 (112 B)
uint32_t CPushable::GetHierarchyTransmitFlags() {
    return Pushable_GetBaseHierarchyTransmitFlags(this) | 4u;
}
