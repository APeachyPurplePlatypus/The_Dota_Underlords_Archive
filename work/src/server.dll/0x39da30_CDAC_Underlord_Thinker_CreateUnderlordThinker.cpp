// src: str "CDAC_Underlord_Thinker::CreateUnderlordThinker", "pThinker", "teamnumber"
#include "source2/server_dac_underlord_thinker.h"
#include "include/dac_entity_spawner.h"

// server.dll:0x39da30 (646 B)
CDAC_Underlord_Thinker* CDAC_Underlord_Thinker::CreateUnderlordThinker(int nTeam)
{
    CEntitySpawner<CDAC_Underlord_Thinker> spawner;
    static_cast<CEntityKeyValuesGameSetters*>(spawner.m_pEntityKeyValues)->SetScalarValue<int32_t, 5>(MakeStringToken("teamnumber"), nTeam);
    spawner.m_nForcedEntityIndex = AllocateCombatS2EntityIndex();
    CDAC_Underlord_Thinker* pThinker = static_cast<CDAC_Underlord_Thinker*>(EntityFromHandle(reinterpret_cast<const CBaseHandle&>(spawner.Spawn())));
    AssertAt(pThinker, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\dac\\dac_underlord_thinker.cpp", 33);
    return pThinker;
}
