// src: RTTI (.?AVCDAC_Ability@@), str "disabled", "three_star", disasm server.dll:0x0c9570 (690 B)
// CDAC_Ability::Spawn(const CEntityKeyValues* pKeyValues)
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/server_abilities.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_entity_handle_lookup.h"

class KeyValues3 {
public:
    bool GetMemberBool(const CDAC_KV3MemberName& name, bool bDefault) const; // src: server.dll:0xb5e3e0
};

extern void CDAC_Ability_LoadAbilityData(CDAC_Ability* pSelf, bool bForce); // src: server.dll:0x0c98c0
extern void CDAC_Ability_InitCharges(CDAC_Ability* pSelf);                  // src: server.dll:0x0cc860

static inline CDAC_NPC* ToDACNPC(CBaseEntity* pEntity) {
    if (pEntity == nullptr) {
        return nullptr;
    }
    if (pEntity->m_bIsDACNPC) {
        return static_cast<CDAC_NPC*>(pEntity);
    }
    return nullptr;
}

static inline int CallGetAbilityManaCostWithLevel(CDAC_Ability* pAbility, int nLevel) {
    using Fn = int (*)(CDAC_Ability*, int);
    void* const* pVtbl = *reinterpret_cast<void* const* const*>(pAbility);
    return reinterpret_cast<Fn>(pVtbl[250])(pAbility, nLevel);
}

static inline int CallGetAbilityCastRangeWithArgs(CDAC_Ability* pAbility, const Vector& vecLocation, CBaseEntity* pTarget) {
    using Fn = int (*)(CDAC_Ability*, const Vector&, CBaseEntity*);
    void* const* pVtbl = *reinterpret_cast<void* const* const*>(pAbility);
    return reinterpret_cast<Fn>(pVtbl[215])(pAbility, vecLocation, pTarget);
}

void CDAC_Ability::Spawn(const CEntityKeyValues* pKeyValues) {
    CDAC_Ability_LoadAbilityData(this, false);
    CBaseEntity::Spawn(pKeyValues);

    KeyValues3* pKV = GetAbilityKeyValues();
    m_bIsEnabled = !pKV->GetMemberBool(CDAC_KV3MemberName{ 0x6c39af4au, "disabled" }, false);

    if (pKV->GetMemberBool(CDAC_KV3MemberName{ 0x1830bc7bu, "three_star" }, false)) {
        CDAC_NPC* pCaster = ToDACNPC(GetOwnerEntity());
        if (pCaster->m_nRank < 3 || !g_pDACGameRules->m_pGameMode->AreThreeStarAbilitiesEnabled()) {
            m_bIsEnabled = false;
        }
    }

    if (gpGlobals->m_nTickCount >= g_pDACGameRules->m_nCombatStartTick) {
        int nLevel = 1;
        CDAC_NPC* pCaster = ToDACNPC(GetOwnerEntity());
        if (pCaster) {
            nLevel = (pCaster->m_nRank < 1) ? 1 : pCaster->m_nRank;
        }
        SetLevel(nLevel);
        OnOwnerSpawned();
        m_iManaCost = CallGetAbilityManaCostWithLevel(this, -1);
        m_iCastRange = CallGetAbilityCastRangeWithArgs(this, vec3_origin, nullptr);
        CDAC_Ability_InitCharges(this);
    }

    CGlobalVarsBase* pGlobals = gpGlobals;
    m_vCastPosition = g_vecInvalidPosition;
    float flCurTime;
    if (!pGlobals) {
        flCurTime = 0.0f;
    } else {
        flCurTime = pGlobals->GetCurTime();
    }
    DAC_BaseEntity_SetThink(this, &DAC_Ability_ThinkCallback, flCurTime, 0xa8d44694u, nullptr);
}
