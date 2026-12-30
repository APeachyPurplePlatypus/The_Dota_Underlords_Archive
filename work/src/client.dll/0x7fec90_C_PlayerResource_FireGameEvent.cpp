// game/client/c_playerresource.cpp (client build)
// src: RTTI (.?AVC_PlayerResource@@ vtable client.dll:0xe7b260,
//            +0x4d8 IGameResources 0xe7b970, +0x4e0 CGameEventListener 0xe7b958 slot 1 = 0x7fec90);
//      str ("C_PlayerResource::UpdatePlayer", "UpdatePlayerName with bogus slot %d\n",
//           "C:\buildworker\dac_rel_win64\build\src\game\client\c_playerresource.cpp",
//           "index", "name", "bot", "unconnected");
//      public Source 2 game/client/c_playerresource.cpp.
// client.dll:0x7fec90 (434 B, 4 chunks)

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast
extern CEntitySystem* g_pEntitySystem;                                               // src: client.dll:0x111b040

void C_PlayerResource::UpdatePlayer(int slot, IGameEvent* event) {
    if (slot < 1 || slot > 33) {
        UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_playerresource.cpp",
                  0x98, "C_PlayerResource::UpdatePlayer",
                  "UpdatePlayerName with bogus slot %d\n", slot);
    }

    const char* pszName = "unconnected";
    if (IsConnected(slot)) {
        pszName = event->GetString("name", pszName);
    }

    bool bIsFakePlayer = event->GetBool("bot", false);
    if (!m_szName[slot].m_pString || V_stricmp_fast(m_szName[slot].m_pString, pszName) != 0) {
        CUtlSymbolLarge sym = g_pEntitySystem->AllocPooledString(pszName);
        m_szName[slot] = sym;
    }
    m_bIsFakePlayer[slot] = bIsFakePlayer;
}

void C_PlayerResource::FireGameEvent(IGameEvent* event) {
    if (event->GetID() == m_nEventPlayerInfo) {
        UpdatePlayer(event->GetInt("index", -1) + 1, event);
    }
}
