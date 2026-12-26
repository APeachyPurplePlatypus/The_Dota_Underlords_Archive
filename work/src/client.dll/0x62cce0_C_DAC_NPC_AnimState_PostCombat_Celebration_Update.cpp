// src: RTTI .?AVC_DAC_NPC_AnimState_PostCombat_Celebration@@, client.dll:0x62cce0
#define CLIENT_DLL
#include "dac_gamemessages.pb.h"
#include "source2/client_dac_npc_animstate.h"
#include "source2/dac_client_player_states.h"
#include "source2/dac_definitions.h"
#include "source2/tier0_memalloc.h"

// src: schema GameActivity_t
static const int ACT_DOTA_VICTORY = 1591;
static const int ACT_DOTA_IDLE = 1500;

// src: guess - client combat playback. The clock uses these times in client.dll:0x69e097..0x69e101.
struct DACCombatPlayback {
    uint64_t m_nUnk00, m_nUnk08, m_nUnk10;
    int32_t m_nUnk18;
    float m_flStartTime;
    int32_t m_nUnk20;
    float m_flStartOffset;
    uint64_t m_nUnk28;
    bool m_bFinished;
    bool m_bUnk31;
    float m_flPausedTime;
};
static_assert(offsetof(DACCombatPlayback, m_bFinished) == 0x30, "Playback flag");

extern DACCombatPlayback* g_pCombatPlayback; // src: client.dll:0x115a7e8
extern PlayerSlot_t g_ViewedPlayerSlot;      // src: client.dll:0x115a7d8
extern PlayerSlot_t g_LocalPlayerSlot;     // src: client.dll:0x115a7d9

// src: guess - transition away from the victory animation once the unit can leave the board.
C_DAC_NPC_AnimState* C_DAC_NPC_AnimState_PostCombat_Celebration::Update() {
    if (m_pNPC->m_nState != DAC_NPC_STATE_TELEPORT_OUT)
        return nullptr;
    if (ReadClientCurTime() - m_flStartTime > 3.0f && !m_pNPC->m_bIsSummoned &&
        !m_pNPC->m_pUnitDef->m_bNeutralCreep && !m_pNPC->IsUnderlord() && m_bCelebrating) {
        const uint8_t owner = m_pNPC->m_unOwnerPlayerSlot[0];
        PlayerSlot_t unitBoard = g_ViewedPlayerSlot;
        {
            PlayerSlot_t key = unitBoard;
            int i = g_mapDACPublicPlayerStates.Find(key);
            const CMsgPublicPlayerState* player = i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
            const CMsgMatchState* match = g_DACClientSimulation.m_pMatchState;
            ERoundState round = ERoundState_Preparing;
            if (match)
                round = match->round_state();
            bool playing = g_pCombatPlayback && !g_pCombatPlayback->m_bFinished;
            bool away = player && player->combat_type() == 3;
            if (round == ERoundState_Combat && playing && away)
                unitBoard.m_nSlot = static_cast<uint8_t>(player->opponent_player_slot());
        }

        const PlayerSlot_t local = g_LocalPlayerSlot;
        PlayerSlot_t localBoard = g_ViewedPlayerSlot;
        {
            PlayerSlot_t key = localBoard;
            int i = g_mapDACPublicPlayerStates.Find(key);
            const CMsgPublicPlayerState* player = i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
            const CMsgMatchState* match = g_DACClientSimulation.m_pMatchState;
            ERoundState round = ERoundState_Preparing;
            if (match)
                round = match->round_state();
            bool playing = g_pCombatPlayback && !g_pCombatPlayback->m_bFinished;
            bool away = player && player->combat_type() == 3;
            if (round == ERoundState_Combat && playing && away)
                localBoard.m_nSlot = static_cast<uint8_t>(player->opponent_player_slot());
        }
        if (m_pNPC->IsAlive() && (localBoard == local || owner != unitBoard.m_nSlot))
            return new C_DAC_NPC_AnimState_TeleportOut(m_pNPC);
    }
    if (m_bCelebrating && GetAnimationController()->IsSequenceFinished()) {
        HSequence sequence = {-1};
        if (!m_pNPC->m_bIsOnBench) {
            HSequence victory = m_pNPC->SelectActivity(ACT_DOTA_VICTORY);
            sequence = victory;
        }
        if (sequence.m_Value == -1) {
            HSequence idle = m_pNPC->SelectActivity(ACT_DOTA_IDLE);
            sequence = idle;
        }
        PlaySequence(sequence);
    }
    return this;
}
