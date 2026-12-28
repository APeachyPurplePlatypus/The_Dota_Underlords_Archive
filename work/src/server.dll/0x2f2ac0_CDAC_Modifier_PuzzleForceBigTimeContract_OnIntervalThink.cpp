// src: RTTI CDAC_Modifier_PuzzleForceBigTimeContract (vtable slot 67 = 0x2f2ac0, 602 B;
//      declared in work/include/source2/server_dac_modifier_lifecycle.h);
//      str "modifier_ogre", "modifier_megabloodbound";
//      global g_DACActiveNPCs (server.dll:0x1274078);
//      calls CDAC_Modifier::GetParent (0x2a4660), CDAC_ModifierManager::FindModifierByName (0x298c50).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/dac_unit_search.h"
#include "source2/server_dac_underlord_thinker.h"
#include "source2/server_dac_modifier_lifecycle.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

// server.dll:0x2f2ac0 (602 B)
void CDAC_Modifier_PuzzleForceBigTimeContract::OnIntervalThink()
{
    {
        CUtlVector<CDAC_NPC*> vecUnits;
        vecUnits = g_DACActiveNPCs;
        for (CDAC_NPC* pUnit : vecUnits) {
            if (!pUnit->IsAlive())
                continue;
            if (pUnit->m_iTeamNum != GetParent()->m_iTeamNum)
                continue;
            if (!pUnit->m_pModifierManager->FindModifierByName("modifier_ogre", nullptr)
                && !pUnit->m_pModifierManager->FindModifierByName("modifier_megabloodbound", nullptr))
                continue;
            if (pUnit->m_bIsPlaceableItem)
                continue;
            if (pUnit == GetParent())
                continue;
            CDAC_Modifier* pOgre = pUnit->m_pModifierManager->FindModifierByName("modifier_ogre", nullptr);
            if (pOgre && pOgre->GetStackCount() > 0) {
                pOgre->SetStackCount(0);
            }
        }
    }

    CDAC_Modifier* pOgre = GetModifierParent(this)->m_pModifierManager->FindModifierByName("modifier_ogre", nullptr);
    if (pOgre && pOgre->GetStackCount() != m_nOgreStacks) {
        pOgre->SetStackCount(m_nOgreStacks);
    }
}
