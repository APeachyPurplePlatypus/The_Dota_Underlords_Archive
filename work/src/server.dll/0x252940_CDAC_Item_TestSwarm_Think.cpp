// src: RTTI (.?AVCDAC_Item_TestSwarm@@ in server.dll), schema CDAC_Item_TestSwarm (0x598),
//      disasm server.dll:0x252940 (707 B, chained unwind chunks 0x252940..0x252c03);
//      globals gpGlobals (0x125e630), g_pDACGameRules (0x12b5fc0), g_pGameEntitySystem (0x12538a0), g_DACActiveNPCs (0x1274078);
//      callees 0x3a5850 (DAC_BaseEntity_SetThink), 0x0c3650 (CUtlVector<CDAC_NPC*>::InsertMultipleBefore), 0x252c10 (SpawnSwarmUnit).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include <stddef.h>
#include <stdint.h>

#include "source2/dac_item_dtors.h"
#include "source2/server_abilities.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/dac_unit_runtime.h"
#include "source2/server_dac_ability_cast.h"
#include "include/dac_unit_search.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

// src: RTTI server.dll vtable 0xc99920
template class CSchemaUtlVectorManipulator<CUtlVector<CDAC_NPC*>, CDAC_NPC*>;

class CDAC_Item_TestSwarm : public CDAC_Item {
public:
    void Think();          // src: guess - server.dll:0x252940 (707 B)
    void SpawnSwarmUnit(); // src: guess - server.dll:0x252c10 (797 B)

    int32_t m_nUnitID;                 // +0x578 (schema)
    bool m_bHasStarted;                // +0x57c (schema)
    CUtlVector<int32_t> m_vecSwarmCount; // +0x580 (src: str "swarm_count")
};
static_assert(offsetof(CDAC_Item_TestSwarm, m_nUnitID) == 0x578, "CDAC_Item_TestSwarm::m_nUnitID");
static_assert(offsetof(CDAC_Item_TestSwarm, m_bHasStarted) == 0x57c, "CDAC_Item_TestSwarm::m_bHasStarted");
static_assert(offsetof(CDAC_Item_TestSwarm, m_vecSwarmCount) == 0x580, "CDAC_Item_TestSwarm::m_vecSwarmCount");
static_assert(sizeof(CDAC_Item_TestSwarm) == 0x598, "CDAC_Item_TestSwarm size");

void CDAC_Item_TestSwarm::Think() {
    if (m_pfnThink) {
        (this->*m_pfnThink)();
    }

    float flCurTime;
    if (!gpGlobals) {
        flCurTime = 0.0f;
    } else {
        flCurTime = gpGlobals->GetCurTime();
    }
    DAC_BaseEntity_SetThink(this, &DAC_Ability_ThinkCallback, flCurTime, 0xa8d44694u, nullptr);

    if (gpGlobals->m_nTickCount >= g_pDACGameRules->m_nCombatStartTick) {
        OnCombatThink();
    }

    CDACGameRules* pGameRules = g_pDACGameRules;
    if (!m_bHasStarted) {
        CDAC_NPC* pOwner = ToDACNPC(GetOwnerEntity());
        if (pOwner->m_pUnitData->m_eActivity == k_EDACUnitActivity_None) {
            return;
        }
        m_bHasStarted = true;
    }

    if (pGameRules->m_bSuppressZombieCleanup || pGameRules->m_bSuppressAttacks) {
        return;
    }

    int nSwarmCount = 0;
    {
        CUtlVector<CDAC_NPC*> vecUnits;
        vecUnits = g_DACActiveNPCs;
        for (CDAC_NPC* pUnit : vecUnits) {
            if (pUnit->m_iTeamNum == m_iTeamNum && pUnit->m_nUnitID == m_nUnitID && pUnit->IsAlive()) {
                ++nSwarmCount;
            }
        }
    }

    if (nSwarmCount < GetLevelSpecialValue(m_vecSwarmCount, m_iLevel)) {
        SpawnSwarmUnit();
    }
}
