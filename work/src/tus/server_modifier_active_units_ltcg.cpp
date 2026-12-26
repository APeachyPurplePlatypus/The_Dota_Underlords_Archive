// src: RTTI CDAC_Modifier_ArcWarden_Clone, CDAC_Modifier_Synergy_Demon; str "modifier_arc_warden_clone", "modifier_demon"
// Modifier functions that copy the list of active units and compare each with the parent (0x2a4660, an 86 B leaf without .pdata, body below).
// Object build: a saved register holds the unit over the call of 0x2a4660; shipped code keeps it, or its vtable, in r10, so the register use of the
// getter was known there.
#include "../server.dll/include/dac_unit_search.h"
#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/i2_dac_modifier_synergy.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920, as in dac_unit_search.cpp
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

// server.dll:0x2a4660 (86 B leaf)
CDAC_NPC* CDAC_Modifier::GetParent() const
{
    return GetModifierParent(this);
}

class CDAC_Modifier_ArcWarden_Clone : public CDAC_Modifier {
public:
    CModifierFunctionResult GetManaFromDamagePercentage(const CModifierParams& params);

    int32_t m_nCloneDmgReduction;    // +0x840 str "clone_dmg_reduction"
    int32_t m_nCloneManaPctLossPer;  // +0x844 str "clone_mana_pct_loss_per"
};
static_assert(offsetof(CDAC_Modifier_ArcWarden_Clone, m_nCloneManaPctLossPer) == 0x844, "m_nCloneManaPctLossPer");

// server.dll:0x134e50 (478 B): MODIFIER_PROPERTY_MP_FROM_DAMAGE_INCOMING / OUTGOING_AMPLIFY_PERCENTAGE (+0x220, +0x228, registered at 0x135030).
// Every friend with the clone modifier takes its share off. guess: name
CModifierFunctionResult CDAC_Modifier_ArcWarden_Clone::GetManaFromDamagePercentage(const CModifierParams& params)
{
    if (m_nCloneManaPctLossPer == 0)
        return 0.0f;

    float flRemaining = 1.0f;
    float flPerClone = 1.0f - m_nCloneManaPctLossPer * 0.01f;
    {
        CUtlVector<CDAC_NPC*> vecUnits;
        vecUnits = g_DACActiveNPCs;
        for (CDAC_NPC* pUnit : vecUnits) {
            if (pUnit->m_iTeamNum == GetParent()->m_iTeamNum
                && pUnit->m_pModifierManager->FindModifierByName("modifier_arc_warden_clone", nullptr))
                flRemaining *= flPerClone;
        }
    }
    return (float)-(100 - (int)(flRemaining * 100.0f));
}

class CDAC_Modifier_Synergy_Demon : public CDAC_Modifier_Synergy {
public:
    void FUN_338ed0(); // called at the start of a combat, for a new unit (0x3385b0) and by the champion Morphling (0x17b4c0)

    int32_t m_nActiveDemonCount; // +0x850 guess: name, as in 0x338470
};
static_assert(offsetof(CDAC_Modifier_Synergy_Demon, m_nActiveDemonCount) == 0x850, "m_nActiveDemonCount");

// server.dll:0x338ed0 (519 B): counts the friends that are demons by keyword or by modifier
void CDAC_Modifier_Synergy_Demon::FUN_338ed0()
{
    m_nActiveDemonCount = 0;
    CUtlVector<CDAC_NPC*> vecUnits;
    vecUnits = g_DACActiveNPCs;
    for (CDAC_NPC* pUnit : vecUnits) {
        if (!pUnit->InSameTeam(GetParent()))
            continue;
        bool bIsDemon = pUnit->GetKeywords().HasElement((EUnitKeyword)2);
        if (bIsDemon || pUnit->m_pModifierManager->FindModifierByName("modifier_demon", nullptr))
            ++m_nActiveDemonCount;
    }
}
