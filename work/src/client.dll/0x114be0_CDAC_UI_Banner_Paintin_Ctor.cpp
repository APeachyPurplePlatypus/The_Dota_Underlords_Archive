// src: RTTI (.?AVCDAC_UI_Banner_Paintin@@, vtable client.dll:0xd1c918, ctor client.dll:0x114be0, 956 B);
//      str "file://{resources}/layout/dac_ui_banner_paintin.xml", "Headline", "HeadlineLabel", "Subhead",
//      "SubheadLabel", "AnimatedHeadlineBG", "AnimatedSubheadBG",
//      "file://{images}/hud/dac_banner_wipe_animation.psd"
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/client_ui_banner_paintin.h"
#include "../../include/source2/panorama/iuiengine.h"

namespace panorama {

// src: guess - client.dll:0xb09146 copies these fields to CImagePanel +0x40..+0x8c.
struct ImageLoadOptions_t {
    CUtlString m_strSource;
    int m_nTexWidth;
    int m_nTexHeight;
    int m_nSubRectX;
    int m_nSubRectY;
    float m_flScale;
    ImageCropRect_t m_CropRect;
    bool m_bPreserveAspect;

    explicit ImageLoadOptions_t(const CImagePanel* panel) {
        m_nTexWidth = m_nTexHeight = -1;
        m_bPreserveAspect = panel->m_bPreserveAspect;
        // Only the trailing word of the crop rect is reset in this path.
        m_CropRect.m_flValues[11] = 0.0f;
        m_nSubRectX = m_nSubRectY = -1;
        m_flScale = -1.0f;
    }
};
static_assert(sizeof(ImageLoadOptions_t) == 0x50, "image options");

// src: guess - CImagePanel image loader, explicit receiver, client.dll:0xb09070.
void SetImage(CImagePanel*, const char*, const char*, bool, const ImageLoadOptions_t&);

inline void SetImage(CImagePanel* panel, const char* path) {
    ImageLoadOptions_t options(panel);
    SetImage(panel, path, nullptr, false, options);
}

} // namespace panorama

template <class T, typename... Args>
static inline void RegisterForUnhandledEvent(CUIEventType symEvent, T* pObject,
                                             bool (T::*pfnHandler)(Args...)) {
    if (panorama::IUIEngine* pUI = panorama::UIEngine()) {
        panorama::CPanoramaSymbol sym;
        sym.m_nId = symEvent.m_nValue;
        pUI->RegisterForUnhandledEvent(sym, panorama::UtlMakeDelegate(pObject, pfnHandler));
    }
}

static inline panorama::CPanel2D* FindPanel(panorama::IUIPanel* pRoot, const char* pchID) {
    panorama::IUIPanel* pChild = pRoot->FindChildInLayoutFile(pchID);
    return pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
}

static inline void SetPanelParent(panorama::CPanel2D* pChild, panorama::CPanel2D* pNewParent) {
    panorama::IUIPanel* pParentUI = pNewParent ? pNewParent->UIPanel() : nullptr;
    pChild->m_pPanel->SetParent(pParentUI);
}

// src: RTTI .?AVCDAC_UI_Banner_Paintin@@ (client.dll:0x114be0)
CDAC_UI_Banner_Paintin::CDAC_UI_Banner_Paintin(panorama::CPanel2D* pParent, const char* pchPanelID)
    : panorama::CPanel2D(pParent, pchPanelID)
    , m_pHeadlineAnim(nullptr)
    , m_pSubheadAnim(nullptr)
    , m_pHeadlineLabel(nullptr)
    , m_pSubheadLabel(nullptr)
    , m_pszSpriteSheet("file://{images}/hud/dac_banner_wipe_animation.psd")
    , m_nFrameCount(11)
    , m_nAnimCount(2)
    , m_nAnimIndex(0)
    , m_bHasSubhead(false)
    , m_bShown(false)
    , m_bAnimating(false)
    , m_flFrameRate(0.07f)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_banner_paintin.xml", false, false);

    panorama::CPanel2D* pHeadline = FindPanel(m_pPanel, "Headline");
    m_pHeadlineLabel = static_cast<panorama::CLabel*>(FindPanel(m_pPanel, "HeadlineLabel"));
    panorama::CPanel2D* pSubhead = FindPanel(m_pPanel, "Subhead");
    m_pSubheadLabel = static_cast<panorama::CLabel*>(FindPanel(m_pPanel, "SubheadLabel"));

    m_pHeadlineAnim = ::new panorama::CAnimatedImageStrip(this, "AnimatedHeadlineBG");
    m_pHeadlineAnim->StopAnimating();
    panorama::SetImage(m_pHeadlineAnim, m_pszSpriteSheet);
    SetPanelParent(m_pHeadlineAnim, pHeadline);
    m_pHeadlineAnim->m_flFrameTime = m_flFrameRate;

    if (pSubhead && m_pSubheadLabel) {
        m_bHasSubhead = true;
        m_pSubheadAnim = ::new panorama::CAnimatedImageStrip(this, "AnimatedSubheadBG");
        m_pSubheadAnim->StopAnimating();
        panorama::SetImage(m_pSubheadAnim, m_pszSpriteSheet);
        SetPanelParent(m_pSubheadAnim, pSubhead);
        m_pSubheadAnim->m_flFrameTime = m_flFrameRate;
    }

    RegisterForUnhandledEvent(panorama::g_EventType_DACShowBannerPaintin, this,
                              &CDAC_UI_Banner_Paintin::OnShowBannerPaintin);
    RegisterForUnhandledEvent(panorama::g_EventType_DACRemoveBannerPaintin, this,
                              &CDAC_UI_Banner_Paintin::OnRemoveBannerPaintin);
    RegisterForUnhandledEvent(panorama::g_EventType_DACBannerPaintinAnimDone, this,
                              &CDAC_UI_Banner_Paintin::OnBannerPaintinAnimDone);
    RegisterForUnhandledEvent(panorama::g_EventType_DACBannerPaintinNotVisible, this,
                              &CDAC_UI_Banner_Paintin::OnBannerPaintinNotVisible);
}
