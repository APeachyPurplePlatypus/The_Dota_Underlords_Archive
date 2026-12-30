#pragma once
// The controller of the party and match requests of the client.
// src: str "CDAC_PlayController::CDAC_PlayController()" (client.dll:0xd20f08), logged by the constructor that is expanded in the
//      accessor client.dll:0x0f8230 (function-local static at client.dll:0x1194230). guess: member names
#include <stddef.h>
#include <stdint.h>
#include "tier1/utlvector.h"

class DACLobbyID_t;

class CDAC_PlayController {
public:
    CDAC_PlayController();
    static void LoginToSteamCallback(int result); // src: client.dll:0x0fbc90
    void YieldingAbandonLobby(DACLobbyID_t lobbyID); // src: client.dll:0x0f9eb0, str "#DAC_PlayGame_AbandonLobbyTitle"; guess: name

    int32_t m_eMatchMode; // +0x00 zeroed by the constructor (EDACMatchMode, compared with the field match_mode at client.dll:0x17c6cd)
    int32_t m_eGameMode;  // +0x04 1 in the constructor (EDACGameMode, compared with the field game_mode at client.dll:0x17c6c7)
    int32_t m_nUnk08; // +0x08 0 in the constructor
#ifdef PROTOBUF_dac_5fgcmessages_5fcommon_2eproto__INCLUDED
    CMsgGameModeSettings m_GameModeSettings; // +0x10
#else
    uint64_t m_aGameModeSettings[5]; // +0x10 CMsgGameModeSettings
#endif
    bool m_bSteamAuthRequired; // +0x38 guess: authentication state
    bool m_bSteamTwoFactorRequired;
    bool m_bSteamLoginPending;
    bool m_bSteamLoginFailed;
    int32_t m_nSteamContextId;
    bool m_bUnk40;                             // +0x40 not read yet
    int32_t m_nUnk44;                          // +0x44 not read yet
    int32_t m_nUnk48;                          // +0x48 not read yet
    uint32_t m_unSpectateAccountID;            // +0x4c (client.dll:0x17e35e)
    CUtlVector<uint32_t> m_vecInvitedAccounts; // +0x50 emptied by every leave and join; the invite job adds to it (client.dll:0x0ffbc0 removes)
};
static_assert(offsetof(CDAC_PlayController, m_unSpectateAccountID) == 0x4c, "CDAC_PlayController::m_unSpectateAccountID");
static_assert(offsetof(CDAC_PlayController, m_vecInvitedAccounts) == 0x50, "CDAC_PlayController::m_vecInvitedAccounts");

extern int g_nLogChannelPlayController; // src: client.dll:0x1145148
CDAC_PlayController* DACPlayController(); // src: client.dll:0x0f8230; guess: name

// Each sends one request, waits in a job for the answer and returns an error token (null or empty on success). guess: names
const char* YieldingKickPlayer(uint64_t ulPartyID, uint32_t unAccountID);   // src: client.dll:0x0fdf20
const char* YieldingCancelInvite(uint64_t ulPartyID, uint32_t unAccountID); // src: client.dll:0x0fe2f0
const char* YieldingInviteUser(uint64_t ulPartyID, uint32_t unAccountID);   // src: client.dll:0x0fe6c0
const char* YieldingSetPartyRole(uint64_t ulPartyID, int32_t nRole);        // src: client.dll:0x0fd800
const char* YieldingSetPartyTeam(uint64_t ulPartyID, uint32_t unTeam);      // src: client.dll:0x0fd440
const char* YieldingSetPartyReady(uint64_t ulPartyID, bool bReady, bool bUnk); // src: client.dll:0x0fd070
const char* YieldingJoinPartyViaCode(const char* pszPartyCode);             // src: client.dll:0x0fc6c0
const char* YieldingLeaveParty(uint64_t ulPartyID);                         // src: client.dll:0x0fdbc0
const char* YieldingRejectPartyInvite(uint64_t ulPartyID);                  // src: client.dll:0x0feac0
const char* YieldingJoinParty(uint64_t ulPartyID);                          // src: client.dll:0x0fcb90
const char* YieldingSpectateUser(uint32_t unAccountID);                     // src: client.dll:0x0fee90

// guess: names. The controller is not read in either; the callers fetch it all the same (client.dll:0x17cc20, 0x1b4a70).
void YieldingLeaveLobby();       // src: client.dll:0x0f9140, asks "#DAC_DBPlay_AbandonConfirm"
void YieldingRequestFriendCode(); // src: client.dll:0x0fa380

class CDACParty;
extern CDACParty* g_pDACParty; // src: client.dll:0x11574b8; guess: name, as in client_dac_party.h
