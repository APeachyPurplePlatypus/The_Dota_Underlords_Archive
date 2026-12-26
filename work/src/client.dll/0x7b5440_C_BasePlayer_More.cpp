// src: RTTI (.?AVC_BasePlayer@@ in client.dll) + str "local_player_team" (0xe6ae38)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BasePlayer straight-line virtual methods (5 RVAs):
//   OnTeamChanged (0x7dc3e0, 70 B), GetUseEntityIndex (0x7dfa30, 71 B),
//   PostRestorePlayer (0x7e0990, 76 B), UpdatePlayerMove (0x7b53a0, 82 B),
//   UpdateAllWeapons (0x7df0a0, 102 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

class IPlayerGameEventManager {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void* CreateEvent(const char* pszName, bool bForce, int* pCookie); // slot 6 (+0x30)
    virtual void v7();
    virtual bool FireEventClientSide(void* pEvent); // slot 8 (+0x40)
};
extern IPlayerGameEventManager* g_pPlayerGameEventManager; // src: client.dll:0x118d6a0

struct ConVarClientFloat {
    void* m_pVtable;
    void* m_pNext;
    int32_t m_bRegistered;
    int32_t m_nAlign14;
    const char* m_pszName;
    const char* m_pszHelpString;
    int64_t m_nFlags;
    void* m_pIConVarVtable;
    void* m_pParent;
    const char* m_pszDefaultValue;
    const char* m_pszString;
    int32_t m_StringLength;
    float m_fValue; // +0x54
};
static_assert(offsetof(ConVarClientFloat, m_fValue) == 0x54, "ConVarClientFloat::m_fValue offset");
extern ConVarClientFloat* g_pUseRangeVar; // src: client.dll:0x1163af8

// client.dll:0x7dc3e0 (70 B)
void C_BasePlayer::OnTeamChanged() {
    if (m_bIsLocalPlayer) {
        void* pEvent = g_pPlayerGameEventManager->CreateEvent("local_player_team", false, nullptr);
        if (pEvent) {
            g_pPlayerGameEventManager->FireEventClientSide(pEvent);
        }
    }
}

// client.dll:0x7dfa30 (71 B)
EntIndex_t C_BasePlayer::GetUseEntityIndex() {
    C_BaseEntity* pUse = FindUseEntity(g_pUseRangeVar->m_fValue, 0.0f, 0.0f, nullptr, false);
    return pUse->GetEntityIndex();
}

// client.dll:0x7e0990 (76 B)
bool C_BasePlayer::PostRestorePlayer() {
    if (this && IsPlayer() && m_bIsLocalPlayer) {
        OnLocalPlayerRestored();
        RefreshLocalPlayer();
    }
    BasePostRestore();
    return true;
}

// client.dll:0x7b53a0 (82 B)
void C_BasePlayer::UpdatePlayerMove(void* pArg) {
    if (m_MoveType != 0 && m_MoveType != 8 && m_MoveType != 10) {
        if (GetObserverMode() == 0 && IsAlive()) {
            RunPlayerMove(pArg);
        }
    }
}

// client.dll:0x7df0a0 (102 B)
void C_BasePlayer::UpdateAllWeapons() {
    for (int i = 0; i < m_hMyWeapons.m_Size; ++i) {
        if (GetWeapon(i)) {
            GetWeapon(i)->OnPlayerWeaponUpdate(this);
        }
    }
}
