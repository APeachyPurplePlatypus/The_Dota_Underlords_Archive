// Reconstructed Source 2 panorama batch 13 (gem-w1, r7)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/panorama_fillcolor_p17.h"

namespace panorama {

// =============================================================================
// 1. CVolumeSliderPopup::OnButtonDown (client.dll:0xb5b160, 87 B)
// =============================================================================
struct SVolumeInputEvent {
    uint32_t m_nEventType; // +0x00
    int32_t m_nButtonCode; // +0x04
    uint8_t m_bFlag08;     // +0x08
    bool m_bActive;        // +0x09
};
static_assert(offsetof(SVolumeInputEvent, m_nButtonCode) == 0x04, "m_nButtonCode");
static_assert(offsetof(SVolumeInputEvent, m_bActive) == 0x09, "m_bActive");

// src: RTTI (.?AVCVolumeSliderPopup@panorama@@)
class CVolumeSliderPopup : public CPanel2D {
public:
    CPanel2D* m_pSpacer; // +0x20
    CPanel2D* m_pSlider; // +0x28

    void AdjustVolume(float flDelta); // src: client.dll:0xaf6830

    // src: guess - focuses slider and steps volume +0.1 on button 0x40/0x33 (client.dll:0xb5b160)
    bool OnVolumeUpKey(const SVolumeInputEvent& evt);
};

static inline bool IsVolumeUpCode(int32_t nCode) {
    return nCode == 0x40 || nCode == 0x33;
}

bool CVolumeSliderPopup::OnVolumeUpKey(const SVolumeInputEvent& evt) {
    bool bMatch = IsVolumeUpCode(evt.m_nButtonCode);
    if (evt.m_bActive && bMatch) {
        m_pSlider->m_pPanel->SetFocus();
        AdjustVolume(0.1f);
        return true;
    }
    return false;
}

// =============================================================================
// 2. Panel layout mode setter (client.dll:0xb71530, 96 B)
// =============================================================================
class CLayoutModePanel : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x21];   // +0x20..+0x41 // RULE-EXCEPTION: filler-member, opaque panel state before +0x41
    bool m_bDirty41;              // +0x41
    uint8_t m_OpaqueMid1[0x0a];   // +0x42..+0x4c // RULE-EXCEPTION: filler-member, opaque panel state before +0x4c
    bool m_bDirty4C;              // +0x4c
    uint8_t m_OpaqueMid2[0x11f];  // +0x4d..+0x16c // RULE-EXCEPTION: filler-member, opaque panel state before +0x16c
    int32_t m_nLayoutMode;        // +0x16c
    bool m_bHasOrientation;       // +0x170

    // src: guess - updates layout mode, marks dirty, invalidates size/pos (client.dll:0xb71530)
    void SetLayoutMode(int32_t nMode);
};
static_assert(offsetof(CLayoutModePanel, m_bDirty41) == 0x41, "m_bDirty41");
static_assert(offsetof(CLayoutModePanel, m_bDirty4C) == 0x4c, "m_bDirty4C");
static_assert(offsetof(CLayoutModePanel, m_nLayoutMode) == 0x16c, "m_nLayoutMode");
static_assert(offsetof(CLayoutModePanel, m_bHasOrientation) == 0x170, "m_bHasOrientation");

void CLayoutModePanel::SetLayoutMode(int32_t nMode) {
    if (m_nLayoutMode == nMode) {
        return;
    }
    m_nLayoutMode = nMode;
    m_bDirty4C = true;
    m_bDirty41 = true;
    m_pPanel->InvalidateSizeAndPosition();
    if (nMode == 2 || nMode == 5) {
        m_bHasOrientation = false;
    } else {
        m_bHasOrientation = true;
    }
}

// =============================================================================
// 3-4. Panel target focus/select handlers (client.dll:0xb5f6d0, 0xb5f750)
// =============================================================================
class CTargetTrackerPanel : public CPanel2D {
public:
    CPanel2D* m_pReserved20; // +0x20
    CPanel2D* m_pTarget;     // +0x28

    void OnTargetChanged(bool bChanged); // src: client.dll:0xb5f960
    virtual void OnSelfTargetRemoved();  // slot 79 (+0x278)

