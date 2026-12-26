// src: RTTI (.?AVCEconWearable@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_econ_wearable.h);
//      reads server_abilities.h & server_entities.h read-only.
// Reconstructed Source 2 server CEconWearable netmsg methods (4 RVAs / 437 B):
//   UpdateOnRemove (0x995770, 76 B), SetWearableModel (0x9dbd10, 98 B),
//   Equip (0x9dbe50, 201 B), UnEquip (0x9dbf20, 62 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_econ_wearable.h"

// server.dll:0x995770 (76 B)
void CEconWearable::UpdateOnRemove() {
    static_cast<IWearableEntityOps*>(static_cast<void*>(this))->SetOwnerEntity(nullptr);
    IWearableAttrManager* pAttrMgr = &m_AttributeManager;
    pAttrMgr->ClearCache();
    if (m_bHasAnimGraphCache) {
        m_bHasAnimGraphCache = false;
    }
    Server_WearableGlowDestroy(static_cast<uint8_t*>(static_cast<void*>(this)) + 0x550, false);
    DAC_BaseEntity_UpdateOnRemove(this);
}

// server.dll:0x9dbd10 (98 B)
void CEconWearable::SetWearableModel(CWearableModelArg a, CWearableModelArg b) {
    Server_WearableBaseSetModel(this, a, b);
    m_iEFlags &= ~0x40000;
    if (GetCollisionProp()) {
        Server_WearableUpdateCollisionBounds(GetCollisionProp());
    }
}

// server.dll:0x9dbe50 (201 B)
void CEconWearable::Equip(CBaseEntity* pOwner) {
    if (!CanEquip(pOwner)) {
        RemoveFrom(pOwner, true);
        return;
    }
    Server_WearableDisableCollision(&m_Collision);
    m_pfnTouch = nullptr;
    SetAbsVelocity(g_WearableVecOrigin);
    Server_WearableFollowEntity(this, pOwner, true);
    static_cast<IWearableEntityOps*>(static_cast<void*>(this))->SetOwnerEntity(pOwner);
    IWearableAttrManager* pAttrMgr = &m_AttributeManager;
    pAttrMgr->ClearCache();
    static_cast<IWearableEntityOps*>(static_cast<void*>(this))->ChangeTeam(pOwner->m_iTeamNum);
    if (Server_WearableIsEntityActive(this)) {
        UpdateBodygroups(pOwner, 1);
    }
}

// server.dll:0x9dbf20 (62 B)
void CEconWearable::UnEquip(CBaseEntity* pOwner) {
    UpdateBodygroups(pOwner, 0);
    Server_WearableStopFollowing(this);
    static_cast<IWearableEntityOps*>(static_cast<void*>(this))->SetOwnerEntity(nullptr);
    IWearableAttrManager* pAttrMgr = &m_AttributeManager;
    pAttrMgr->ClearCache();
}
