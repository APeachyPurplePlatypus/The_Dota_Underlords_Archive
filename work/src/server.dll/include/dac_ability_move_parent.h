#pragma once
// src: server.dll:0xfee90, 0xfd890 and 0x0ccc10 (scene node, its parent at +0x48, the owner of that at +0x40)
#include "dac_unit_origin.h"

// The unit that the ability entity is attached to. guess: name (public SDK CBaseEntity::GetMoveParent)
inline CDAC_NPC* GetAbilityMoveParent(const CDAC_Ability* pAbility)
{
    CGameSceneNode* pParent = pAbility->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CDAC_NPC*>(static_cast<CBaseEntity*>(pParent->m_pOwner)) : nullptr;
}
