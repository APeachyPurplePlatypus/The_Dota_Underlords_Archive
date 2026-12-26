// src: RTTI CDAC_Modifier_Assassin_TemplarAssassin, server.dll:0x18e770
#include "source2/server_dac_modifier_templar_assassin.h"
#include "source2/server_abilities.h"
#include "source2/server_engine_entity_ops.h"

namespace {
// src: guess - missing definitions and missing names have distinct fallbacks.
const char* GetAbilityName(const CDAC_Ability* pAbility)
{
    const char* pszName = nullptr;
    if (pAbility->m_pAbilityData) {
        pszName = pAbility->m_pAbilityData->m_pszAbilityName;
        if (!pszName)
            pszName = "";
    }
    return pszName ? pszName : "<NoAbilityName>";
}

// src: guess - compare interned names by pointer before checking their text.
bool NamesEqual(const char* a, const char* b)
{
    return a == b || Server_Strcmp(a, b) == 0;
}
}

// src: guess - slot 71 triggers Meld when the parent's vanish ends.
void CDAC_Modifier_Assassin_TemplarAssassin::OnDestroy()
{
    const char* pszMeld = "templar_assassin_meld";
    for (int i = 0; i < GetParent()->m_vecAbilities.Count(); ++i) {
        auto& abilities = GetParent()->m_vecAbilities;
        CBaseEntity* pEntity = abilities.IsValidIndex(i)
            ? DACJullHappyHourDetail::LookupModifierEntity(abilities[i]) : nullptr;
        CDAC_Ability* pAbility = pEntity ? dynamic_cast<CDAC_Ability*>(pEntity) : nullptr;
        if (NamesEqual(GetAbilityName(pAbility), pszMeld)) {
            pAbility->OnOwnerAttackLanded();
            break;
        }
    }

    CDAC_Modifier_Assassin_SimpleVanish::OnDestroy();
}
