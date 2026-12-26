// src: RTTI CDAC_Ability_FacelessVoid_TimeWalk (base CDAC_Ability; vtable slot 7 = server.dll:0x13b5b0);
//      str "modifier_faceless_void_time_walk_tracker"
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/dac_npc_modifiers.h"

// guess: inline caster accessor of an ability: the unit owning the parent scene node (the ability entity is parented to
//        its unit). Expanded in the Spawn overrides that add a tracker modifier (server.dll 0x13b5b0).
inline CDAC_NPC* GetAbilityParentUnit(const CDAC_Ability* pAbility)
{
    CGameSceneNode* pParentNode = pAbility->m_pGameSceneNode->m_pParent;
    if (!pParentNode)
        return nullptr;
    CBaseEntity* pOwner = static_cast<CBaseEntity*>(pParentNode->m_pOwner);
    if (!pOwner || !pOwner->m_bIsDACNPC)
        return nullptr;
    return static_cast<CDAC_NPC*>(pOwner);
}

class CDAC_Ability_FacelessVoid_TimeWalk : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;
};

// server.dll:0x13b5b0 (260 B)
void CDAC_Ability_FacelessVoid_TimeWalk::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    KeyValues kv("modifier_faceless_void_time_walk_tracker");
    CDAC_NPC* pCaster = GetAbilityParentUnit(this);
    if (pCaster)
        pCaster->AddNewModifier(pCaster, this, "modifier_faceless_void_time_walk_tracker", &kv, false);
}
