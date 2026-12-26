// src: RTTI .?AVCBaseEntity@@ slots 117 and 119, .?AVCItemGenericTriggerHelper@@ slot 119; public Source SDK
//      baseentity.cpp CBaseEntity::StartTouch, EndTouch.
#include "source2/server_item_generic.h"
#include "source2/server_entity_handle_lookup.h"

bool Server_ItemGenericIsTriggeredBy(CItemGeneric* pItem, CBaseEntity* pOther); // src: server.dll:0x871520; guess: name
void Server_ItemGenericUpdateGlow(CItemGeneric* pItem);                         // src: server.dll:0x871ed0; guess: name

// src: public Source SDK CBaseEntity::GetMoveParent; the parent of the scene node
inline CBaseEntity* GetMoveParent(CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

// server.dll:0x3a4190 (36 B)
void CBaseEntity::StartTouch(CBaseEntity* pOther) {
    // notify parent
    CBaseEntity* pMoveParent = GetMoveParent(this);
    if (pMoveParent)
        pMoveParent->StartTouch(pOther);
}

// server.dll:0x3a4210 (36 B)
void CBaseEntity::EndTouch(CBaseEntity* pOther) {
    // notify parent
    CBaseEntity* pMoveParent = GetMoveParent(this);
    if (pMoveParent)
        pMoveParent->EndTouch(pOther);
}

inline void CItemGeneric::OnTriggerHelperEndTouch(CBaseEntity* pOther) {
    CBaseEntity::EndTouch(pOther);
    if (m_bHasTriggerRadius && Server_ItemGenericIsTriggeredBy(this, pOther)) {
        m_OnTriggerEndTouch.FireOutput(pOther, this);
        m_bPlayerInTriggerRadius = false;
        Server_ItemGenericUpdateGlow(this);
    }
}

// server.dll:0x872340 (313 B)
void CItemGenericTriggerHelper::EndTouch(CBaseEntity* pOther) {
    CBaseEntity::EndTouch(pOther);
    const CBaseHandle& hParentItem = reinterpret_cast<const CBaseHandle&>(m_hParentItem);
    if (HandleIdentity(g_pEntityList, hParentItem) && pOther != EntityInstanceFromHandle(g_pEntityList, hParentItem))
        static_cast<CItemGeneric*>(EntityInstanceFromHandle(g_pEntityList, hParentItem))->OnTriggerHelperEndTouch(pOther);
}
