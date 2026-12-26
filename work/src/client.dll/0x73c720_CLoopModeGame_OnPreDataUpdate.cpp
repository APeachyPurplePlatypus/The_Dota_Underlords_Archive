// src: mac552 __PRETTY_FUNCTION__ "void CLoopModeGame::OnPreDataUpdate(const EventPreDataUpdate_t &)";
//      str "CLoopModeGame::OnPreDataUpdate", "C:\buildworker\dac_rel_win64\build\src\game\shared\loopmodegame.cpp" (line 0x65d),
//      "OnPreDataUpdate: missing ent %d"
// client.dll:0x73c720 (276 B). game code: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include "source2/loopmodegame.h"
#include "include/xp3_entity_index_lookup.h"

#define GAME_SHARED_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\"

// The entity must exist: the identity is looked up once for the check and again for the call (the compiler shares
// the work; the instance of a found identity is read without a second test, client.dll:0x73c772).
void CLoopModeGame::OnPreDataUpdate(const EventPreDataUpdate_t& msg) {
    CEntityIndex nEntityIndex = msg.m_nEntityIndex;
    CGameEntitySystem* pEntitySystem = g_pGameEntitySystem;
    if (!GetEntityIdentity(pEntitySystem, nEntityIndex)) {
        UTL_ERROR(GAME_SHARED_PATH "loopmodegame.cpp", 0x65d, __FUNCTION__, "OnPreDataUpdate: missing ent %d", msg.m_nEntityIndex);
    }
    C_BaseEntity* pEntity = reinterpret_cast<C_BaseEntity*>(GetEntityIdentity(pEntitySystem, nEntityIndex)->m_pInstance);
    pEntity->PreDataUpdate(msg.m_updateType);
}
