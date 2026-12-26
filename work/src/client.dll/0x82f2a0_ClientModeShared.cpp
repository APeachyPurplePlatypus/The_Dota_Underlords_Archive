// src: RTTI (.?AVClientModeShared@@ in client.dll;
//      str "game_newmap" @ 0xd64378, str "mapname" @ 0xe80e18, str "transition" @ 0xe6c768)
// Reconstructed Source 2 ClientModeShared straight-line methods (4 RVAs in client.dll):
//   KeyInput (0x82f2a0, 128 B), OverrideViewPre (0x82f790, 140 B),
//   OverrideViewPost (0x82f820, 140 B), LevelInit (0x830170, 139 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/clientmode_shared.h"
#include "../../include/source2/gameeventlistener.h"

class IClientModeEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual bool IsTransitioning(); // slot 6 (+0x30)
};
extern IClientModeEngine* g_pClientModeEngine; // src: client.dll:0x118dae0

// client.dll:0x82f2a0 (128 B)
bool ClientModeShared::KeyInput(void* pA, void* pB, void* pC) {
    C_LocalPlayerDispatch* pPlayer = GetActiveLocalPlayer();
    if (!pPlayer) {
        return true;
    }
    return pPlayer->HandleInput(pA, pB, pC);
}

// client.dll:0x82f790 (140 B)
void ClientModeShared::OverrideViewPre(void* pA, void* pB) {
    C_LocalPlayerDispatch* pPlayer = GetActiveLocalPlayer();
    if (!pPlayer) {
        return;
    }
    pPlayer->OnViewPre(pA, pB);
    IClientModeWeapon* pWeapon = pPlayer->GetActiveWeapon();
    if (pWeapon) {
        pWeapon->OnViewPre(pA, pB);
    }
}

// client.dll:0x82f820 (140 B)
void ClientModeShared::OverrideViewPost(void* pA, void* pB) {
    C_LocalPlayerDispatch* pPlayer = GetActiveLocalPlayer();
    if (!pPlayer) {
        return;
    }
    pPlayer->OnViewPost(pA, pB);
    IClientModeWeapon* pWeapon = pPlayer->GetActiveWeapon();
    if (pWeapon) {
        pWeapon->OnViewPost(pA, pB);
    }
}

// client.dll:0x830170 (139 B)
void ClientModeShared::LevelInit(const char* pszNewMap) {
    OnLevelInitInternal();
    IGameEvent* pEvent = g_pGameEventManager2->CreateEvent("game_newmap", false, nullptr);
    if (pEvent) {
        pEvent->SetString("mapname", pszNewMap);
        pEvent->SetBool("transition", g_pClientModeEngine->IsTransitioning());
        g_pGameEventManager2->FireEventClientSide(pEvent);
    }
}
