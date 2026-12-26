// src: RTTI .?AVCSource2Client@@, vtable client.dll:0xe82b28 slot 32; str "GetHud called with NULL g_pHudGameSystem!" (hud.cpp:332)
//      public Source SDK game/client/hud.cpp CHud::VidInit, game/client/cdll_client_int.cpp HudReset
#include "../../include/source2/client_entities.h"
#include "../../include/source2/tier1/utlmemory.h"

class CHud {
public:
    void VidInit(); // src: client.dll:0x8b15c0 (asks each element for slot 6, then for the reset)
};
struct CHudGameSystem {
    void* m_pVTable;       // +0x00
    const char* m_pszName; // +0x08
    void* m_pNextSystem;   // +0x10
    CHud* m_pHuds[4];      // +0x18
};
extern CHudGameSystem* g_pHudGameSystem; // src: client.dll:0x118f5d0

enum { MAX_SPLITSCREEN_PLAYERS = 1 };

// The function itself is client.dll:0x8b14e0
static inline CHud& GetHud(int nSlot = -1) {
    if (!g_pHudGameSystem)
        UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\hud.cpp", 0x14c, "GetHud",
                  "GetHud called with NULL g_pHudGameSystem!");
    return *g_pHudGameSystem->m_pHuds[nSlot == -1 ? 0 : nSlot];
}

// client.dll:0x81bb10 (219 B)
void CSource2Client::HudReset() {
    for (int nSlot = 0; nSlot < MAX_SPLITSCREEN_PLAYERS; ++nSlot)
        GetHud().VidInit();
}
