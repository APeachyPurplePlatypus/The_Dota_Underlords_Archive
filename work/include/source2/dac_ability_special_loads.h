#pragma once
// Loads one key of the ability definition into a per-level value list. src: expanded in every Spawn override of the abilities and items
// with such lists (server.dll:0xe5bf0 and others).
#include "source2/dac_item_dtors.h"
#include "source2/dac_kv3_special_loaders.h"

// guess: names. Every Spawn override expands this for each of its keys.
inline const KeyValues3* FindAbilitySpecial(CDAC_Ability& ability, const char* pszKey)
{
    KeyValues3* pAbilityKV = ability.GetAbilityKeyValues();
    return pAbilityKV ? pAbilityKV->FindMemberByName(pszKey) : nullptr;
}

inline void LoadAbilitySpecial(CDAC_Ability& ability, const char* pszKey, CUtlVector<int32_t>& vecValues)
{
    if (const KeyValues3* pMember = FindAbilitySpecial(ability, pszKey))
        LoadKV3IntVector(vecValues, pMember);
}

inline void LoadAbilitySpecial(CDAC_Ability& ability, const char* pszKey, CUtlVector<float>& vecValues)
{
    if (const KeyValues3* pMember = FindAbilitySpecial(ability, pszKey))
        LoadKV3FloatVector(vecValues, pMember);
}