    // src: guess - updates tracked target panel when different from self (client.dll:0xb5f6d0)
    bool OnPanelFocused(const CPanelPtr<IUIPanel>& pPanel);
    // src: guess - notifies virtual slot 79 when event target equals self (client.dll:0xb5f750)
    bool OnPanelUnfocused(const CPanelPtr<IUIPanel>& pPanel);
    // src: guess - notifies target change when panel and descendants lack key focus (client.dll:0xb5f2f0)
    bool OnPanelLostFocus(const CPanelPtr<IUIPanel>& pPanel);
};
static_assert(offsetof(CTargetTrackerPanel, m_pTarget) == 0x28, "m_pTarget");

bool CTargetTrackerPanel::OnPanelFocused(const CPanelPtr<IUIPanel>& pPanel) {
    CPanel2D* pTarget = ToPanel2D(pPanel.Get());
    if (pTarget != this) {
        bool bChanged = (pTarget != m_pTarget);
        m_pTarget = pTarget;
        OnTargetChanged(bChanged);
    }
    return true;
}

bool CTargetTrackerPanel::OnPanelUnfocused(const CPanelPtr<IUIPanel>& pPanel) {
    CPanel2D* pTarget = ToPanel2D(pPanel.Get());
    if (pTarget == this) {
        OnSelfTargetRemoved();
    }
    return false;
}

bool CTargetTrackerPanel::OnPanelLostFocus(const CPanelPtr<IUIPanel>& pPanel) {
    if (pPanel.Get() && !m_pPanel->BHasKeyFocus() && !m_pPanel->BHasDescendantKeyFocus()) {
        OnTargetChanged(false);
    }
    return false;
}

// =============================================================================
// 6. CRadialProgressBar::UpdateRadialClip (client.dll:0xb65f00, 134 B)
// =============================================================================
// src: RTTI (.?AVIUIPanelStyle@panorama@@) - minimal local declaration for slot 112 (+0x380)
class IUIPanelStyle {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void SetClipRadial(bool bEnable, const CUILength& centerX, const CUILength& centerY, float flStartDeg, float flEndDeg); // slot 112 (+0x380)
};

class CRadialProgressBar : public CPanel2D {
public:
    float m_flMin;           // +0x20
    float m_flMax;           // +0x24
    float m_flValue;         // +0x28
    uint8_t m_OpaqueMid[0x0c]; // +0x2c..+0x38 // RULE-EXCEPTION: filler-member, opaque progress bar state before +0x38
    CPanel2D* m_pFillPanel;  // +0x38

    // src: guess - computes 0..360 radial clip angle from min/max/value (client.dll:0xb65f00)
    void UpdateRadialClip();
};
static_assert(offsetof(CRadialProgressBar, m_flMin) == 0x20, "m_flMin");
static_assert(offsetof(CRadialProgressBar, m_flMax) == 0x24, "m_flMax");
static_assert(offsetof(CRadialProgressBar, m_flValue) == 0x28, "m_flValue");
static_assert(offsetof(CRadialProgressBar, m_pFillPanel) == 0x38, "m_pFillPanel");

void CRadialProgressBar::UpdateRadialClip() {
    float flAngle = (360.0f / (m_flMax - m_flMin)) * (m_flValue - m_flMin);
    CUILength center;
    center.m_flValue = 50.0f;
    center.m_eType = 2;
    IUIPanelStyle* pStyle = m_pFillPanel->m_pPanel->AccessIUIStyleDirty();
    pStyle->SetClipRadial(true, center, center, 0.0f, flAngle);
}

// =============================================================================
// 7-8. CTextTooltip constructors (client.dll:0xb758b0, 0xb759a0)
// =============================================================================
extern CPanoramaSymbol g_SymTooltipEvent; // src: client.dll:0x104cf70

// src: RTTI (.?AVCTooltip@panorama@@)
class CTooltip : public CPanel2D {
public:
    CTooltip(CPanel2D* pParent, const char* pszID) : CPanel2D(pParent, pszID) {
        m_bFlag20 = false;
        m_bFlag21 = false;
        SetVisibleState(false);
        if (g_pUIEngine) {
            g_pUIEngine->RegisterForUnhandledEvent(
                g_SymTooltipEvent,
                UtlMakeDelegate(this, &CTooltip::OnUnhandledEvent));
        }
    }

