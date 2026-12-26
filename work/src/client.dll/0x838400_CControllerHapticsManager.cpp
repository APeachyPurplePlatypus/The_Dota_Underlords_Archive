// src: RTTI (.?AVCControllerHapticsManager@@ in client.dll:0x838400, 0x838490)
// Reconstructed Source 2 CControllerHapticsManager methods: Init, Shutdown.

#include "../../include/source2/client_controller_haptics_manager.h"

// client.dll:0x838400 (138 B)
void CControllerHapticsManager::Init() {
    SetHapticsEnabled(g_pHapticsConVar->m_nIntValue != 0);

    CHapticsDelegate delA;
    delA.m_pfnHandler = &OnPulseMessage;
    delA.m_pObject = this;
    g_pHapticsEventDispatcher->RegisterHandler(0, delA, g_pHapticsEventIdA, 0);

    CHapticsDelegate delB;
    delB.m_pfnHandler = &OnEffectMessage;
    delB.m_pObject = this;
    g_pHapticsEventDispatcher->RegisterHandler(0, delB, g_pHapticsEventIdB, 0);
}

// client.dll:0x838490 (108 B)
void CControllerHapticsManager::Shutdown() {
    StopAllEffects();

    CHapticsDelegate delA;
    delA.m_pfnHandler = &OnPulseMessage;
    delA.m_pObject = this;
    g_pHapticsEventDispatcher->UnregisterHandler(0, delA, g_pHapticsEventIdA);

    CHapticsDelegate delB;
    delB.m_pfnHandler = &OnEffectMessage;
    delB.m_pObject = this;
    g_pHapticsEventDispatcher->UnregisterHandler(0, delB, g_pHapticsEventIdB);
}
