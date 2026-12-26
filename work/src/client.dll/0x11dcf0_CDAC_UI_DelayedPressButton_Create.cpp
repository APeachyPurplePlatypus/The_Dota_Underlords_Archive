// src: RTTI (.?AVCDAC_UI_DelayedPressButton@@, .?AVCPanel2D@panorama@@, .?AVIUIPanelClient@panorama@@) + str "DACTapTimerFinished", "DACOnMouseOver", "DACOnMouseOut"
// client.dll:0x11dcf0 (491 B) - CreatePanel_CDAC_UI_DelayedPressButton
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"

extern panorama::CPanoramaSymbol g_Event_DACUnk104c120;       // client.dll:0x104c120
extern panorama::CPanoramaSymbol g_Event_DACTapTimerFinished; // client.dll:0x10a8ae4
extern panorama::CPanoramaSymbol g_Event_DACOnMouseOver;      // client.dll:0x10a8ae8
extern panorama::CPanoramaSymbol g_Event_DACOnMouseOut;       // client.dll:0x10a8aec

struct IUIPanelAcceptsView {
    void SetAcceptsInput(bool bAccepts) {
        using Fn = void (*)(IUIPanelAcceptsView*, bool);
        void** vtbl = *reinterpret_cast<void***>(this);
        reinterpret_cast<Fn>(vtbl[164])(this, bAccepts); // slot 164 (+0x520)
    }
};

class CDAC_UI_DelayedPressButton : public panorama::CPanel2D {
public:
    CDAC_UI_DelayedPressButton(panorama::CPanel2D* pParent, const char* pchPanelID);
    virtual ~CDAC_UI_DelayedPressButton() override;

    bool OnEvent0();           // client.dll:0x11e630
    bool OnTapTimerFinished(); // client.dll:0x11e7f0
    bool OnMouseOver();        // client.dll:0x11e880
    bool OnMouseOut();         // client.dll:0x11e910

    const char* GetMouseOverScript();          // client.dll:0x11e090
    const char* GetMouseOutScript();           // client.dll:0x11e240
    void SetOnMouseOver(const char* pchScript); // client.dll:0xafee00
    void SetOnMouseOut(const char* pchScript);  // client.dll:0xafed60

    void* m_pUnk20;  // +0x20
    void* m_pUnk28;  // +0x28
    void* m_pUnk30;  // +0x30
    float m_flUnk38; // +0x38
    bool m_bUnk3c;   // +0x3c
    bool m_bUnk3d;   // +0x3d
};
static_assert(sizeof(CDAC_UI_DelayedPressButton) == 0x40, "CDAC_UI_DelayedPressButton size");

inline CDAC_UI_DelayedPressButton::CDAC_UI_DelayedPressButton(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_pUnk20(nullptr)
    , m_pUnk28(nullptr)
    , m_pUnk30(nullptr)
    , m_flUnk38(0.1f)
    , m_bUnk3c(false)
    , m_bUnk3d(false)
{
    reinterpret_cast<IUIPanelAcceptsView*>(m_pPanel)->SetAcceptsInput(true);
    RegisterEventHandler(g_Event_DACUnk104c120, this, this, &CDAC_UI_DelayedPressButton::OnEvent0);
    RegisterEventHandler(g_Event_DACTapTimerFinished, this, this, &CDAC_UI_DelayedPressButton::OnTapTimerFinished);
    RegisterForUnhandledEvent(g_Event_DACOnMouseOver, this, &CDAC_UI_DelayedPressButton::OnMouseOver);
    RegisterForUnhandledEvent(g_Event_DACOnMouseOut, this, &CDAC_UI_DelayedPressButton::OnMouseOut);
    SetOnMouseOver(GetMouseOverScript());
    SetOnMouseOut(GetMouseOutScript());
}

panorama::CPanel2D* CreatePanel_CDAC_UI_DelayedPressButton(const char* pchPanelID, panorama::IUIPanel* pParent) {
    return new CDAC_UI_DelayedPressButton(pParent ? static_cast<panorama::CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