    CTooltip(IUIWindow* pParent, const char* pszID) : CPanel2D(pParent, pszID) {
        m_bFlag20 = false;
        m_bFlag21 = false;
        SetVisibleState(false);
        if (g_pUIEngine) {
            g_pUIEngine->RegisterForUnhandledEvent(
                g_SymTooltipEvent,
                UtlMakeDelegate(this, &CTooltip::OnUnhandledEvent));
        }
    }

    void SetVisibleState(bool bVisible); // src: client.dll:0xb763d0
    bool OnUnhandledEvent();             // src: client.dll:0xb760d0

    bool m_bFlag20;             // +0x20
    bool m_bFlag21;             // +0x21
    CPanelHandle m_hTarget;     // +0x24
};
static_assert(offsetof(CTooltip, m_hTarget) == 0x24, "m_hTarget");
static_assert(sizeof(CTooltip) == 0x30, "CTooltip size");

// src: RTTI (.?AVCTextTooltip@panorama@@)
class CTextTooltip : public CTooltip {
public:
    // src: RTTI (.?AVCTextTooltip@panorama@@) - client.dll:0xb758b0
    CTextTooltip(CPanel2D* pParent, const char* pszID, bool bLoadLayout);
    // src: RTTI (.?AVCTextTooltip@panorama@@) - client.dll:0xb759a0
    CTextTooltip(IUIWindow* pParent, const char* pszID, bool bLoadLayout);

    CLabel* m_pTextLabel; // +0x30
};
static_assert(offsetof(CTextTooltip, m_pTextLabel) == 0x30, "m_pTextLabel");

CTextTooltip::CTextTooltip(CPanel2D* pParent, const char* pszID, bool bLoadLayout)
    : CTooltip(pParent, pszID) {
    if (bLoadLayout) {
        m_pPanel->BLoadLayout("file://{resources}/layout/tooltip.xml", false, false);
        IUIPanel* pText = m_pPanel->FindChildInLayoutFile("Text");
        m_pTextLabel = pText ? static_cast<CLabel*>(pText->ClientPtr()) : nullptr;
    }
}

CTextTooltip::CTextTooltip(IUIWindow* pParent, const char* pszID, bool bLoadLayout)
    : CTooltip(pParent, pszID) {
    if (bLoadLayout) {
        m_pPanel->BLoadLayout("file://{resources}/layout/tooltip.xml", false, false);
        IUIPanel* pText = m_pPanel->FindChildInLayoutFile("Text");
        m_pTextLabel = pText ? static_cast<CLabel*>(pText->ClientPtr()) : nullptr;
    }
}

// =============================================================================
// 9-10. CCarousel target lookup twins (client.dll:0xb778e0, 0xb795e0)
// =============================================================================

class CCarouselIdString {
public:
    const char* m_pString;
    const char* Get() const { return m_pString; }
    void SetValue(const char* pszValue); // src: client.dll:0xbf6550
};
static_assert(sizeof(CCarouselIdString) == 0x08, "CCarouselIdString size");

class CCarouselNavBaseA : public CPanel2D {
public:
    CCarouselIdString m_strCarouselID; // +0x20

    void AttachCarousel(CCarousel* pCarousel); // src: client.dll:0xb78090

    // src: guess - resolves carousel panel by ID via dynamic_cast and attaches (client.dll:0xb778e0)
    bool ResolveCarousel();
};

class CCarouselNavBaseB : public CPanel2D {
public:
    CCarouselIdString m_strCarouselID; // +0x20

    void AttachCarousel(CCarousel* pCarousel); // src: client.dll:0xb796c0

    // src: guess - resolves carousel panel by ID via dynamic_cast and attaches (client.dll:0xb795e0)
    bool ResolveCarousel();
};

bool CCarouselNavBaseA::ResolveCarousel() {
    const char* pszID = m_strCarouselID.Get();
    if (!pszID || !pszID[0]) {
        return false;
    }
    IUIPanel* pParent = m_pPanel->GetParent();
    if (!pParent) {
        return false;
    }
    CPanel2D* pParent2D = static_cast<CPanel2D*>(pParent->ClientPtr());
    if (!pParent2D) {
        return false;
    }
    IUIPanel* pFound = pParent2D->m_pPanel->FindPanelInLayoutFile(pszID);
    if (!pFound) {
        return false;
    }
    CPanel2D* pFound2D = static_cast<CPanel2D*>(pFound->ClientPtr());
    if (!pFound2D) {
        return false;
    }
    CCarousel* pCarousel = dynamic_cast<CCarousel*>(pFound2D);
    if (pCarousel) {
        m_strCarouselID.SetValue("");
        AttachCarousel(pCarousel);
    }
    return false;
}

