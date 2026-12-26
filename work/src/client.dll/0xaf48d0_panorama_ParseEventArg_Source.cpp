// src: client.dll:0xaf48d0 (334 B), str "program" @ 0xcbd630, "gamepad" @ 0xcbd638,
//      "keyboard" @ 0xcbd640, "mouse" @ 0xcbd64c, "lastactivate" @ 0xcbd658,
//      imp:tier0.dll!V_stricmp_fast, imp:tier0.dll!g_pMemAlloc.
//      Adjacent to 0xaf47f0/0xaf4a20 in 0xaf4490_panorama_ParseEventArg.cpp; calls shared
//      token reader FUN_af55a0 (client.dll:0xaf55a0).
// guess: enum name PanelEventSource_t and IUIWindow/IUIInputSource slot names.
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <stdint.h>
#include <stddef.h>

#include "../../include/source2/tier1/utlbuffer.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast

namespace panorama {

// guess: panel event activation source enum
enum PanelEventSource_t : uint8_t {
    PANEL_EVENT_SOURCE_PROGRAM = 0,  // str "program"
    PANEL_EVENT_SOURCE_GAMEPAD = 1,  // str "gamepad"
    PANEL_EVENT_SOURCE_KEYBOARD = 2, // str "keyboard"
    PANEL_EVENT_SOURCE_MOUSE = 3,    // str "mouse"
};

class IUIInputSource {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual PanelEventSource_t GetLastActivateSource() = 0; // slot 18 (+0x90)
};

class IUIWindow {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual IUIInputSource* GetInputSource() = 0; // slot 5 (+0x28)
};

class IUIPanel {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual IUIWindow* GetParentWindow() = 0; // slot 28 (+0xe0)
};

// client.dll:0xaf55a0
bool FUN_af55a0(CUtlBuffer& buf, const char* pszText, const char** ppEnd);

// client.dll:0xaf48d0 (334 B)
bool ParseEventArg(PanelEventSource_t* pOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd)
{
    CUtlBuffer buf;
    if (!FUN_af55a0(buf, pszText, ppEnd))
        return false;
    const char* pszToken = (const char*)buf.Base();
    *pOut = PANEL_EVENT_SOURCE_PROGRAM;
    if (V_stricmp_fast(pszToken, "program") == 0)
        *pOut = PANEL_EVENT_SOURCE_PROGRAM;
    else if (V_stricmp_fast(pszToken, "gamepad") == 0)
        *pOut = PANEL_EVENT_SOURCE_GAMEPAD;
    else if (V_stricmp_fast(pszToken, "keyboard") == 0)
        *pOut = PANEL_EVENT_SOURCE_KEYBOARD;
    else if (V_stricmp_fast(pszToken, "mouse") == 0)
        *pOut = PANEL_EVENT_SOURCE_MOUSE;
    else if (V_stricmp_fast(pszToken, "lastactivate") == 0 && pPanel)
        *pOut = pPanel->GetParentWindow()->GetInputSource()->GetLastActivateSource();
    else
        return false;
    return true;
}

} // namespace panorama
