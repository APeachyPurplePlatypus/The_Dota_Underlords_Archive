#pragma once
// The key bindings of the player: which key starts which command, as the settings page edits them.
// src: RTTI .?AVCDACKeyBindingManager@@ : IKeybindChangeListener, CGameEventListener (vtables client.dll:0xe44a58, 0xe44a68);
//      the one object client.dll:0x115dea0, constructed by 0x6ba4b0; str "cfg/dackeys.lst", "cfg/dackeys_personal.lst"
//      guess: every member name and the names of the methods
#include <stddef.h>
#include <stdint.h>

#include "client_dac_input.h"
#include "gameeventlistener.h"
#include "interfaces/iinputsystem.h"
#include "tier1/keyvalues.h"
#include "tier1/utlstring.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // tier0

static const int DAC_KEYBIND_COUNT = 28;         // guess: name; the first one is "None"
static const int DAC_KEY_MODIFIER_COUNT = 4;     // guess: name

extern const char* const g_BindNames[DAC_KEYBIND_COUNT];                 // src: client.dll:0xe44bc0 "None", "SellUnit", ... "DevConsole"
extern const char* const g_KeyModifierNames[DAC_KEY_MODIFIER_COUNT];     // src: client.dll:0xe449d0 "None", "ALT", "SHIFT", "LWIN"
extern const char* const g_KeyModifierTokens[DAC_KEY_MODIFIER_COUNT];    // src: client.dll:0xe449f0 "", "#DAC_Keybind_ALT", ...

// guess: name. The index of a binding by its name, 0 ("None") for an unknown one.
inline int FindKeyBindByName(const char* pszBind) {
    if (!pszBind)
        return 0;
    for (int i = 1; i < DAC_KEYBIND_COUNT; ++i) {
        if (!V_stricmp_fast(pszBind, g_BindNames[i]))
            return i;
    }
    return 0;
}

// guess: name. The index of a modifier key by its name, 0 for none.
inline int FindKeyModifierByName(const char* pszModifier) {
    if (!pszModifier || !*pszModifier)
        return 0;
    for (int i = 0; i < DAC_KEY_MODIFIER_COUNT; ++i) {
        if (!V_stricmp_fast(pszModifier, g_KeyModifierNames[i]))
            return i;
    }
    return 0;
}

// What a binding does: one entry of the block "Commands" of cfg/dackeys.lst (client.dll:0x6bae00).
struct DACKeyCommand_t {
    int32_t m_nBind : 16;              // +0x00 index into g_BindNames
    int32_t m_eCategory : 4;           // the "Default" and "Dynamic" groups: the same key may be used once in each
    int32_t m_eDependencyModifier : 4; // "DependencyModifier": the key is that of another binding plus this modifier
    bool m_bPreGameBind : 1;           // +0x04 "PreGameBind": handed to the engine as a console binding
    CUtlString m_strAction;            // +0x08 "Action"
    CUtlString m_strUpAction;          // +0x10 "UpAction"
    CUtlString m_strAlternateAction;   // +0x18
    CUtlString m_strAlternateUpAction; // +0x20
    DACKeyCommand_t* m_pNextDependent; // +0x28
};
static_assert(offsetof(DACKeyCommand_t, m_strAction) == 0x08, "DACKeyCommand_t::m_strAction");
static_assert(sizeof(DACKeyCommand_t) == 0x30, "DACKeyCommand_t size");

// The key of a binding.
struct DACKeyBinding_t {
    KeyValues* m_pKeyValues; // +0x00 its entry in the block "Keys"
    int32_t m_nKey : 16;     // +0x08 button code, 0 when unbound
    int32_t m_eModifier : 3; // index into g_KeyModifierNames
    int32_t m_nBind : 12;    // index into g_BindNames
    bool m_bMode : 1;        // +0x0c "Mode"
    bool m_bUnk0c : 1;
};
static_assert(sizeof(DACKeyBinding_t) == 0x10, "DACKeyBinding_t size");

// src: RTTI .?AVIKeybindChangeListener@@ (one slot, client.dll:0x6bc580)
class IKeybindChangeListener {
public:
    virtual void OnKeybindChanged(int nKey, const char* pszBinding) = 0; // guess: name and parameters
};

class CDACKeyBindingManager : public IKeybindChangeListener, public CGameEventListener {
public:
    void OnKeybindChanged(int nKey, const char* pszBinding) override; // src: client.dll:0x6bc580
    void FireGameEvent(IGameEvent* pEvent) override;                  // src: client.dll:0x6ba800

    void LoadKeyBindings();                                                              // src: client.dll:0x6ba8d0; guess: name (loads cfg/dackeys.lst)
    void ApplyKeyBindings();                                                             // src: client.dll:0x6bb260; guess: name
    void SetBinding(int nBind, const char* pszKey, const char* pszModifier, bool bPrint); // src: client.dll:0x6bc070
    void LoadCommands(KeyValues* pCommands);                                             // src: client.dll:0x6bae00
    bool AddMissingKey(KeyValues* pKeys, KeyValues* pExisting, KeyValues* pDefault);     // src: client.dll:0x6bba10
    void SaveBindings();                                                                 // src: client.dll:0x6bbf60

    static bool IsValidBind(int nBind) { return nBind >= 0 && nBind < DAC_KEYBIND_COUNT; }

    const DACKeyCommand_t* GetCommand(int nBind) const { return IsValidBind(nBind) ? &m_Commands[nBind] : nullptr; }

    // The key of a binding, or null when it has none.
    const DACKeyBinding_t* GetBinding(int nBind) const {
        if (!IsValidBind(nBind))
            return nullptr;
        const DACKeyBinding_t* pBinding = &m_Bindings[nBind];
        return pBinding->m_nKey != 0 ? pBinding : nullptr;
    }

    bool m_bChanged;            // +0x18 not saved yet
    bool m_bAllowGuiKeyToBind;  // +0x19 "AllowGuiKeyToBind"
    bool m_bPreGameBindsSet;    // +0x1a
    bool m_bPrintChanges;       // +0x1b
    int32_t m_nGameUIActivated; // +0x1c id of the game event "gameui_activated"
    KeyValues* m_pKeyValues;    // +0x20 "KeyBindings"
    DACKeyCommand_t m_Commands[DAC_KEYBIND_COUNT]; // +0x28
    DACKeyBinding_t m_Bindings[DAC_KEYBIND_COUNT]; // +0x568
    // +0x728: a hash table with the developer keys (0x44 bytes an entry); not declared yet
};
static_assert(offsetof(CDACKeyBindingManager, m_bChanged) == 0x18, "CDACKeyBindingManager::m_bChanged");
static_assert(offsetof(CDACKeyBindingManager, m_Commands) == 0x28, "CDACKeyBindingManager::m_Commands");
static_assert(offsetof(CDACKeyBindingManager, m_Bindings) == 0x568, "CDACKeyBindingManager::m_Bindings");

extern CDACKeyBindingManager g_DACKeyBindingManager; // src: client.dll:0x115dea0
