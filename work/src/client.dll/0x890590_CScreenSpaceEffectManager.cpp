// src: RTTI (.?AVCScreenSpaceEffectManager@@ in client.dll:0x890590, 0x8905c0, 0x890630, 0x890730)
// Reconstructed CScreenSpaceEffectManager methods.

#include "../../include/source2/client_screen_space_effect_manager.h"

void CScreenSpaceEffectManager::InitScreenSpaceEffects() {
    for (CScreenSpaceEffectRegistration* pReg = g_pScreenSpaceEffectHead; pReg != nullptr; pReg = pReg->m_pNext) {
        if (pReg->m_pEffect) {
            pReg->m_pEffect->Init();
        }
    }
}

IScreenSpaceEffect* CScreenSpaceEffectManager::GetScreenSpaceEffect(const char* pszEffectName) {
    for (CScreenSpaceEffectRegistration* pReg = g_pScreenSpaceEffectHead; pReg != nullptr; pReg = pReg->m_pNext) {
        if (V_stricmp_fast(pReg->m_pszEffectName, pszEffectName) == 0) {
            return pReg->m_pEffect;
        }
    }
    Warning("Could not find screen space effect %s\n", pszEffectName);
    return nullptr;
}

void CScreenSpaceEffectManager::EnableScreenSpaceEffectByName(const char* pszEffectName, void* pContext) {
    IScreenSpaceEffect* pEffect = GetScreenSpaceEffect(pszEffectName);
    if (pEffect) {
        EnableScreenSpaceEffect(pEffect, pContext);
    }
}

void CScreenSpaceEffectManager::DisableAllScreenSpaceEffects() {
    for (CScreenSpaceEffectRegistration* pReg = g_pScreenSpaceEffectHead; pReg != nullptr; pReg = pReg->m_pNext) {
        if (pReg->m_pEffect) {
            pReg->m_pEffect->SetEnabled(false);
        }
    }
}
