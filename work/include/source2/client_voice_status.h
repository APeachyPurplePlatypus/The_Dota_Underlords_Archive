#pragma once
// src: RTTI .?AVCVoiceStatus@@; str "CVoiceStatus::UpdateSpeakerStatus", "CVoiceStatus::HandleVoiceMaskMsg"; public Source SDK
//      game_shared/voice_status.h; client.dll:0x8ad5e0, 0x8adbb0; sizeof 0xe0 from the factory client.dll:0x8b03b0.
#include <stddef.h>
#include <stdint.h>

#include "client_countdown_timer.h"
#include "entity_common.h"
#include "gamemessage_hooks.h"
#include "tier1/bitvec.h"
#include "tier1/utlvector.h"

#define VOICE_MAX_PLAYERS 33 // the bound at client.dll:0x8ad70e
#define VOICE_MAX_PLAYERS_DW ((VOICE_MAX_PLAYERS / 32) + !!(VOICE_MAX_PLAYERS & 31))

enum { VOICE_STATUS_SLOTS = 4 }; // guess: name; the spacing of the three flag arrays

class CUserMessageVoiceMask;

// src: public Source SDK game_shared/voice_banmgr.h; str "MuteList", "voice_ban.dt" (client.dll:0x8ab7a0)
class CVoiceBanMgr {
public:
    struct BannedPlayer { // 16 bytes, from operator new at client.dll:0x8abb20
        uint64_t m_PlayerID; // the steam id
        int m_nFlags;        // key "flags"; bit 0 mutes the voice (client.dll:0x7fcc25)
    };

    BannedPlayer* InternalFindPlayerSlot(uint64_t playerID) const {
        for (int i = 0; i < m_BannedPlayers.Count(); ++i) {
            if (m_BannedPlayers[i]->m_PlayerID == playerID)
                return m_BannedPlayers[i];
        }
        return nullptr;
    }
    bool GetPlayerBan(uint64_t playerID) const {
        const BannedPlayer* pPlayer = InternalFindPlayerSlot(playerID);
        return pPlayer && (pPlayer->m_nFlags & 1);
    }

    CUtlVector<BannedPlayer*> m_BannedPlayers; // guess: name
};

class CVoiceStatus : public CAutoGameSystem {
public:
    void GameShutdown(const EventGameShutdown_t& msg) override; // slot 4 (+0x20): client.dll:0x8ad4a0

    virtual void InitVoiceStatus(); // slot 39 (+0x138): client.dll:0x74100 (empty), guess: name
    virtual void VidInit(); // slot 40 (+0x140): client.dll:0x74100 (empty), called at client.dll:0x81b92e; public Source SDK voice_status.h

    // entindex -1, -2 and -3 are the local player's talking, acknowledged and loopback states.
    void UpdateSpeakerStatus(int entindex, int iSsSlot, bool bTalking); // src: client.dll:0x8ad5e0
    void UpdateServerState(bool bForce);                                // src: client.dll:0x8ad760; public Source SDK voice_status.h
    void HandleVoiceMaskMsg(const CUserMessageVoiceMask& msg);          // src: client.dll:0x8adbb0

    int m_nServerStateTick;                             // +0x10 guess: name (4-byte field before m_LastUpdateServerState)
    float m_LastUpdateServerState;                      // +0x14 public Source SDK voice_status.h (read at client.dll:0x81b9b6)
    int m_bServerModEnable;                             // +0x18
    CBitVec<VOICE_MAX_PLAYERS> m_VoicePlayers;          // +0x1c who is currently talking
    CBitVec<VOICE_MAX_PLAYERS> m_AudiblePlayers;        // +0x24 who the server lets this client hear
    CBitVec<VOICE_MAX_PLAYERS> m_VoiceEnabledPlayers;   // +0x2c who has talked
    CBitVec<VOICE_MAX_PLAYERS> m_ServerBannedPlayers;   // +0x34
    // RULE-EXCEPTION: filler-member, 21 bytes no recorded function reads
    uint8_t m_Unknown3c[0x15];
    bool m_bTalking[VOICE_STATUS_SLOTS];                // +0x51
    bool m_bLoopbackTalking[VOICE_STATUS_SLOTS];        // +0x55 guess: name
    bool m_bServerAcked[VOICE_STATUS_SLOTS];            // +0x59
    CVoiceBanMgr m_BanMgr;                              // +0x60 src: client.dll:0x8ad131
    bool m_bBanMgrInitialized;                          // +0x78 src: client.dll:0x8ad0f2, 0x8ad13a
    CountdownTimer m_LoopbackTimer[VOICE_STATUS_SLOTS]; // +0x80 guess: name
    CAutoGameMessageHooks m_MessageHooks;               // +0xc0 guess: name
};
static_assert(offsetof(CVoiceStatus, m_VoiceEnabledPlayers) == 0x2c, "CVoiceStatus::m_VoiceEnabledPlayers");
static_assert(offsetof(CVoiceStatus, m_bTalking) == 0x51, "CVoiceStatus::m_bTalking");
static_assert(offsetof(CVoiceStatus, m_BanMgr) == 0x60, "CVoiceStatus::m_BanMgr");
static_assert(offsetof(CVoiceStatus, m_LoopbackTimer) == 0x80, "CVoiceStatus::m_LoopbackTimer");
static_assert(sizeof(CVoiceStatus) == 0xe0, "CVoiceStatus size");

extern CVoiceStatus* g_VoiceStatus; // src: client.dll:0x118f588; public Source SDK name
