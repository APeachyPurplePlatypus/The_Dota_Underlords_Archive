// src: RTTI .?AVCDACKeyBindingManager@@ (vtables client.dll:0xe44a58, 0xe44a68); str "Key", "Modifier", "Mode"
#include "source2/client_dac_key_bindings.h"

// client.dll:0x6ba800. The first time the menu opens, the keys which work before a game go to the engine.
void CDACKeyBindingManager::FireGameEvent(IGameEvent* pEvent) {
    if (pEvent->GetID() != m_nGameUIActivated || m_bPreGameBindsSet)
        return;

    for (int i = 1; i < DAC_KEYBIND_COUNT; ++i) {
        const DACKeyCommand_t* pCommand = GetCommand(i);
        if (pCommand && pCommand->m_bPreGameBind) {
            const DACKeyBinding_t* pBinding = GetBinding(pCommand->m_nBind);
            if (pBinding && pBinding->m_nKey && !pBinding->m_eModifier)
                g_pDacInputService->SetKeyBinding(pBinding->m_nKey, 0, pCommand->m_strAction.Get(), false);
        }
    }
    m_bPreGameBindsSet = true;
}

// client.dll:0x6bba10. Adds a key of the default set, unless the player already uses that key for something else.
bool CDACKeyBindingManager::AddMissingKey(KeyValues* pKeys, KeyValues* pExisting, KeyValues* pDefault) {
    if (!pDefault)
        return false;
    int nBind = FindKeyBindByName(pDefault->GetName());
    if (pExisting)
        return false;

    const char* pszKey = pDefault->GetString("Key");
    int eModifier = FindKeyModifierByName(pDefault->GetString("Modifier"));
    for (KeyValues* pUsed = pKeys->GetFirstTrueSubKey(); pUsed; pUsed = pUsed->GetNextTrueSubKey()) {
        const char* pszUsedKey = pUsed->GetString("Key");
        int eUsedModifier = FindKeyModifierByName(pUsed->GetString("Modifier"));
        if (V_stricmp_fast(pszKey, pszUsedKey) || eModifier != eUsedModifier)
            continue;
        int nUsedBind = FindKeyBindByName(pUsed->GetName());
        if (nUsedBind != -1 && !m_Commands[nUsedBind].m_eDependencyModifier &&
            m_Commands[nUsedBind].m_eCategory == m_Commands[nBind].m_eCategory)
            return false;
    }

    KeyValues* pNew = new KeyValues(pDefault->GetName());
    pKeys->AddSubKey(pNew);
    pNew->SetString("Key", pDefault->GetString("Key"));
    pNew->SetString("Modifier", pDefault->GetString("Modifier", nullptr));
    pNew->SetInt("Mode", pDefault->GetInt("Mode"));
    return true;
}
