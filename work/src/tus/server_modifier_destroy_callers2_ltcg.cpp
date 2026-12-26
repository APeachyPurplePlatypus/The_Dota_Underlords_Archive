// src: RTTI CDAC_Modifier_EmberSpirit_SleightOfFist_Caster, CDAC_Ability_Sniper_Assassinate; str "modifier_sniper_assassinate"
// More callers of 0x2a2d00. The bodies of 0x2a2d00 (does not match) and 0x2a4660 and the caller that passes true come with the first source.
#include "server_remove_modifier_by_name_ltcg.cpp"
#include "source2/server_entity_effects.h"

void DestroyModifierMarkedForDeletion(CDAC_Modifier* pModifier); // src: server.dll:0x2a30d0

// guess: names, from the tests in 0x2a73c0
enum DACRemoveModifierFlags_t {
    DAC_REMOVE_DEBUFFS = 0x01,
    DAC_REMOVE_BUFFS = 0x02,
    DAC_REMOVE_FROM_ITEMS = 0x04,
    DAC_REMOVE_FROM_ABILITIES = 0x08,
    DAC_REMOVE_PERMANENT = 0x10,
    DAC_REMOVE_PERSISTENT = 0x20, // also modifiers that stay after the combat
};

// Deletes the modifiers that were ended, last to first, unless the list is in use. guess: name
inline void DeleteMarkedModifiers(CDAC_ModifierManager* pManager)
{
    if (pManager->m_iLockRefCount > 0)
        return;
    for (int i = pManager->m_modifierlist.Count() - 1; i >= 0; --i) {
        CDAC_Modifier* pModifier = DAC_GetModifier(pManager, i, true);
        if (pModifier && pModifier->m_bMarkedForDeletion)
            DestroyModifierMarkedForDeletion(pModifier);
    }
}

// server.dll:0x2a73c0 (464 B). guess: name
void RemoveAllModifiers(CDAC_ModifierManager* pManager, int nFlags, bool bDeleteNow, bool bOnDeath)
{
    for (int i = pManager->m_modifierlist.Count() - 1; i >= 0; --i) {
        CDAC_Modifier* pModifier = DAC_GetModifier(pManager, i, false);
        if (!pModifier)
            continue;
        if (!pModifier->RemoveOnDeath() && bOnDeath)
            continue;
        CDAC_Ability* pAbility = GetModifierAbility(pModifier);
        if (pAbility && pAbility->IsItem()) {
            if (!(nFlags & DAC_REMOVE_FROM_ITEMS))
                continue;
        } else if (!(nFlags & DAC_REMOVE_FROM_ABILITIES)) {
            continue;
        }
        if (!pModifier->RemoveOnCombatEnd() && !(nFlags & DAC_REMOVE_PERSISTENT))
            continue;
        if (pModifier->IsPermanent() && !(nFlags & DAC_REMOVE_PERMANENT))
            continue;
        if (pModifier->IsDebuff() && !(nFlags & DAC_REMOVE_DEBUFFS))
            continue;
        if (!pModifier->IsDebuff() && !(nFlags & DAC_REMOVE_BUFFS))
            continue;
        Server_DACModifierDestroy(pModifier, false, nullptr, nullptr);
    }
    if (bDeleteNow == true)
        DeleteMarkedModifiers(pManager);
}

class CDAC_Ability_EmberSpirit_SleightOfFist : public CDAC_Ability {
public:
    void FUN_161810(); // server.dll:0x161810
};

class CDAC_Modifier_EmberSpirit_SleightOfFist_Caster : public CDAC_Modifier {
public:
    void OnDestroy() override;
};

// server.dll:0x1621f0 (607 B, slot 71)
void CDAC_Modifier_EmberSpirit_SleightOfFist_Caster::OnDestroy()
{
    CDAC_NPC* pCaster = GetModifierCaster(this);
    if (pCaster)
        RemoveEffects(pCaster, EF_NODRAW);
    RemoveModifierByName(GetModifierParent(this)->m_pModifierManager, "modifier_ember_spirit_sleight_of_fist_caster_invulnerability");
    CDAC_Ability_EmberSpirit_SleightOfFist* pAbility = dynamic_cast<CDAC_Ability_EmberSpirit_SleightOfFist*>(GetModifierAbility(this));
    if (pAbility)
        pAbility->FUN_161810();
}

class CDAC_Ability_Sniper_Assassinate : public CDAC_Ability {
public:
    void ApplyAssassinateTargetModifier(bool bApply, CDAC_NPC* pTarget); // guess: name, as in 0x0eada0
};

// server.dll:0x0ea7e0 (626 B)
void CDAC_Ability_Sniper_Assassinate::ApplyAssassinateTargetModifier(bool bApply, CDAC_NPC* pTarget)
{
    if (!pTarget)
        return;
    if (bApply) {
        if (GetOwnerUnit(this)) {
            KeyValues kv("modifier_sniper_assassinate");
            kv.SetFloat("duration", 4.0f);
            pTarget->AddNewModifier(GetOwnerUnit(this), this, "modifier_sniper_assassinate", &kv, true);
        }
    } else {
        RemoveModifierByName(pTarget->m_pModifierManager, "modifier_sniper_assassinate");
    }
}
