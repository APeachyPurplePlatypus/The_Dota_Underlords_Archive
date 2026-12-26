// src: RTTI CDAC_UI_SettingsKeyBinder, IInputHandler slot 0 (client.dll:0x203130).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_settings_panel.h"
#include "source2/interfaces/iinputsystem.h"
#include <string.h>

extern "C" __declspec(dllimport) char* V_strupper_fast(char*);
extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*);

// src: guess - input event fields consumed by the settings capture handler.
struct BindingInputEvent {
    uint64_t timestamp;
    int type;
    int device;
    int key;
    int scanCode;
    unsigned modifiers;
};

struct ModifierKey {
    int code;
    unsigned mask;
};
extern ModifierKey g_ModifierKeys[10]; // src: client.dll:0x1052ef0
extern bool g_bIgnoreMeta; // src: client.dll:0x115deb9
extern const char* const g_BindNames[28]; // src: str "None", "SellUnit", ... "DevConsole", client.dll:0xe44bc0

struct KeyBindings {
    void SetBinding(int action, const char* key, const char* modifier, bool save); // src: guess - client.dll:0x6bc070
};
extern KeyBindings g_KeyBindings; // src: client.dll:0x115dea0
extern panorama::CPanoramaSymbol g_KeyBinderNewBind; // src: str "KeyBinderNewBind", client.dll:0x10a945c
panorama::IUIEvent* CreateKeyBinderNewBind(panorama::CPanel2D*); // src: guess - client.dll:0x202440

// src: guess - modifier bits excluded from both the key filter and the chord.
static unsigned IgnoredModifiers() {
    unsigned mask = 0;
    if (g_bIgnoreMeta)
        mask = 8;
    return mask;
}

// src: guess - action zero is the "None" entry.
static int FindAction(const char* bind) {
    if (!bind)
        return 0;
    for (int i = 1; i < 28; ++i) {
        if (!V_stricmp_fast(bind, g_BindNames[i]))
            return i;
    }
    return 0;
}

int CDAC_UI_SettingsKeyBinder::OnInputEvent(const void* input, int flags) {
    const auto& event = *static_cast<const BindingInputEvent*>(input);
    enum { Cancel = 71, Shift = 80, Ctrl = 82, Alt = 84, Meta = 86 };

    if (event.type == 0) {
        int key = event.key;
        unsigned modifiers = event.modifiers;
        const unsigned ignored = IgnoredModifiers();
        for (unsigned i = 0; i < 10; ++i) {
            if (!(g_ModifierKeys[i].mask & ignored) && g_ModifierKeys[i].code == key)
                return 0;
        }
        if (key == Cancel)
            return 1;

        modifiers &= ~IgnoredModifiers();
        int modifier = 0;
        if (modifiers & 4)
            modifier = Ctrl;
        else if (modifiers & 1)
            modifier = Shift;
        else if (modifiers & 2)
            modifier = Alt;
        else if (modifiers & 8)
            modifier = Meta;
        // Allow a single Ctrl or Meta modifier, or an unmodified key.
        if (modifiers && (modifiers & (modifiers - 1)))
            return 0;
        if (modifier && modifier != Ctrl && modifier != Meta)
            return 0;

        char name[64];
        strcpy(name, g_pInputSystem->ButtonCodeToString(key));
        V_strupper_fast(name);
        const char* modName = g_pInputSystem->ButtonCodeToString(modifier);
        int action = FindAction(m_pchBind);
        g_KeyBindings.SetBinding(action, name, modName, true);
        m_nCapturedKey = key;
        return 1;
    }

    if (event.type == 1) {
        if (event.key == m_nCapturedKey) {
            EndKeyCapture();
            if (g_pUIEngine->AnyHandlerRegisteredForEvent(g_KeyBinderNewBind))
                panorama::UIEngine()->DispatchEvent(CreateKeyBinderNewBind(this));
            UpdateKeyBindingText();
        } else if (event.key == Cancel) {
            EndKeyCapture();
            UpdateKeyBindingText();
        }
        return 1;
    }
    if (event.type == 200 || event.type == 201 || event.type == 202)
        return 1;
    return 0;
}
