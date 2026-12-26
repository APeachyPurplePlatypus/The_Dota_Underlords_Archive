// src: public Source SDK game/client/c_baseentity.cpp C_BaseEntity::GetSoundSpatialization
#include "../../include/source2/client_entity_model.h"

static inline bool IsDormant(const C_BaseEntity* pEntity) { return (pEntity->m_pEntity->m_flags >> 7) & 1; } // as in client.dll:0x2b2820

// client.dll:0x7c6a10 (316 B), slot 64
bool C_BaseEntity::GetSoundSpatialization(SpatializationInfo_t& info) {
    // World is always audible
    if (IsWorld())
        return true;
    // Out of PVS
    if (IsDormant(this))
        return false;

    if (info.pflRadius)
        *info.pflRadius = g_pModelInfo->GetModelRadius(GetEntityModel(this));
    if (info.pOrigin)
        *info.pOrigin = m_pGameSceneNode->GetAbsOrigin();
    if (info.pAngles)
        *info.pAngles = m_pGameSceneNode->GetAbsAngles();
    return true;
}
