// src: RTTI (.?AVCDACClientUI@@, .?AVCClientUI@@, .?AVCClientUIBase@@, .?AVIClientUI@@,
//      .?AVIRenderHandler@@ in client.dll)
//      str "-nopanorama", "panorama_ingame", "-dev", "TopLevelWindowClose",
//      "panorama/localization/dac_%language%.txt", "GAME"
// Reconstructed Source 2 CDACClientUI methods (5 functions / 15 RVAs in client.dll, +1,726 B):
//   CDACClientUI::Init (0x67a700, 761 B coalesced CHAININFO: 0x67a700 + 0x67a7e7 + 0x67a9e3),
//   CDACClientUI::Shutdown (0x67aa30, 154 B coalesced CHAININFO: 0x67aa30 + 0x67aa66 + 0x67aac4),
//   CDACClientUI::ActivateUI (0x67ae90, 389 B coalesced CHAININFO: 0x67ae90 + 0x67aec6 + 0x67aefc),
//   CDACClientUI::SetStateDisconnected (0x67b020, 187 B coalesced CHAININFO: 0x67b020 + 0x67b039 + 0x67b04c + 0x67b086 + 0x67b0d0),
//   CDACClientUI::DeactivateUI (0x67b1f0, 235 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_dac_ui.h"

// client.dll:0x67a700 (761 B coalesced CHAININFO: 0x67a700 + 0x67a7e7 + 0x67a9e3)
int32_t CDACClientUI::Init() {
    if (!CommandLine()->FindParm("-nopanorama")) {
        IDACPanoramaUIEngine* pEngine = g_pDACPanoramaUIClient->GetUIEngine();
        if (!pEngine) {
            return 0;
        }
        InitDACPanoramaEngine(pEngine);
    }

    void* pCtx = g_pDACInputStackSystem->PushInputContext("panorama_ingame", 13);
    IDACInputStackSystem* pInput = g_pDACInputStackSystem;
    m_pInputContext = pCtx;
    pInput->EnableInputContext(pCtx, true);
    g_pDACInputStackSystem->SetCursorVisible(m_pInputContext, false);
    g_pDACInputStackSystem->SetMouseCapture(m_pInputContext, nullptr);
    g_pDACInputStackSystem->SetIsCursorClipped(m_pInputContext, false);

    if (!g_pDACUIEngine) {
        return 0;
    }

    g_pDACLocalize->AddFile("panorama/localization/dac_%language%.txt", "GAME");
    g_pDACLocalize->AddFile("resource/localization/items_%language%.txt", "GAME");
    g_pDACLocalize->AddFile("resource/localization/dac_abilities_%language%.txt", "GAME");
    g_pDACLocalize->AddFile("resource/dac_common_%language%.txt", "GAME");
    g_pDACLocalize->AddFile("resource/gameui_%language%.txt", "GAME");

    if (g_pDACEngineAppId->GetAppID() == 0xfa122u) {
        g_pDACLocalize->AddFile("panorama/localization/dac_%language%_staging.txt", "GAME");
        g_pDACLocalize->AddFile("resource/localization/items_%language%_staging.txt", "GAME");
        g_pDACLocalize->AddFile("resource/localization/dac_abilities_%language%_staging.txt", "GAME");
        g_pDACLocalize->AddFile("resource/dac_common_%language%_staging.txt", "GAME");
        g_pDACLocalize->AddFile("resource/gameui_%language%_staging.txt", "GAME");
    }

    IDACPanoramaUIEngine* pEngine = g_pDACPanoramaUIClient->GetUIEngine();
    if (CommandLine()->HasParm("-dev")) {
        pEngine->AddSearchPath("{resources}", "panorama/", true, true);
    }

    CDACUIDelegate del;
    del.m_pObj = GetCloseDelegateTarget();
    del.m_pFn = &OnDACTopLevelWindowClose;
    uint16_t symClose = pEngine->FindEventSymbol("TopLevelWindowClose");
    pEngine->RegisterEventHandler(&symClose, &del);

    int32_t nWidth;
    int32_t nHeight;
    Plat_GetWindowClientSize(g_pDACWindowMgr->GetMainWindow(), &nWidth, &nHeight);

    GetDACUIHelperA()->Init();
    GetDACUIHelperB()->Init();
    if (g_pDACUISubSystem) {
        g_pDACUISubSystem->SetMode(2);
    }
    return 1;
}

