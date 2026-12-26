// src: RTTI .?AVCDAC_DB_Page_Underlords@@ (ctor client.dll:0x0e2280 -> 0x0e28e3 registers this handler
//      for "DACResolutionChanged" @ 0x10a8f8c, called from CUI_PageManager::EnsurePage @ 0x0ea67d);
//      str "UnderlordsBody" (0x0e232b -> +0x28), str "DACSelectActiveUnderlord" (0x009307 -> 0x10a8840).
// src: guess - OnResolutionChanged resizes UnderlordsBody children to parent layout width / UI scale
//      and dispatches DACSelectActiveUnderlord asynchronously after 0.1s (client.dll:0x0e2970, 449 B).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_event_parse.h"

namespace panorama {

enum EUILengthTypes : int32_t {
    k_EUILengthUnset = 0,
    k_EUILengthLength = 1,
};

class CUILength {
public:
    float m_flValue;
    EUILengthTypes m_eType;
};
static_assert(sizeof(CUILength) == 0x08, "panorama::CUILength size");

class IUIPanelStyle {
public:
    virtual void v000() = 0; virtual void v001() = 0; virtual void v002() = 0; virtual void v003() = 0;
    virtual void v004() = 0; virtual void v005() = 0; virtual void v006() = 0; virtual void v007() = 0;
    virtual void v008() = 0; virtual void v009() = 0; virtual void v010() = 0; virtual void v011() = 0;
    virtual void v012() = 0; virtual void v013() = 0; virtual void v014() = 0; virtual void v015() = 0;
    virtual void v016() = 0; virtual void v017() = 0; virtual void v018() = 0; virtual void v019() = 0;
    virtual void v020() = 0; virtual void v021() = 0; virtual void v022() = 0; virtual void v023() = 0;
    virtual void v024() = 0; virtual void v025() = 0; virtual void v026() = 0; virtual void v027() = 0;
    virtual void v028() = 0; virtual void v029() = 0; virtual void v030() = 0; virtual void v031() = 0;
    virtual void v032() = 0; virtual void v033() = 0; virtual void v034() = 0; virtual void v035() = 0;
    virtual void v036() = 0; virtual void v037() = 0; virtual void v038() = 0; virtual void v039() = 0;
    virtual void v040() = 0; virtual void v041() = 0; virtual void v042() = 0; virtual void v043() = 0;
    virtual void v044() = 0; virtual void v045() = 0; virtual void v046() = 0; virtual void v047() = 0;
    virtual void v048() = 0; virtual void v049() = 0; virtual void v050() = 0; virtual void v051() = 0;
    virtual void v052() = 0; virtual void v053() = 0; virtual void v054() = 0; virtual void v055() = 0;
    virtual void v056() = 0; virtual void v057() = 0; virtual void v058() = 0; virtual void v059() = 0;
    virtual void v060() = 0; virtual void v061() = 0; virtual void v062() = 0; virtual void v063() = 0;
    virtual void SetWidth(CUILength val) = 0; // slot 64 (+0x200)
};

} // namespace panorama

static inline CUIEventType EventTypeFromSymbol(panorama::CPanoramaSymbol symEvent) {
    CUIEventType eventType;
    eventType.m_nValue = symEvent.m_nId;
    return eventType;
}

// src: str "DACSelectActiveUnderlord" (client.dll:0x009307 -> client.dll:0x10a8840)
class DACSelectActiveUnderlord {
public:
    static panorama::CPanoramaSymbol s_symEvent;
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(EventTypeFromSymbol(s_symEvent), pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// src: RTTI .?AVCDAC_DB_Page_Underlords@@ (sizeof 0x38, ctor client.dll:0x0e2280)
class CDAC_DB_Page_Underlords : public panorama::CPanel2D {
public:
    uint32_t m_nPageFlags;                 // +0x20 (zeroed in base page ctor 0x0e22bc)
    panorama::CPanel2D* m_pUnderlordsBody; // +0x28 ("UnderlordsBody", 0x0e2355)
    int32_t m_nSelectedIndex;              // +0x30 (zeroed in ctor 0x0e2359)

    // src: guess - resizes UnderlordsBody child widths to parent width / UI scale and dispatches DACSelectActiveUnderlord
    bool OnResolutionChanged();
};
static_assert(offsetof(CDAC_DB_Page_Underlords, m_pUnderlordsBody) == 0x28, "m_pUnderlordsBody offset");
static_assert(sizeof(CDAC_DB_Page_Underlords) == 0x38, "CDAC_DB_Page_Underlords size");

// client.dll:0x0e2970 (449 B)
bool CDAC_DB_Page_Underlords::OnResolutionChanged() {
    float flWidth = GetParentClient()->m_pPanel->GetActualLayoutWidth();
    float flScale = GetParentClient()->m_pPanel->GetActualUIScaleX();
    float flTargetWidth = flWidth / flScale;
    for (int i = 0; i < m_pUnderlordsBody->GetChildCount(); ++i) {
        panorama::CPanel2D* pChild = m_pUnderlordsBody->GetChild(i);
        panorama::CUILength widthVal = { flTargetWidth, panorama::k_EUILengthLength };
        pChild->m_pPanel->AccessIUIStyleDirty()->SetWidth(widthVal);
    }
    panorama::UIEngine()->DispatchEventAsync(0.1f, DACSelectActiveUnderlord::MakeEvent(this));
    return true;
}
