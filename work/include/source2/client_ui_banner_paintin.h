#pragma once
// src: RTTI (.?AVCDAC_UI_Banner_Paintin@@), vtable client.dll:0xd1c918, sizeof 0x60; members from the constructor
//      0x114be0 (str "file://{resources}/layout/dac_ui_banner_paintin.xml", "Headline", "HeadlineLabel", "Subhead",
//      "SubheadLabel", "AnimatedHeadlineBG", "AnimatedSubheadBG", "file://{images}/hud/dac_banner_wipe_animation.psd"),
//      property names from BSetProperties 0x115010 ("headline", "subhead", "framerate", "framecount", "animcount", "spritesheet")
//      and its four RegisterForUnhandledEvent calls.
// Banner whose background strips "paint in" behind a headline and an optional subhead (p1; the former stand-in
// base/child classes of this header are gone).

#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"

namespace panorama {
extern CUIEventType g_EventType_DACShowBannerPaintin;       // src: client.dll:0x10a8a70 (str "DACShowBannerPaintin")
extern CUIEventType g_EventType_DACRemoveBannerPaintin;     // src: client.dll:0x10a8a74 (str "DACRemoveBannerPaintin")
extern CUIEventType g_EventType_DACBannerPaintinAnimDone;   // src: client.dll:0x10a8a78 (str "DACBannerPaintinAnimDone")
extern CUIEventType g_EventType_DACBannerPaintinNotVisible; // src: client.dll:0x10a8a7c (str "DACBannerPaintinNotVisible")
}

// Inline event makers used by the banner itself (the same bodies exist out of line as the factories handed to the
// event registration: client.dll:0x1141a0, 0x1143a0, 0x114640 and 0x114840, recorded as CreateUIEvent_<name>).
inline panorama::IUIEvent* MakeEvent_DACShowBannerPaintin(panorama::IUIPanelClient* pTarget, const char* pchBannerID)
{
    return new panorama::CUIEvent1<const char*>(panorama::g_EventType_DACShowBannerPaintin,
                                                pTarget ? pTarget->UIPanel() : nullptr, pchBannerID);
}
inline panorama::IUIEvent* MakeEvent_DACRemoveBannerPaintin(panorama::IUIPanelClient* pTarget, const char* pchBannerID)
{
    return new panorama::CUIEvent1<const char*>(panorama::g_EventType_DACRemoveBannerPaintin,
                                                pTarget ? pTarget->UIPanel() : nullptr, pchBannerID);
}
inline panorama::IUIEvent* MakeEvent_DACBannerPaintinAnimDone(panorama::IUIPanelClient* pTarget, const char* pchBannerID)
{
    return new panorama::CUIEvent1<const char*>(panorama::g_EventType_DACBannerPaintinAnimDone,
                                                pTarget ? pTarget->UIPanel() : nullptr, pchBannerID);
}
inline panorama::IUIEvent* MakeEvent_DACBannerPaintinNotVisible(panorama::IUIPanelClient* pTarget, const char* pchBannerID)
{
    return new panorama::CUIEvent1<const char*>(panorama::g_EventType_DACBannerPaintinNotVisible,
                                                pTarget ? pTarget->UIPanel() : nullptr, pchBannerID);
}

class CDAC_UI_Banner_Paintin : public panorama::CPanel2D {
public:
    CDAC_UI_Banner_Paintin(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x114be0
    virtual ~CDAC_UI_Banner_Paintin() override;                                  // src: client.dll:0x114fa0

    bool BSetProperties(const CUtlVector<panorama::ParsedPanelProperty_t>& properties) override; // src: client.dll:0x115010

    // guess: handler names after the events they are registered for (constructor 0x114be0); each takes the banner id.
    bool OnShowBannerPaintin(const char* pchBannerID);       // src: client.dll:0x1153c0
    bool OnRemoveBannerPaintin(const char* pchBannerID);     // src: client.dll:0x115750
    bool OnBannerPaintinAnimDone(const char* pchBannerID);   // src: client.dll:0x1157b0
    bool OnBannerPaintinNotVisible(const char* pchBannerID); // src: client.dll:0x115810
    bool ShowPaintin();   // src: client.dll:0x115420 // guess: name (adds class "ShowBannerPaintin", plays the strips forward)
    bool RemovePaintin(); // src: client.dll:0x1155d0 // guess: name (removes the class, plays the strips to the end)

    // guess: member names (types and offsets from the constructor and the two animation functions)
    panorama::CAnimatedImageStrip* m_pHeadlineAnim; // +0x20 "AnimatedHeadlineBG"
    panorama::CAnimatedImageStrip* m_pSubheadAnim;  // +0x28 "AnimatedSubheadBG" (only with a subhead)
    panorama::CLabel* m_pHeadlineLabel;             // +0x30 "HeadlineLabel"
    panorama::CLabel* m_pSubheadLabel;              // +0x38 "SubheadLabel"
    const char* m_pszSpriteSheet;                   // +0x40 property "spritesheet" (default "file://{images}/hud/dac_banner_wipe_animation.psd")
    int32_t m_nFrameCount;                          // +0x48 property "framecount" (default 11): frames of one animation
    int32_t m_nAnimCount;                           // +0x4c property "animcount" (default 2)
    int32_t m_nAnimIndex;                           // +0x50 (0; first frame of the played animation = m_nFrameCount * m_nAnimIndex)
    bool m_bHasSubhead;                             // +0x54
    bool m_bShown;                                  // +0x55
    bool m_bAnimating;                              // +0x56
    int32_t m_nUnusedField;                         // +0x58 guess: four bytes no function of the class reads or writes (0x114be0..0x115870 scanned; not set by the constructor)
    float m_flFrameRate;                            // +0x5c property "framerate" (default 0.07, seconds per frame)
};
static_assert(offsetof(CDAC_UI_Banner_Paintin, m_pHeadlineAnim) == 0x20, "CDAC_UI_Banner_Paintin::m_pHeadlineAnim");
static_assert(offsetof(CDAC_UI_Banner_Paintin, m_bHasSubhead) == 0x54, "CDAC_UI_Banner_Paintin::m_bHasSubhead");
static_assert(offsetof(CDAC_UI_Banner_Paintin, m_flFrameRate) == 0x5c, "CDAC_UI_Banner_Paintin::m_flFrameRate");
static_assert(sizeof(CDAC_UI_Banner_Paintin) == 0x60, "CDAC_UI_Banner_Paintin size");
