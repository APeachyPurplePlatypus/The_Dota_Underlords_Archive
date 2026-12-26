#pragma once
// Owner lookup of an ability for functions that use the owner twice in one expression. Same lookup body as
// dac_modifier_handles.h (a missing chunk gives a null identity, -1 and -2 are tested separately), here through the game
// entity system: the networked owner handle is first turned into an entity system handle.
// src: server.dll:0x38aea0, 0x38fb50. guess: names
// Include dac_modifier_events.h or gm1_dac_entity_lookup.h first; the two exclude each other and both have the entity list helpers.
#include "../../../include/source2/server_dac_particlemgr.h"

inline CBaseEntity* GameEntityOfHandle(CBaseHandle handle)
{
    if (!handle.IsValid() || handle.m_Index == 0xfffffffeu)
        return nullptr;
    int entry = handle.IsValid() ? handle.GetEntryIndex() : CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* chunk = GameEntityList()->m_pChunks[entry / 512];
    CEntityIdentity* identity = chunk ? &chunk[entry % 512] : nullptr;
    if (!identity || identity->m_EHandle != handle.m_Index)
        return nullptr;
    return identity->m_pInstance;
}

inline CBaseHandle ToEntitySystemHandle(const CBaseHandle& handle)
{
    return CBaseHandle(EntitySystemEntryIndex(handle) | ((int)handle.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS));
}

inline CDAC_NPC* GetOwnerUnit(const CDAC_Ability* pAbility)
{
    CBaseEntity* pEntity = GameEntityOfHandle(ToEntitySystemHandle(pAbility->m_hOwnerEntity));
    if (!pEntity)
        return nullptr;
    if (pEntity->m_bIsDACNPC)
        return static_cast<CDAC_NPC*>(pEntity);
    return nullptr;
}

// The (name, attach type, entity) create of server_dac_particlemgr.h with the unit whose modifiers may replace the particle
// guess: name
inline int32_t CreateParticleForUnit(const char* pszParticleName, int32_t nAttachType, CBaseEntity* pEntity, CBaseEntity* pEntityForModifiers)
{
    CDAC_ParticleManager* pParticles = g_pDACParticleManager;
    return pParticles->CreateParticle(CDACParticleCreateInfo(pszParticleName, nAttachType, pEntity, nullptr, pEntityForModifiers)).m_Data;
}
