// src: str "CDAC_NPC::EquipItem", "pItem != nullptr", dac_npc.cpp line 3310 (assert record server.dll:0xdb9e48)
#include "source2/dac_item_dtors.h"
#include "source2/server_entity_motion.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/tier0/dbg.h"

inline bool IsDeleteInProgress(const CEntityIdentity* pIdentity) { return (pIdentity->m_flags & (1 << 9)) != 0; }

inline void SetParent(CBaseEntity* pEntity, CBaseEntity* pParent)
{
    if (pParent && IsDeleteInProgress(pEntity->m_pEntity))
        return;
    CBodyComponentServer* pParentBody = pParent ? pParent->m_CBodyComponent : nullptr;
    CBodyComponentServer* pBody = pEntity->m_CBodyComponent;
    SceneNode_SetParent(pBody->m_pSceneNode, pParentBody ? pParentBody->m_pSceneNode : nullptr, CUtlStringToken(), nullptr);
}

// server.dll:0x2bd170 (514 B)
void CDAC_NPC::EquipItem(CDAC_Item* pItem)
{
    AssertAt(pItem != nullptr, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\dac_npc.cpp", 3310);
    if (!pItem)
        return;

    SetParent(pItem, this);
    pItem->SetOwnerEntity(this);
    m_vecAbilities.AddToTail(CHandle<CBaseEntity>(HandleFromEntity(pItem)));
    if (!pItem->IsLegacyItem() || gpGlobals->m_nTickCount >= g_pDACGameRules->m_nCombatStartTick)
        pItem->OnItemEquipped();
}
