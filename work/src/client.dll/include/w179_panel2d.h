#pragma once
// src: RTTI .?AVCPanel2D@panorama@@ (vtable client.dll:0xcbd900, sizeof 0x20)
// Minimal panorama CPanel2D for game UI panel code. Own declaration because the frozen shared
// work/include/source2/panorama_panel2d.h CPanel2D has no (parent, id) constructor (client.dll:0xaf5d30)
// and no SetDialogVariableInt / localized-token setter; requested in work/notes/FOR_AGY.md.
// Member names follow the shared header; the setters are named from their vprof strings.

#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/panorama_event.h" // CPanelHandle, g_InvalidPanelHandle

namespace panorama {

class IUIPanel;

class CPanel2D {
public:
    // FUN_00af5d30: stores the vtable and an invalid handle, then CPanel2D::Initialize
    // (client.dll:0xafa260, str "CPanel2D::Initialize") with (no window, pParent, pchPanelID, 0).
    CPanel2D(CPanel2D* pParent, const char* pchPanelID);
    virtual ~CPanel2D();

    // src: str "CPanel2D::SetDialogVariable - char *" (client.dll:0xafe340)
    void SetDialogVariable(const char* pchName, const char* pchValue);
    // src: str "CPanel2D::SetDialogVariableInt" (client.dll:0xafe6d0)
    void SetDialogVariableInt(const char* pchName, int64_t nValue);
    // client.dll:0xafe780. guess: name. Localizes pchToken for this panel, then runs the
    // "CPanel2D::SetDialogVariable - char *" body inline with the localized text.
    void SetDialogVariableLocString(const char* pchName, const char* pchToken);

    IUIPanel* m_pPanel;           // +0x08 (set by Initialize)
    CPanelHandle m_hPanelHandle;  // +0x10
    void* m_pStyleContext;        // +0x18 (cleared by Initialize)
};
static_assert(offsetof(CPanel2D, m_pPanel) == 0x08, "CPanel2D::m_pPanel");
static_assert(offsetof(CPanel2D, m_hPanelHandle) == 0x10, "CPanel2D::m_hPanelHandle");
static_assert(sizeof(CPanel2D) == 0x20, "CPanel2D size");

} // namespace panorama

// src: schema PlayerSlot_t (client.dll, sizeof 1, m_Data uint8_t)
class PlayerSlot_t {
public:
    uint8_t m_Data;
};
static_assert(sizeof(PlayerSlot_t) == 1, "PlayerSlot_t size");