bool CCarouselNavBaseB::ResolveCarousel() {
    const char* pszID = m_strCarouselID.Get();
    if (!pszID || !pszID[0]) {
        return false;
    }
    IUIPanel* pParent = m_pPanel->GetParent();
    if (!pParent) {
        return false;
    }
    CPanel2D* pParent2D = static_cast<CPanel2D*>(pParent->ClientPtr());
    if (!pParent2D) {
        return false;
    }
    IUIPanel* pFound = pParent2D->m_pPanel->FindPanelInLayoutFile(pszID);
    if (!pFound) {
        return false;
    }
    CPanel2D* pFound2D = static_cast<CPanel2D*>(pFound->ClientPtr());
    if (!pFound2D) {
        return false;
    }
    CCarousel* pCarousel = dynamic_cast<CCarousel*>(pFound2D);
    if (pCarousel) {
        m_strCarouselID.SetValue("");
        AttachCarousel(pCarousel);
    }
    return false;
}

// =============================================================================
// 10. Selection panel clear-on-event handler (client.dll:0xb6d8e0, 153 B)
// =============================================================================
class CSelectionEventPanel : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x94]; // +0x20..+0xb4 // RULE-EXCEPTION: filler-member, opaque CTextEntry prefix before +0xb4
    int32_t m_nSelStart;        // +0xb4
    int32_t m_nSelEnd;          // +0xb8

    void DeleteSelection();              // src: client.dll:0xb68590
    void UpdateSelection(bool bNotify);  // src: client.dll:0xb69b00

    // src: guess - clears active selection when event targets self (client.dll:0xb6d8e0)
    bool OnClearSelectionEvent(const CPanelPtr<IUIPanel>& pPanel);
};
static_assert(offsetof(CSelectionEventPanel, m_nSelStart) == 0xb4, "m_nSelStart");
static_assert(offsetof(CSelectionEventPanel, m_nSelEnd) == 0xb8, "m_nSelEnd");

bool CSelectionEventPanel::OnClearSelectionEvent(const CPanelPtr<IUIPanel>& pPanel) {
    if (ToPanel2D(pPanel.Get()) == this) {
        if (m_nSelEnd != -1 && m_nSelStart != -1) {
            DeleteSelection();
            UpdateSelection(false);
        }
        return true;
    }
    return false;
}

// =============================================================================
// 11. Scaled length computation (client.dll:0xb628c0, 175 B)
// =============================================================================
class CScaledLengthPanel : public CPanel2D {
public:
    uint8_t m_OpaqueHead[0x20]; // +0x20..+0x40 // RULE-EXCEPTION: filler-member, opaque panel prefix before +0x40
    float m_flLengthValue;      // +0x40
    int32_t m_nLengthUnits;     // +0x44

    float ResolveLength(float flContainer) const {
        float flVal = m_flLengthValue;
        if (m_nLengthUnits == 2) {
            flVal = (flVal * flContainer) * 0.01f;
        }
        return flVal;
    }

    // src: guess - converts configured length to scaled UI units (client.dll:0xb628c0)
    float ComputeScaledLength(float flWidth, float flHeight);
};
static_assert(offsetof(CScaledLengthPanel, m_flLengthValue) == 0x40, "m_flLengthValue");
static_assert(offsetof(CScaledLengthPanel, m_nLengthUnits) == 0x44, "m_nLengthUnits");

float CScaledLengthPanel::ComputeScaledLength(float flWidth, float flHeight) {
    if (m_nLengthUnits == 0 || m_nLengthUnits == 3 || m_nLengthUnits == 4) {
        return 0.0f;
    }
    if (m_nLengthUnits == 5) {
        float flScale = m_pPanel->GetActualUIScaleY();
        return ResolveLength(flHeight) * flScale;
    }
    float flScale = m_pPanel->GetActualUIScaleX();
    return ResolveLength(flWidth) * flScale;
}

} // namespace panorama
