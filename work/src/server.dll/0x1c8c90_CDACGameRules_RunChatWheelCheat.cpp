// src: str "kill_all_bots", "kill_random_bot", "kill_self"; caller server.dll:0x1c9338 (a chat wheel message that carries a command)
#include "source2/server_dac_gamerules_w20.h"
#include "source2/engine_server_gc.h"
#include "source2/steamclientpublic.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*); // tier0.dll
extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // vstdlib.dll

// guess: name; only the slot that tells the Steam universe is known
class ISteamUniverseSource {
public:
    virtual void SuSlot0(); virtual void SuSlot1(); virtual void SuSlot2(); virtual void SuSlot3();
    virtual void SuSlot4(); virtual void SuSlot5(); virtual void SuSlot6(); virtual void SuSlot7();
    virtual void SuSlot8(); virtual void SuSlot9(); virtual void SuSlot10(); virtual void SuSlot11();
    virtual void SuSlot12(); virtual void SuSlot13(); virtual void SuSlot14(); virtual void SuSlot15();
    virtual void SuSlot16();
    virtual EUniverse GetSteamUniverse(); // slot 17 (+0x88)
};
extern ISteamUniverseSource* g_pSteamUniverseSource; // server.dll:0x1254578

// guess: names
enum {
    k_unAppIDServerA = 0xfa122,
    k_unAppIDServerB = 0xfa136,
};

// server.dll:0x1c8c90 (1,076 B)
void CDACGameRules::RunChatWheelCheat(uint32_t unAccountID, const char* pszCommand) {
    if (g_pEngineServerGC->GetAppID() != k_unAppIDServerB && g_pEngineServerGC->GetAppID() != k_unAppIDServerA
        && g_pSteamUniverseSource->GetSteamUniverse() == k_EUniversePublic)
        return;

    if (V_stricmp_fast(pszCommand, "kill_all_bots") == 0) {
        for (CDACPlayerState* pPlayer : m_vecPlayerStates) {
            if (!pPlayer->m_bHumanPlayer && pPlayer->m_pHealth->m_nHealth > 0) {
                CDACPlayerState* pVictim = GetPlayerStateForModify(pPlayer->m_unPlayerSlot);
                if (pVictim)
                    pVictim->TakeDamage(pVictim->m_pHealth->m_nHealth, 0);
            }
        }
    } else if (V_stricmp_fast(pszCommand, "kill_random_bot") == 0) {
        CUtlVector<PlayerSlot_t> vecBots;
        for (CDACPlayerState* pPlayer : m_vecPlayerStates) {
            if (!pPlayer->m_bHumanPlayer && pPlayer->m_pHealth->m_nHealth > 0)
                vecBots.AddToTail(pPlayer->m_unPlayerSlot);
        }
        if (vecBots.Count() != 0) {
            CDACPlayerState* pVictim = GetPlayerStateForModify(vecBots[RandomInt(0, vecBots.Count() - 1)]);
            if (pVictim)
                pVictim->TakeDamage(pVictim->m_pHealth->m_nHealth, 0);
        }
    } else if (V_stricmp_fast(pszCommand, "kill_self") == 0) {
        for (CDACPlayerState* pPlayer : m_vecPlayerStates) {
            if (pPlayer->m_unAccountID == unAccountID) {
                if (pPlayer->m_pHealth->m_nHealth > 0) {
                    CDACPlayerState* pVictim = GetPlayerStateForModify(pPlayer->m_unPlayerSlot);
                    if (pVictim)
                        pVictim->TakeDamage(pVictim->m_pHealth->m_nHealth, 0);
                }
                return;
            }
        }
    }
}
