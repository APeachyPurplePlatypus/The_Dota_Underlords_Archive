// src: public Source SDK props_shared.cpp / props.cpp BreakModelCreateSingle ("Copy over any impact flags ... pBreakModel->
//      AddSpawnFlags( pOwner->GetSpawnFlags() )", "SetFadeDistance"); callers server.dll:0x6e6698, 0x6e6888 ("prop_physics" gibs).
#include "../../include/source2/server_entities.h"
#include "include/networkvar_plain_member.h"

const uint32_t SF_PHYSPROP_MOTIONDISABLED = 0x8; // src: public Source SDK props_shared.h

// guess: type and member names (public SDK breakmodel_t)
struct BreakModelDesc_t {
    uint32_t m_aUnk[15]; // +0x00 // RULE-EXCEPTION: filler-member, 0x6e6340 reads only +0x3c and +0x40
    float m_flFadeMinDist; // +0x3c
    float m_flFadeMaxDist; // +0x40
};
static_assert(offsetof(BreakModelDesc_t, m_flFadeMinDist) == 0x3c, "BreakModelDesc_t::m_flFadeMinDist");

NETWORK_VAR_CHANGER(CBaseEntity, m_spawnflags)
NETWORK_VAR_CHANGER(CBaseModelEntity, m_fadeMinDist)
NETWORK_VAR_CHANGER(CBaseModelEntity, m_fadeMaxDist)

inline void SetSpawnFlags(CBaseEntity* pEntity, uint32_t nFlags)
{
    SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(pEntity->m_spawnflags, nFlags);
}

inline void SetFadeDistance(CBaseModelEntity* pEntity, float flMinDist, float flMaxDist)
{
    SetNetworkVar<CBaseModelEntity_NetworkVar_m_fadeMinDist>(pEntity->m_fadeMinDist, flMinDist);
    SetNetworkVar<CBaseModelEntity_NetworkVar_m_fadeMaxDist>(pEntity->m_fadeMaxDist, flMaxDist);
}

// server.dll:0x6e6340 (280 B). guess: name
void CopyBreakModelSettings(CBaseModelEntity* pBreakModel, const CBaseEntity* pOwner, const BreakModelDesc_t* pDesc)
{
    if (pOwner) {
        SetSpawnFlags(pBreakModel, pBreakModel->m_spawnflags | pOwner->m_spawnflags);
        // The pieces are never motion disabled.
        SetSpawnFlags(pBreakModel, pBreakModel->m_spawnflags & ~SF_PHYSPROP_MOTIONDISABLED);
    }
    if (pDesc->m_flFadeMinDist > 0.0f && pDesc->m_flFadeMaxDist >= pDesc->m_flFadeMinDist)
        SetFadeDistance(pBreakModel, pDesc->m_flFadeMinDist, pDesc->m_flFadeMaxDist);
}
