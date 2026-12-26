// src: RTTI (CDAC_Modifier_Beastmaster_Axe_Stack_Counter, CDAC_Modifier_Alchemist_3star,
//            CDAC_Ability_Axe_Culling_Blade, CDAC_Modifier_Medusa_StoneGaze, CDAC_Ability_Terrorblade_3star)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "include/dac_modifier_events.h"
#include "source2/server_dac_modifier_barriers.h"

// server.dll:0x298c50: looks a modifier up by name in a unit's modifier manager (null when absent).
CDAC_Modifier* FUN_298c50(CDAC_ModifierManager* pManager, const char* pszModifierName, CDAC_NPC* pCaster);

// server.dll:0x2a2d00: destroys/removes a modifier (second parameter passed as false here).
void FUN_2a2d00(CDAC_Modifier* pModifier, bool bForce);

CModifierFunctionResult CDAC_Modifier_Beastmaster_Axe_Stack_Counter::GetModifierBonusDamagePerStack(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if ((params.nDamageflags & DAC_DAMAGE_FLAG_REFLECTION) == 0 && pAttacker != nullptr && GetModifierCaster(this) == pAttacker) {
        return static_cast<float>(GetStackCount() * m_nDamageAmp);
    }
    return 0.0f;
}

class CDAC_Modifier_Alchemist_3star : public CDAC_Modifier {
public:
    virtual void Slot93();
    virtual void Slot94();
    virtual void TriggerOnParentEvent(); // slot 95 (+0x2f8)

    // src: guess - event handler calling slot 95 when target is parent (server.dll:0x30fda0, 206 B)
    CModifierFunctionResult OnTargetEvent(const CModifierParams& params);
};

CModifierFunctionResult CDAC_Modifier_Alchemist_3star::OnTargetEvent(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (pTarget && GetModifierParent(this) == pTarget) {
        TriggerOnParentEvent();
    }
    return 0.0f;
}

class CDAC_Modifier_Medusa_StoneGaze : public CDAC_Modifier {
public:
    // src: guess - remove stone gaze tracker modifier from caster (server.dll:0x1112a0, 166 B)
    void RemoveTracker();
};

void CDAC_Modifier_Medusa_StoneGaze::RemoveTracker()
{
    CDAC_NPC* pCaster = GetModifierCaster(this);
    if (pCaster) {
        CDAC_Modifier* pTracker = FUN_298c50(GetModifierCaster(this)->m_pModifierManager, "modifier_medusa_stone_gaze_tracker", pCaster);
        if (pTracker) {
            FUN_2a2d00(pTracker, false);
        }
    }
}

class CDAC_Ability_Axe_Culling_Blade : public CDAC_Ability {
public:
    // src: guess - return current enemy if castable, else nullptr (server.dll:0x16ceb0, 197 B)
    CDAC_NPC* GetCastTarget();
    // src: guess - return whether current enemy is castable (server.dll:0x16ce00, 167 B)
    bool CanCastOnCurrentEnemy();
};

CDAC_NPC* CDAC_Ability_Axe_Culling_Blade::GetCastTarget()
{
    CDAC_NPC* pTarget = GetAbilityCaster(this)->GetCurrentEnemy();
    if (!CanCastOnTarget(pTarget)) {
        return nullptr;
    }
    return pTarget;
}

bool CDAC_Ability_Axe_Culling_Blade::CanCastOnCurrentEnemy()
{
    CDAC_NPC* pTarget = GetAbilityCaster(this)->GetCurrentEnemy();
    if (CanCastOnTarget(pTarget)) {
        return true;
    }
    return false;
}

class CDAC_Ability_Terrorblade_3star : public CDAC_Ability {
public:
    // src: guess - check if caster has metamorph modifier (server.dll:0x172950, 154 B)
    bool IsMetamorphed();
};

bool CDAC_Ability_Terrorblade_3star::IsMetamorphed()
{
    return FUN_298c50(GetAbilityCaster(this)->m_pModifierManager, "modifier_terrorblade_metamorph", nullptr) != nullptr;
}
