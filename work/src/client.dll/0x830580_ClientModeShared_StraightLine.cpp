// src: RTTI (.?AVClientModeShared@@ in client.dll) + str "map_shutdown" (0xe80e20)
// Reconstructed Source 2 ClientModeShared straight-line virtual methods:
//   GetSplitScreenSlotInt (0x830580, 25 B), OnEventGetSlotThunk (0x830310, 28 B),
//   UpdateViewportSize (0x82ee90, 40 B), LevelShutdown (0x830200, 71 B),
//   CheckScreenSizeChanged (0x8302a0, 90 B), DispatchToLocalPlayer (0x82f240, 94 B),
//   Update (0x82f920, 186 B),
//   ShouldDrawEntity (0x82f8b0, 108 B), KeyInput (0x830100, 108 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/clientmode_shared.h"
#include "../../include/source2/tier1/convar.h"

class IEngineClientLite {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045();
    virtual void GetScreenSize(int32_t* pWidth, int32_t* pHeight); // slot 46 (+0x170)
    virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual EntIndex_t GetLocalPlayer(int nSlot); // slot 116 (+0x3a0)
};
extern IEngineClientLite* g_pEngineClient; // src: client.dll:0x118e828

class IGameEventManagerClient {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void* CreateEvent(const char* pszName, bool bForce, int* pCookie); // slot 6 (+0x30)
    virtual void v7();
    virtual bool FireEventClientSide(void* pEvent); // slot 8 (+0x40)
};
extern IGameEventManagerClient* g_pGameEventManager; // src: client.dll:0x118d6a0

extern ConVar cl_drawhud; // src: client.dll:0x116f920 (str "cl_drawhud")

#include "../../include/source2/client_font_set.h"

// Client game system whose slot 6 runs every client mode update.
class IClientModeFrameSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void Update(); // slot 6 (+0x30) guess: name
};
extern IClientModeFrameSystem g_ClientModeFrameSystem; // src: client.dll:0x10bd940

// client.dll:0x830580 (25 B)
int ClientModeShared::GetSplitScreenSlotInt() {
    return GetSplitScreenPlayerSlot().m_nValue;
}

// client.dll:0x830310 (28 B — IGameEventListener2 secondary base thunk at +0x08 -> this-8)
void ClientModeShared::OnEventSplitScreenSlot() {
    GetSplitScreenPlayerSlot();
}

// client.dll:0x82ee90 (40 B)
void ClientModeShared::UpdateViewportSize() {
    g_pEngineClient->GetScreenSize(&m_nViewportWidth, &m_nViewportHeight);
    ClearKeyValuesCache();
}

// client.dll:0x830200 (71 B)
void ClientModeShared::LevelShutdown() {
    void* pEvent = g_pGameEventManager->CreateEvent("map_shutdown", false, nullptr);
    if (pEvent) {
        g_pGameEventManager->FireEventClientSide(pEvent);
    }
    m_pViewport = nullptr;
}

// client.dll:0x8302a0 (90 B)
void ClientModeShared::CheckScreenSizeChanged(bool bForce) {
    int32_t nWidth;
    int32_t nHeight;
    g_pEngineClient->GetScreenSize(&nWidth, &nHeight);
    if (nWidth != m_nViewportWidth || nHeight != m_nViewportHeight || bForce) {
        OnScreenSizeChanged(0);
    }
}

// client.dll:0x82f920 (186 B, vtable slot 52)
void ClientModeShared::Update() {
    if (m_bInGame != cl_drawhud.GetBool()) {
        m_bInGame = cl_drawhud.GetBool();
    }
    if (m_bInGame) {
        int32_t nWidth;
        int32_t nHeight;
        g_pEngineClient->GetScreenSize(&nWidth, &nHeight);
        if (nWidth != m_nViewportWidth || nHeight != m_nViewportHeight) {
            for (int i = 0; i < g_ClientFontSets.Count(); ++i) {
                g_ClientFontSets[i]->ReloadFontGlyphs();
            }
            CheckScreenSizeChanged(false);
        }
    }
    IClientModeFrameSystem* pFrameSystem = &g_ClientModeFrameSystem;
    pFrameSystem->Update();
}

// client.dll:0x82f240 (94 B)
void ClientModeShared::DispatchToLocalPlayer(void* pArg1, void* pArg2) {
    SplitScreenSlot_t slot = GetSplitScreenPlayerSlot();
    C_LocalPlayerDispatch* pPlayer = (slot.m_nValue == -1) ? g_pLocalPlayers[0] : g_pLocalPlayers[slot.m_nValue];
    if (pPlayer) {
        pPlayer->OnClientModeEvent(pArg1, pArg2);
    }
}

// client.dll:0x82f8b0 (108 B)
bool ClientModeShared::ShouldDrawEntity(C_DrawableEntity* pEnt) {
    for (int i = 0; i < 1; ++i) {
        int32_t nEntIdx;
        pEnt->QueryEntityIndex(&nEntIdx);
        if (nEntIdx == g_pEngineClient->GetLocalPlayer(i).m_nValue) {
            if (!pEnt->ShouldDrawLocalPlayer()) {
                return false;
            }
            return true;
        }
    }
    return true;
}

// client.dll:0x830100 (108 B)
int ClientModeShared::KeyInput(int nDown, int nKeyNum, const char* pszBinding) {
    SplitScreenSlot_t slot = GetSplitScreenPlayerSlot();
    if (m_pViewport) {
        if (!m_pViewport->KeyInput(slot.m_nValue, nDown, nKeyNum, pszBinding)) {
            return 0;
        }
    }
    return 1;
}
