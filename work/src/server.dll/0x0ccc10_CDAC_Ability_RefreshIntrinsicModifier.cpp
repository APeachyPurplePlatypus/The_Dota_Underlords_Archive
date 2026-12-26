// src: str - "RefreshIntrinsicModifier" at server.dll:0x0ccc38, CDAC_Ability slot 239.
#include "source2/dac_npc_modifiers.h"
#include "source2/server_abilities.h"

IDACIntrinsicModifier* CDAC_Ability::RefreshIntrinsicModifier()
{
    if (!m_bActivated || !m_bIsEnabled)
        return nullptr;
    KeyValues kv("RefreshIntrinsicModifier");
    CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
    CBaseEntity* pOwner = pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
    if (!pOwner || !pOwner->m_bIsDACNPC)
        return nullptr;
    CDAC_NPC* pCaster = static_cast<CDAC_NPC*>(pOwner);
    if (GetIntrinsicModifierName()) {
        if (IsIntrinsicModifierHidden())
            PopulateHiddenIntrinsicModifierKV(&kv);
        PopulateIntrinsicModifierKV(&kv);
        CDAC_Modifier* pModifier = pCaster->AddNewModifier(pCaster, this, GetIntrinsicModifierName(), &kv, false);
        IntrinsicBuffRef().Set(pModifier);
        if (IntrinsicBuffRef().Get()) {
            int attributes = IntrinsicBuffRef().Get()->GetAttributes();
            IntrinsicBuffRef().Get()->m_iAttributes |= attributes | MODIFIER_ATTRIBUTE_PERMANENT;
        }
    }
    return GetIntrinsicModifier();
}
