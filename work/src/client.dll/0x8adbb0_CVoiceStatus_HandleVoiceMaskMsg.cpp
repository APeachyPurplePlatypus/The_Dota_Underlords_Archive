// src: str "CVoiceStatus::HandleVoiceMaskMsg\n", "    - m_AudiblePlayers[%d] = %u\n"; public Source SDK
//      game_shared/voice_status.cpp; field names from the shipped descriptor of usermessages.proto (CUserMessageVoiceMask).
#include "../../include/source2/client_voice_status.h"
#include "../../include/source2/client_engine_concommands.h"
#include "usermessages.pb.h"

// client.dll:0x8adbb0 (179 B)
void CVoiceStatus::HandleVoiceMaskMsg(const CUserMessageVoiceMask& msg)
{
    m_bServerModEnable = msg.mod_enable();

    for (unsigned int dw = 0; dw < VOICE_MAX_PLAYERS_DW; dw++) {
        m_AudiblePlayers.SetDWord(dw, msg.gamerules_masks(dw));
        m_ServerBannedPlayers.SetDWord(dw, msg.ban_masks(dw));

        if (g_cVoiceStatusDebug.GetInt()) {
            Msg("CVoiceStatus::HandleVoiceMaskMsg\n");
            Msg("    - m_AudiblePlayers[%d] = %u\n", dw, m_AudiblePlayers.GetDWord(dw));
            Msg("    - m_ServerBannedPlayers[%d] = %u\n", dw, m_ServerBannedPlayers.GetDWord(dw));
        }
    }
}
