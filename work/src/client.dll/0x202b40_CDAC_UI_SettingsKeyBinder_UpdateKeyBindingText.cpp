// src: RTTI (.?AVCDAC_UI_SettingsKeyBinder@@);
//      str ("Modifier" @ client.dll:0xd4a7c0, "CannotEdit" @ client.dll:0xd4a7b0);
//      imp: V_stricmp_fast, _V_strncpy, V_UnicodeCaseConvert;
//      CDAC_UI_SettingsKeyBinder::UpdateKeyBindingText (client.dll:0x202b40, 3 chunks, 582 B).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_settings_panel.h"
#include "source2/panorama_panel2d.h"
#include "source2/interfaces/iinputsystem.h"
#include "source2/interfaces/ilocalize.h"

enum EStringConvertErrorPolicy {
    _STRINGCONVERTFLAG_SKIP = 1,
    _STRINGCONVERTFLAG_FAIL = 2,
    _STRINGCONVERTFLAG_ASSERT = 4,
    STRINGCONVERT_REPLACE = 0,
    STRINGCONVERT_SKIP = 1,
    STRINGCONVERT_FAIL = 2,
    STRINGCONVERT_ASSERT_REPLACE = 4,
    STRINGCONVERT_ASSERT_SKIP = 5,
    STRINGCONVERT_ASSERT_FAIL = 6,
};

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) int V_UnicodeCaseConvert(const char* pIn, char* pOut, int nOutBytes, int nFlags, EStringConvertErrorPolicy ePolicy);

extern const char* const g_BindNames[28];         // src: str "None".."DevConsole" @ client.dll:0xe44bc0
extern const char* const g_ModifierLocNames[8];   // src: client.dll:0xe449f0

struct KeyBindDef_t {
    int32_t m_nFlagsLow : 20;  // +0x00 bits 0..19
    int32_t m_nEditMode : 4;   // +0x00 bits 20..23
    int32_t m_nFlagsHigh : 8;  // +0x00 bits 24..31
    uint32_t m_nAttrFlags;     // +0x04
    const char* m_pszName;     // +0x08 guess: name
    const char* m_pszCommand;  // +0x10 guess: name
    const char* m_pszDefaultKey; // +0x18 guess: name
    const char* m_pszDefaultMod; // +0x20 guess: name
    uint64_t m_unk28;          // +0x28
};
static_assert(sizeof(KeyBindDef_t) == 0x30, "KeyBindDef_t size");

struct KeyBinding_t {
    void* m_pKeyValues;        // +0x00
    int32_t m_nKey : 16;       // +0x08 bits 0..15
    int32_t m_nModifier : 3;   // +0x08 bits 16..18
};
static_assert(sizeof(KeyBinding_t) == 0x10, "KeyBinding_t size");

struct KeyBindings {
    void* m_pVtable;             // +0x00
    void* m_pKeyValuesRoot;      // +0x08 guess: name
    void* m_pConfigKV;           // +0x10 guess: name
    bool m_bDirty;               // +0x18
    bool m_bIgnoreMeta;          // +0x19
    bool m_bUnk1A;               // +0x1a
    bool m_bUnk1B;               // +0x1b
    uint32_t m_nUnk1C;           // +0x1c
    uint64_t m_nUnk20;           // +0x20
    KeyBindDef_t m_Defs[28];     // +0x28..+0x567
    KeyBinding_t m_Bindings[28]; // +0x568..+0x727

    const KeyBinding_t* GetBinding(int nAction) const {
        if (nAction < 0 || nAction >= 28)
            return nullptr;
        const KeyBinding_t* p = &m_Bindings[nAction];
        return p->m_nKey ? p : nullptr;
    }

    const KeyBindDef_t* GetDef(int nAction) const {
        if (nAction < 0 || nAction >= 28)
            return nullptr;
        return &m_Defs[nAction];
    }
};
static_assert(offsetof(KeyBindings, m_Defs) == 0x28, "KeyBindings::m_Defs");
static_assert(offsetof(KeyBindings, m_Bindings) == 0x568, "KeyBindings::m_Bindings");

extern KeyBindings g_KeyBindings; // src: client.dll:0x115dea0

// src: guess - action zero is the "None" entry.
static int FindAction(const char* pszBind) {
    if (!pszBind)
        return 0;
    for (int i = 1; i < 28; ++i) {
        if (!V_stricmp_fast(pszBind, g_BindNames[i]))
            return i;
    }
    return 0;
}

// src: guess - CDAC_UI_SettingsKeyBinder::UpdateKeyBindingText (client.dll:0x202b40, 582 B)
void CDAC_UI_SettingsKeyBinder::UpdateKeyBindingText() {
    if (m_bCapturing)
        return;

    int nAction = FindAction(m_pchBind);
    const KeyBinding_t* pBinding = g_KeyBindings.GetBinding(nAction);
    if (pBinding) {
        char szUpper[64];
        char szMod[128];
        char szKey[512];

        const char* pszMod = g_pLocalize->Find(g_ModifierLocNames[pBinding->m_nModifier]);
        _V_strncpy(szMod, pszMod, sizeof(szMod));

        const char* pszKey = g_pInputSystem->ButtonCodeToDisplayString(pBinding->m_nKey);
        _V_strncpy(szKey, pszKey, sizeof(szKey));

        V_UnicodeCaseConvert(szKey, szUpper, sizeof(szUpper), 9, STRINGCONVERT_ASSERT_REPLACE);

        static_cast<panorama::CLabel*>(m_pValue)->SetText(szUpper, 2);
        static_cast<panorama::CLabel*>(m_pMod)->SetText(szMod, 0);
        m_pBindingLabelContainer->m_pPanel->SetHasClass("Modifier", pBinding->m_nModifier != 0);

        const KeyBindDef_t* pDef = g_KeyBindings.GetDef(nAction);
        bool bLocked = pDef->m_nEditMode != 0;
        m_pPanel->SetHasClass("CannotEdit", bLocked);
        m_pPanel->SetEnabled(!bLocked);
    } else {
        static_cast<panorama::CLabel*>(m_pValue)->SetText("", 0);
        static_cast<panorama::CLabel*>(m_pMod)->SetText("", 0);
        m_pBindingLabelContainer->m_pPanel->SetHasClass("Modifier", false);
        m_pPanel->SetEnabled(true);
    }
}
