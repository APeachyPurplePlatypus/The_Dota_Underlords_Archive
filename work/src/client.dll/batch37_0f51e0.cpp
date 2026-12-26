// src: client.dll batch 37 (gem-w4 r23) - 0x0f51e0 (446 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include <stddef.h>
#include <stdint.h>

#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_event.h"
#include "source2/panorama/panel2d.h"

extern CUIEventType g_EventType_10a8af4; // src: client.dll:0x10a8af4
extern CUIEventType g_EventType_10a8874; // src: client.dll:0x10a8874
extern CUIEventType g_EventType_10a8878; // src: client.dll:0x10a8878
extern CUIEventType g_EventType_10a887c; // src: client.dll:0x10a887c

static inline panorama::CPanoramaSymbol EventTypeToSym_0f51e0(CUIEventType t) {
    panorama::CPanoramaSymbol s;
    s.m_nId = t.m_nValue;
    return s;
}

// src: RTTI .?AVCDAC_PlayButton@@ (client.dll:0xd1eaa0, client.dll:0x0f51e0, 446 B)
class CDAC_PlayButton : public panorama::CPanel2D {
public:
    virtual ~CDAC_PlayButton() {}
    bool m_bReady;       // +0x20
    uint32_t m_nField24; // +0x24
    uint32_t m_nField28; // +0x28
    uint32_t m_nField2C; // +0x2c
    uint32_t m_nField30; // +0x30
    uint32_t m_nField34; // +0x34
    uint32_t m_nField38; // +0x38
    uint32_t m_nField3C; // +0x3c

    CDAC_PlayButton(const char* pchID, panorama::IUIPanel* pParent);

    bool OnEvent_0f55a0(); // src: client.dll:0x0f55a0
    bool OnEvent_0f5af0(); // src: client.dll:0x0f5af0
    bool OnEvent_0f5c70(); // src: client.dll:0x0f5c70
    bool OnEvent_0f53f0(); // src: client.dll:0x0f53f0
};
static_assert(sizeof(CDAC_PlayButton) == 0x40, "CDAC_PlayButton size");

CDAC_PlayButton::CDAC_PlayButton(const char* pchID, panorama::IUIPanel* pParent)
    : panorama::CPanel2D(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr, pchID),
      m_bReady(false),
      m_nField24(0),
      m_nField28(0),
      m_nField2C(0),
      m_nField30(0),
      m_nField34(0),
      m_nField38(0),
      m_nField3C(0) {
    m_pPanel->LoadLayout("file://{resources}/layout/controls/dac_play_button.xml", false, false);
    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(EventTypeToSym_0f51e0(g_EventType_10a8af4), panorama::UtlMakeDelegate(this, &CDAC_PlayButton::OnEvent_0f55a0));
    }
    if (g_pUIEngine) {
        g_pUIEngine->RegisterEventHandler(EventTypeToSym_0f51e0(g_EventType_10a8874), this, panorama::UtlMakeDelegate(this, &CDAC_PlayButton::OnEvent_0f5af0));
    }
    if (g_pUIEngine) {
        g_pUIEngine->RegisterEventHandler(EventTypeToSym_0f51e0(g_EventType_10a8878), this, panorama::UtlMakeDelegate(this, &CDAC_PlayButton::OnEvent_0f5c70));
    }
    if (g_pUIEngine) {
        g_pUIEngine->RegisterForUnhandledEvent(EventTypeToSym_0f51e0(g_EventType_10a887c), panorama::UtlMakeDelegate(this, &CDAC_PlayButton::OnEvent_0f53f0));
    }
    m_bReady = true;
}

CDAC_PlayButton* CreateDACPlayButton_0f51e0(const char* pchID, panorama::IUIPanel* pParent) {
    return new CDAC_PlayButton(pchID, pParent);
}
