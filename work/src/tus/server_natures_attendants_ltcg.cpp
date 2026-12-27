// The wisps of Enchantress. src: RTTI CDAC_Modifier_Enchantress_NaturesAttendants (vtable slot 67); value names "heal_interval", "heal", "radius",
// "wisp_count" of its OnCreated (server.dll:0xd56c0); particle and attachment names; schema enum modifierfunction
// The bodies of 0x0cb2d0, 0x725f60, 0x723500 and of the caster getter 0x0f2940 come from the included sources.
#include "server_area_effect_callers_ltcg.cpp"
#include "server_particle_control_body_ltcg.cpp"
#include "source2/shared_exact_utils_g16.h"
#include "../server.dll/include/dac_modifier_minimum.h"

__declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // src: import vstdlib.dll!RandomInt

// Highest value of the handlers, not below 0. src: expanded in server.dll:0x2b7320 (same text there). guess: name
static inline float GetModifierMaximum(CDAC_ModifierManager* pManager, int nFunction, const CModifierParams& params)
{
    if (!pManager->HasFunctionHandlers(nFunction))
        return 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = FindFunctionHandlers(pManager, nFunction);
    if (!pHandlers)
        return 0.0f;
    float flMaximum = 0.0f;
    for (ModifierFunctionHandler_t& handler : *pHandlers) {
        CModifierFunctionResult result = (handler.m_pModifier->*handler.m_pfnHandler)(params);
        flMaximum = Max(result.m_flValue, flMaximum);
    }
    return flMaximum;
}

// Result of the handler whose modifier has the highest priority. src: as in server.dll:0x2b7320, but 0xd5f7b and 0x141066 set the priority first. guess: name
static inline float GetModifierByPriority(CDAC_ModifierManager* pManager, int nFunction, const CModifierParams& params)
{
    if (!pManager->HasFunctionHandlers(nFunction))
        return 0.0f;
    CUtlVector<ModifierFunctionHandler_t>* pHandlers = FindFunctionHandlers(pManager, nFunction);
    if (!pHandlers)
        return 0.0f;
    int nHighestPriority = -999;
    ModifierFunctionHandler_t* pBest = nullptr;
    for (ModifierFunctionHandler_t& handler : *pHandlers) {
        int nPriority = handler.m_pModifier->GetPriority();
        if (nPriority > nHighestPriority) {
            nHighestPriority = nPriority;
            pBest = &handler;
        }
    }
    if (!pBest)
        return 0.0f;
    CModifierFunctionResult result(0.0f);
    result = (pBest->m_pModifier->*pBest->m_pfnHandler)(params);
    return result.m_flValue;
}

static inline int GetMissingHealth(const CDAC_NPC* pUnit) { return pUnit->GetMaxHealth() - pUnit->m_iHealth; }

static inline bool IsHealingDisabled(const CDAC_NPC* pUnit)
{
    return GetModifierMaximum(pUnit->m_pModifierManager, MODIFIER_PROPERTY_DISABLE_HEALING, g_DefaultModifierParams) == 1.0f;
}

static inline bool IsIllusion(const CDAC_NPC* pUnit)
{
    return GetModifierByPriority(pUnit->m_pModifierManager, MODIFIER_PROPERTY_IS_ILLUSION, g_DefaultModifierParams) != 0.0f;
}

class CDAC_Modifier_Enchantress_NaturesAttendants : public CDAC_Modifier {
public:
    void OnIntervalThink() override;

    float m_flHealInterval;   // +0x840 str "heal_interval"
    float m_flHeal;           // +0x844 str "heal"
    int32_t m_nRadius;        // +0x848 str "radius"
    int32_t m_nWispCount;     // +0x84c str "wisp_count"
    ParticleIndex_t m_nFXIndex; // +0x850 guess: name; the wisps, one control point for each from 3 on
};
static_assert(offsetof(CDAC_Modifier_Enchantress_NaturesAttendants, m_nFXIndex) == 0x850, "m_nFXIndex");

// server.dll:0xd5ae0 (1,857 B): every wisp heals a random hurt unit nearby; without one all wisps stay with the parent
void CDAC_Modifier_Enchantress_NaturesAttendants::OnIntervalThink()
{
    const int k_nIdleWispsControlPoint = 2;
    const int k_nFirstWispControlPoint = 3;

    CUtlVector<CDAC_NPC*> vecHurtUnits = FindUnitsInCellRange(GetModifierCaster(this)->m_iTeamNum, UnitOrigin(GetModifierCaster(this)), m_nRadius, 1, 0x37, 0x40, FIND_ANY_ORDER);
    for (int i = vecHurtUnits.Count() - 1; i >= 0; --i) {
        CDAC_NPC* pUnit = ToDACNPC(vecHurtUnits[i]);
        if (GetMissingHealth(pUnit) <= 0 || IsHealingDisabled(pUnit) || pUnit->m_bIsPlaceableItem)
            vecHurtUnits.Remove(i);
    }

    if (vecHurtUnits.Count() == 0) {
        GameParticleManager()->SetParticleControl(m_nFXIndex.m_Data, k_nIdleWispsControlPoint, Vector((float)m_nWispCount, 0.0f, 0.0f));
        for (int i = 0; i < m_nWispCount; ++i)
            GameParticleManager()->SetParticleControlEnt(m_nFXIndex, i + k_nFirstWispControlPoint, GetParent(), 5, "attach_hitloc", UnitOrigin(GetParent()));
        return;
    }

    int nHealingWisps = 0;
    for (int i = 0; i < m_nWispCount; ++i) {
        if (vecHurtUnits.Count() == 0)
            break;
        int nChosen = RandomInt(0, vecHurtUnits.Count() - 1);
        CDAC_NPC* pUnit = ToDACNPC(vecHurtUnits[nChosen]);
        if (!pUnit)
            continue;
        DAC_HealUnit(pUnit, m_flHeal, GetModifierAbility(this), false, true, Server_ModifierGetCasterHelper(this));
        IsIllusion(pUnit);

        ++nHealingWisps;
        ParticleIndex_t nHealFX = GameParticleManager()->CreateParticle("particles/units/heroes/hero_enchantress/enchantress_natures_attendants_heal.vpcf", 2, pUnit);
        GameParticleManager()->SetParticleControlEnt(nHealFX, 0, pUnit, 5, "attach_hitloc", UnitOrigin(pUnit));
        GameParticleManager()->SetParticleControlEnt(nHealFX, 1, pUnit, 1, nullptr, vec3_invalid);
        GameParticleManager()->ReleaseParticleIndex(nHealFX);
        GameParticleManager()->SetParticleControlEnt(m_nFXIndex, i + k_nFirstWispControlPoint, pUnit, 5, "attach_hitloc", UnitOrigin(pUnit));
        if (GetMissingHealth(pUnit) <= 0)
            vecHurtUnits.Remove(nChosen);
    }
    GameParticleManager()->SetParticleControl(m_nFXIndex.m_Data, k_nIdleWispsControlPoint, Vector((float)(m_nWispCount - nHealingWisps), 0.0f, 0.0f));
}
