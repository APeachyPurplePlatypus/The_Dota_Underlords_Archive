// src: RTTI .?AVC_CDACGameRules@@ (vtable client.dll:0xe41720, slot 62 = 0x69b460); str "game_state", "gc_status", "round_number".
#define SOURCE2_NO_GLOBAL_NEW
#include "dac_gamemessages.pb.h"
#include "gcsdk_gcmessages.pb.h"
#include "source2/tier1/kv3.h"
#include "source2/tier1/fmtstr.h"
#include "source2/client_cdac_gamerules.h"
#include "source2/client_dac_gcsystem.h"

float GetActiveTimerOffset(); // src: client.dll:0x69b8a0

// client.dll:0x69b460
void C_CDACGameRules::WriteGameStateInfo(KeyValues3* pKV) {
    pKV->SetMemberString(CKV3MemberName(0xf3c8d484, "game_state"), EGameState_Name(static_cast<EGameState>(m_nGameState)).c_str());
    pKV->SetMemberString(CKV3MemberName(0x3af67a93, "gc_status"),
                         GCConnectionStatus_Name(static_cast<GCConnectionStatus>(g_DACClientGCSystem.m_eConnectionStatus)).c_str());
    pKV->SetMemberInt(CKV3MemberName(0x672caeed, "round_number"), m_nRoundNumber);
    pKV->SetMemberInt(CKV3MemberName(0xcb91c116, "game_time"), static_cast<int>(GetActiveTimerOffset()));
    if (const IDacGCSharedObject* pLobby = g_DACClientGCSystem.m_pLobby) {
        pKV->SetMemberString(CKV3MemberName(0x32c81b7e, "lobbyid"), CFmtStr("%llu", pLobby->m_ulLobbyID));
        pKV->SetMemberString(CKV3MemberName(0x9c40ccf6, "matchid"), CFmtStr("%llu", pLobby->m_ulMatchID));
    }
}
