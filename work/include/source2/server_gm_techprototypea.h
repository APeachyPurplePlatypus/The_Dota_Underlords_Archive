#pragma once
// src: RTTI CDAC_GM_TechPrototypeA; schema CDAC_GM_TechPrototypeA (0x58, base CDACGameMode: m_nRoundsRemaining +0x10,
//      m_unHumanPlayerSlot +0x14, m_pHumanPlayer +0x18, m_unEnemyPlayerSlot +0x20, m_pEnemyBot +0x28, m_pEnemyPlayer +0x30).
// The player slots are one-byte PlayerSlot_t values (the shipped save reads one byte; schema spans include padding).
#include "server_gamemodes.h"

class CDAC_GM_TechPrototypeA : public CDACGameMode {
public:
    bool StartNewGame(const CUtlVector<CDACPlayerState*>& vecPlayerStates) override; // server.dll:0x21a5d0 (768 B), slot 27
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // src: server.dll:0x21b770 guess: name

    int32_t m_nRoundsRemaining;       // +0x10, src: schema
    uint8_t m_unHumanPlayerSlot;      // +0x14, src: schema
    CDACPlayerState* m_pHumanPlayer;  // +0x18, src: schema
    uint8_t m_unEnemyPlayerSlot;      // +0x20, src: schema
    IDACPlayerBot* m_pEnemyBot;       // +0x28, src: schema
    CDACPlayerState* m_pEnemyPlayer;  // +0x30, src: schema
};
static_assert(offsetof(CDAC_GM_TechPrototypeA, m_unHumanPlayerSlot) == 0x14, "m_unHumanPlayerSlot");
static_assert(offsetof(CDAC_GM_TechPrototypeA, m_unEnemyPlayerSlot) == 0x20, "m_unEnemyPlayerSlot");
static_assert(offsetof(CDAC_GM_TechPrototypeA, m_pEnemyPlayer) == 0x30, "m_pEnemyPlayer");