// client.dll:0x67aa30 (154 B coalesced CHAININFO: 0x67aa30 + 0x67aa66 + 0x67aac4)
void CDACClientUI::Shutdown() {
    g_pDACRenderPipelineMgr->UnregisterRenderHandler(static_cast<IRenderHandler*>(this));
    if (g_pDACPanoramaUIClient) {
        IDACPanoramaUIEngine* pEngine = g_pDACPanoramaUIClient->GetUIEngine();
        if (pEngine) {
            CDACUIDelegate del;
            del.m_pObj = GetCloseDelegateTarget();
            del.m_pFn = &OnDACTopLevelWindowClose;
            uint16_t symClose = pEngine->FindEventSymbol("TopLevelWindowClose");
            pEngine->UnregisterEventHandler(&symClose, &del);
        }
    }
}

// client.dll:0x67b020 (187 B coalesced CHAININFO)
void CDACClientUI::SetStateDisconnected() {
    int32_t nOldState = m_nUIState;
    if (nOldState != 3) {
        m_nUIState = 3;
        for (int32_t i = 0; i < m_vecHandlers.m_Size; ++i) {
            m_vecHandlers.m_pMemory[i]->OnStateChanged(nOldState, 3);
        }
        if (g_pDACUIEngine && g_pDACUIEngine->BHasEventListeners(&g_SymDACUIStateChanged)) {
            IDACPanoramaUIEngine* pEngine = g_pDACUIEngine;
            pEngine->DispatchEvent(CreateDACUIStateChangedEvent(nullptr, nOldState, 3));
        }
    }
}

// client.dll:0x67ae90 (389 B coalesced CHAININFO: 0x67ae90 + 0x67aec6 + 0x67aefc)
void CDACClientUI::ActivateUI() {
    if (m_bFlag48 && m_bActive) {
        for (int32_t i = 0; i < m_vecHandlers.m_Size; ++i) {
            m_vecHandlers.m_pMemory[i]->OnActivate("", nullptr, false);
        }
        int32_t nOldState = m_nUIState;
        if (nOldState != 1) {
            m_nUIState = 1;
            for (int32_t i = 0; i < m_vecHandlers.m_Size; ++i) {
                m_vecHandlers.m_pMemory[i]->OnStateChanged(nOldState, 1);
            }
            if (g_pDACUIEngine && g_pDACUIEngine->BHasEventListeners(&g_SymDACUIStateChanged)) {
                IDACPanoramaUIEngine* pEngine = g_pDACUIEngine;
                pEngine->DispatchEvent(CreateDACUIStateChangedEvent(nullptr, nOldState, 1));
            }
        }
        m_bFlag48 = false;
    } else {
        int32_t nOldState = m_nUIState;
        if (nOldState != 3) {
            m_nUIState = 3;
            for (int32_t i = 0; i < m_vecHandlers.m_Size; ++i) {
                m_vecHandlers.m_pMemory[i]->OnStateChanged(nOldState, 3);
            }
            if (g_pDACUIEngine && g_pDACUIEngine->BHasEventListeners(&g_SymDACUIStateChanged)) {
                IDACPanoramaUIEngine* pEngine = g_pDACUIEngine;
                pEngine->DispatchEvent(CreateDACUIStateChangedEvent(nullptr, nOldState, 3));
            }
        }
        m_bFlag48 = false;
    }
}

// client.dll:0x67b1f0 (235 B)
void CDACClientUI::DeactivateUI() {
    m_bActive = false;
    for (int32_t i = 0; i < m_vecHandlers.m_Size; ++i) {
        m_vecHandlers.m_pMemory[i]->OnDeactivate();
    }
    SetUIState(2);
}
