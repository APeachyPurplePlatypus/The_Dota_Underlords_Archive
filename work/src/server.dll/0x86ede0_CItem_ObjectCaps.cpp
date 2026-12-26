// game/server/items.cpp
// src: RTTI (.?AVCItem@@, vtable server.dll:0xf43190 slot 18);
//      Source SDK 2013 CItem::ObjectCaps (slot 18 is named GetHierarchyTransmitFlags in server_entities.h).
// Reconstructed Source 2 server CItem::GetHierarchyTransmitFlags (server.dll:0x86ede0, 118 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_item_generic.h"

namespace {
inline uint32_t BaseEntityObjectCaps(CBaseEntity* pSelf) {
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
} // namespace

// server.dll:0x86ede0 (118 B, vtable slot 18)
uint32_t CItem::GetHierarchyTransmitFlags() {
    return BaseEntityObjectCaps(this) | 0x40000821u;
}
