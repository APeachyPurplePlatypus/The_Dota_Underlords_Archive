// src: RTTI (.?AVCDACInput@@, .?AVCClientInput@@, .?AVIInputHandler@@ in client.dll)
//      str "DACInput" @ 0xe36e60
//      imp steam_api64.dll!SteamInternal_ContextInit
// Reconstructed Source 2 CDACInput methods (client.dll, 3 RVAs / +788 B):
//   Init (0x64f040, 338 B),
//   Shutdown (0x64fb70, 298 B),
//   OnInputEvent (0x651250, 152 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_dac_input.h"

// client.dll:0x64f040 (338 B)
void CDACInput::Init() {
    CClientInput::Init();
    m_Sub428.Reset();
    g_pDacInputService->RegisterHandler("DACInput", 0x47e, static_cast<IInputHandler*>(this));
    if (DacSteamInput()) {
        DacSteamInput()->Init(true);
        for (int32_t i = 0; i < 10; ++i) {
            m_aActionHandles[i] = DacSteamInput()->GetActionSetHandle(m_aActionNames[i]);
        }
    } else {
        for (int32_t i = 0; i < 10; ++i) {
            m_aActionHandles[i] = 0;
        }
    }
    if (IDacInputUIEngine* pUI = g_pDacInputUIEngine) {
        CDacInputEventSlot slot;
        slot.m_pObject = DacInputGetPanelHandle(this);
        slot.m_pCallback = &g_DacInputEventHandlerFn;
        uint16_t sym = g_DacInputEventSym;
        pUI->RegisterEventHandler(&sym, &slot);
    }
}

// client.dll:0x64fb70 (298 B)
void CDACInput::Shutdown() {
    g_pDacInputService->UnregisterHandler(static_cast<IInputHandler*>(this));
    m_Sub428.Reset();
    if (IDacInputUIEngine* pUI = g_pDacInputUIEngine) {
        CDacInputEventSlot slot;
        slot.m_pObject = DacInputGetPanelHandle(this);
        slot.m_pCallback = &g_DacInputEventHandlerFn;
        uint16_t sym = g_DacInputEventSym;
        pUI->UnregisterEventHandler(&sym, &slot);
    }
    m_Sub148.Reset();
    delete[] m_pArr10;
    m_pArr10 = nullptr;
    delete[] m_pArr68;
    m_pArr68 = nullptr;
}

// client.dll:0x651250 (152 B)
int32_t CDACInput::OnInputEvent(const void* pEvent, int32_t nFlags) {
    if (g_bDacInputDirectMode) {
        return HandleDirectInput(pEvent, nFlags);
    }
    if (g_pDacInputRootHolder && g_pDacInputRootHolder->m_pPanel->GetRootPanel()->IsVisible()) {
        return HandleGameInput(pEvent, nFlags);
    }
    return 0;
}
