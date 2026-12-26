// src: RTTI .?AVCDAC_Modifier_HypeBreaker@@ (server.dll vtable 0xd5cba0, called by OnIntervalThink 0x2531a0);
//      globals g_DACActiveNPCs (0x1274078), g_pEntityList (0x1298900), g_pDACGameRules (0x12b5fc0), g_pDACGameManager (0x1253d90);
//      callee 0x0c3650 (CUtlVector<CDAC_NPC*>::InsertMultipleBefore).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include "include/dac_unit_search.h"
#include "include/gm1_dac_unit_def.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

class CDAC_Modifier_HypeBreaker : public CDAC_Modifier {
public:
    bool CanAttackEnemyUnderlord(); // src: guess - server.dll:0x2535f0 (479 B) checks whether parent can attack alive enemy underlord

    int32_t m_nHypeBurn;            // +0x840 str "hype_burn"
    bool m_bCanBurnHype;            // +0x844 guess: name; refreshed by OnIntervalThink (0x2531a0)
};
static_assert(offsetof(CDAC_Modifier_HypeBreaker, m_bCanBurnHype) == 0x844, "m_bCanBurnHype offset");

// server.dll:0x2535f0 (479 B)
// src: guess - find alive enemy underlord in g_DACActiveNPCs and check parent->CanAttackTarget(pTarget, 2)
bool CDAC_Modifier_HypeBreaker::CanAttackEnemyUnderlord()
{
    CDAC_NPC* pParent = GetModifierParent(this);
    CDAC_NPC* pTarget = nullptr;
    {
        CUtlVector<CDAC_NPC*> vecUnits;
        vecUnits = g_DACActiveNPCs;
        for (CDAC_NPC* pUnit : vecUnits) {
            if (!pParent->InSameTeam(pUnit)) {
                const DACUnitDef* pUnitDef = GetUnitDef(pUnit);
                if (pUnitDef && pUnitDef->m_bIsUnderlord && pUnit->IsAlive()) {
                    pTarget = pUnit;
                    break;
                }
            }
        }
    }

    if (pTarget)
        return pParent->CanAttackTarget(pTarget, 2);
    return false;
}
