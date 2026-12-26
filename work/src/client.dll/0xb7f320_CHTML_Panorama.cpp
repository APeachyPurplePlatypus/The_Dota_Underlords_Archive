// src: RTTI (.?AVCHTML@panorama@@ in client.dll; str "MousePanning" @ 0xcd54b0,
//      str "CHTML::Paint" @ 0xcd5490, str "PanoramaUI" @ 0xd00b10;
//      imp:tier0.dll!Plat_FloatTime, g_VProfCurrentProfile, ?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z, ?ExitScope@CVProfile@@QEAAXXZ;
//      f64 2.0 @ 0xececb8; f32 0.01f @ 0xece9dc; f32 1.0f @ 0xeceb48)
// Reconstructed Source 2 panorama::CHTML straight-line methods (12 RVAs in client.dll):
//   OnHTMLChar (0xb7f320, 56 B), OnHTMLString (0xb7f360, 93 B),
//   OnGamePadAnalog (0xb80190, 67 B, slot 13), OnGamePadDown (0xb80520, 67 B, slot 11),
//   CloseContextMenu (0xb824e0, 79 B), OnMouseDoubleClick (0xb83650, 124 B),
//   OnMouseUp (0xb83c90, 252 B), OnMouseWheel (0xb840d0, 255 B),
//   ShowContextMenu (0xb84390, 140 B), Paint (0xb84810, 210 B),
//   ScrollToPercentHorizontal (0xb859b0, 103 B), ScrollToPercentVertical (0xb85a20, 103 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) double Plat_FloatTime();

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pszName, int detailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_OpaqueVProfHeader[0x1020]; // RULE-EXCEPTION: filler-member, opaque tier0 CVProfile layout before m_enabled (+0x1020)
    int32_t m_enabled;                   // +0x1020
};
static_assert(offsetof(CVProfile, m_enabled) == 0x1020, "CVProfile::m_enabled offset");

extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;
extern int32_t g_nHTMLPaintCounter; // src: client.dll:0x1123a30

namespace panorama {

struct KeyData_t {
    uint8_t m_OpaqueKeyHeader[9]; // +0x00..+0x09 // RULE-EXCEPTION: filler-member, opaque Panorama KeyData_t prefix before m_bFromHTML (+0x09)
    bool m_bFromHTML;             // +0x09
    uint32_t m_unCode;            // +0x0c
    uint32_t m_unModifiers;       // +0x10
};
static_assert(sizeof(KeyData_t) == 0x14, "KeyData_t size");

struct MouseData_t {
    uint32_t m_nEventType;        // +0x00
    int32_t m_nButton;            // +0x04
    uint8_t m_nModifiers;         // +0x08
    uint8_t m_OpaqueMouseData[7]; // +0x09..+0x10 // RULE-EXCEPTION: filler-member, opaque Panorama MouseData_t fields before m_nWheelDelta (+0x10)
    int32_t m_nWheelDelta;        // +0x10
};
static_assert(offsetof(MouseData_t, m_nButton) == 0x04, "MouseData_t::m_nButton offset");
static_assert(offsetof(MouseData_t, m_nModifiers) == 0x08, "MouseData_t::m_nModifiers offset");
static_assert(offsetof(MouseData_t, m_nWheelDelta) == 0x10, "MouseData_t::m_nWheelDelta offset");

struct GamePadData_t;
struct FocusEvent_t;

class IHTMLBrowser {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void MouseUp(uint32_t unBrowserHandle, int32_t nButton);          // slot 13 (+0x68)
    virtual void v14();
    virtual void MouseDoubleClick(uint32_t unBrowserHandle, int32_t nButton); // slot 15 (+0x78)
    virtual void v16();
    virtual void MouseWheel(uint32_t unBrowserHandle, int32_t nDelta);        // slot 17 (+0x88)
};

class IHTMLUIEngine {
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
    virtual void v76();
    virtual IHTMLBrowser* GetHTMLBrowser(); // slot 77 (+0x268)
};

extern IHTMLUIEngine* g_pHTMLUIEngine; // src: client.dll:0x1121670

class IHTMLUIPanel {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void SetVisible(bool bVisible); // slot 29 (+0xe8)
    virtual bool BIsVisible();              // slot 30 (+0xf0)
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
    virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78();
    virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82();
    virtual void v83(); virtual void v84(); virtual void v85(); virtual void v86();
    virtual void v87(); virtual void v88(); virtual void v89(); virtual void v90();
    virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98();
    virtual void v99(); virtual void v100(); virtual void v101(); virtual void v102();
    virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106();
    virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110();
    virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118();
    virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122();
    virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126();
    virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130();
    virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138();
    virtual void v139();
    virtual void RemoveClass(const char* pszClass); // slot 140 (+0x460)
    virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148();
    virtual void v149(); virtual void v150(); virtual void v151(); virtual void v152();
    virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156();
    virtual void v157(); virtual void v158(); virtual void v159(); virtual void v160();
    virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164();
    virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168();
    virtual void v169(); virtual void v170(); virtual void v171(); virtual void v172();
    virtual void v173(); virtual void v174(); virtual void v175(); virtual void v176();
    virtual void v177(); virtual void v178(); virtual void v179(); virtual void v180();
    virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184();
    virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188();
    virtual void v189(); virtual void v190(); virtual void v191(); virtual void v192();
    virtual void v193(); virtual void v194(); virtual void v195(); virtual void v196();
    virtual void v197(); virtual void v198(); virtual void v199(); virtual void v200();
    virtual void v201(); virtual void v202(); virtual void v203(); virtual void v204();
    virtual void v205(); virtual void v206(); virtual void v207(); virtual void v208();
    virtual void v209(); virtual void v210(); virtual void v211(); virtual void v212();
    virtual void v213(); virtual void v214(); virtual void v215(); virtual void v216();
    virtual void v217(); virtual void v218(); virtual void v219(); virtual void v220();
    virtual void v221(); virtual void v222(); virtual void v223(); virtual void v224();
    virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228();
    virtual void v229(); virtual void v230(); virtual void v231();
    virtual void PaintPanel(bool bForce); // slot 232 (+0x740)
};

class CHTMLPanel2DBase {
public:
    IHTMLUIPanel* m_pPanel; // +0x08
    void* m_pLayoutContext; // +0x10
    void* m_pStyleContext;  // +0x18

    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual bool OnKeyDown(const KeyData_t& code);             // slot 8 (+0x40)
    virtual bool OnKeyUp(const KeyData_t& code);               // slot 9 (+0x48)
    virtual bool OnKeyTyped(const KeyData_t& code);            // slot 10 (+0x50)
    virtual bool OnGamePadDown(const GamePadData_t& code);     // slot 11 (+0x58)
    virtual bool OnGamePadUp(const GamePadData_t& code);       // slot 12 (+0x60)
    virtual bool OnGamePadAnalog(const GamePadData_t& code);   // slot 13 (+0x68)
    virtual bool OnMouseDown(const MouseData_t& code);         // slot 14 (+0x70)
    virtual bool OnMouseUp(const MouseData_t& code);           // slot 15 (+0x78)
    virtual bool OnMouseDoubleClick(const MouseData_t& code);  // slot 16 (+0x80)
    virtual bool OnMouseTripleClick(const MouseData_t& code);  // slot 17 (+0x88)
    virtual bool OnMouseWheel(const MouseData_t& code);        // slot 18 (+0x90)
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46();
    virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56();
    virtual void DeleteAsync(int32_t nMode); // slot 57 (+0x1c8)
    virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61();
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73();
    virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77();
    virtual void v78();
    virtual void ShowPopup(); // slot 79 (+0x278)
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93();
    virtual void CloseContextMenu(); // slot 94 (+0x2f0)
};
static_assert(sizeof(CHTMLPanel2DBase) == 0x20, "CHTMLPanel2DBase size");

class CHTML;

class CHTMLPopupPanel : public CHTMLPanel2DBase {
public:
    uint8_t m_OpaquePopupData[0x18]; // +0x20..+0x38 // RULE-EXCEPTION: filler-member, opaque CHTMLPopupPanel body (sizeof 0x38)

    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0
    CHTMLPopupPanel(CHTML* pParent, const char* pszID, bool bModal); // src: client.dll:0xb758b0
    void InitPopup(const char* pszURL, int32_t nMode);               // src: client.dll:0xb763b0
};
static_assert(sizeof(CHTMLPopupPanel) == 0x38, "CHTMLPopupPanel size");

class IHTMLResponses {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual void OnHTMLChar(const uint32_t* pCode);                    // slot 9 (+0x48)
    virtual void OnHTMLString(const uint32_t* pCodes, size_t nCount);
};

struct HTMLPanningEventTag {};
extern void DispatchHTMLPanningEnded(HTMLPanningEventTag tag, CHTML* pHTML); // src: client.dll:0xb7a750

class CHTML : public CHTMLPanel2DBase, public IHTMLResponses {
public:
    uint8_t m_OpaqueHTMLHeader[0x3d0];  // +0x28..+0x3f8 // RULE-EXCEPTION: filler-member, opaque CHTML panel state before m_flScrollY (+0x3f8)
    float m_flScrollY;                  // +0x3f8
    uint8_t m_OpaqueHTMLScrollGap[0x14];// +0x3fc..+0x410 // RULE-EXCEPTION: filler-member, opaque CHTML scroll metrics before m_flScrollX (+0x410)
    float m_flScrollX;                  // +0x410
    uint8_t m_OpaqueHTMLDimGap1[0x1c];  // +0x414..+0x430 // RULE-EXCEPTION: filler-member, opaque CHTML layout state before m_nContentWidth (+0x430)
    int32_t m_nContentWidth;            // +0x430
    uint8_t m_OpaqueHTMLDimGap2[0x10];  // +0x434..+0x444 // RULE-EXCEPTION: filler-member, opaque CHTML layout state before m_nContentHeight (+0x444)
    int32_t m_nContentHeight;           // +0x444
    uint8_t m_OpaqueHTMLTimeGap[0x40];  // +0x448..+0x488 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_flIgnoreInputUntil (+0x488)
    double m_flIgnoreInputUntil;        // +0x488
    uint8_t m_OpaqueHTMLViewGap[0x0c];  // +0x490..+0x49c // RULE-EXCEPTION: filler-member, opaque CHTML state before m_nViewportWidth (+0x49c)
    int32_t m_nViewportWidth;           // +0x49c
    int32_t m_nViewportHeight;          // +0x4a0
    CHTMLPanel2DBase* m_pVertScrollBar; // +0x4a8
    CHTMLPanel2DBase* m_pHorizScrollBar;// +0x4b0
    uint8_t m_OpaqueHTMLMid1[0x1f];     // +0x4b8..+0x4d7 // RULE-EXCEPTION: filler-member, opaque CHTML state between scrollbars and m_bMousePanning (+0x4d7)
    bool m_bMousePanning;               // +0x4d7
    uint8_t m_OpaqueHTMLMid2[0x81];     // +0x4d8..+0x559 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_bMouseDown (+0x559)
    bool m_bMouseDown;                  // +0x559
    uint8_t m_OpaqueHTMLMid3[0x06];     // +0x55a..+0x560 // RULE-EXCEPTION: filler-member, opaque CHTML padding/flags before m_pPopupPanel (+0x560)
    CHTMLPopupPanel* m_pPopupPanel;     // +0x560
    bool m_bCharTyped;                  // +0x568 (+0x548 from IHTMLResponses)
    uint8_t m_OpaqueHTMLMid4[0x03];     // +0x569..+0x56c // RULE-EXCEPTION: filler-member, opaque CHTML alignment/flags before m_unBrowserHandle (+0x56c)
    uint32_t m_unBrowserHandle;         // +0x56c
    uint8_t m_OpaqueHTMLTail[0x160];    // +0x570..+0x6d0 // RULE-EXCEPTION: filler-member, opaque CHTML state before m_bUseCustomWheel (+0x6d0)
    bool m_bUseCustomWheel;             // +0x6d0

    bool HandleHTMLGamePadAnalog(const GamePadData_t& code, bool* pbResult); // guess: name, src: client.dll:0xb80360
    bool HandleHTMLGamePadDown(const GamePadData_t& code, bool* pbResult);   // guess: name, src: client.dll:0xb807f0
    void AdjustZoom(float flDelta, bool bAbsolute);                // src: client.dll:0xb7f1f0
    void ScrollBy(bool bHorizontal, float flDelta, float flZero, bool bImmediate, void* pUnused); // src: client.dll:0xb85570
    void PaintBase();                                              // src: client.dll:0x074100

    virtual void OnHTMLChar(const uint32_t* pCode) override;
    virtual void OnHTMLString(const uint32_t* pCodes, size_t nCount) override;
    virtual bool OnGamePadDown(const GamePadData_t& code) override;
    virtual bool OnGamePadAnalog(const GamePadData_t& code) override;
    virtual void CloseContextMenu() override;
    virtual bool OnMouseDoubleClick(const MouseData_t& code) override;
    virtual bool OnMouseUp(const MouseData_t& code) override;
    virtual bool OnMouseWheel(const MouseData_t& code) override;
    void ShowContextMenu(const char* pszURL);
    void Paint();
    void ScrollToPercentHorizontal(float flPct);
    void ScrollToPercentVertical(float flPct);
};
static_assert(offsetof(CHTML, m_flScrollY) == 0x3f8, "m_flScrollY offset");
static_assert(offsetof(CHTML, m_flScrollX) == 0x410, "m_flScrollX offset");
static_assert(offsetof(CHTML, m_nContentWidth) == 0x430, "m_nContentWidth offset");
static_assert(offsetof(CHTML, m_nContentHeight) == 0x444, "m_nContentHeight offset");
static_assert(offsetof(CHTML, m_flIgnoreInputUntil) == 0x488, "m_flIgnoreInputUntil offset");
static_assert(offsetof(CHTML, m_nViewportWidth) == 0x49c, "m_nViewportWidth offset");
static_assert(offsetof(CHTML, m_pVertScrollBar) == 0x4a8, "m_pVertScrollBar offset");
static_assert(offsetof(CHTML, m_pHorizScrollBar) == 0x4b0, "m_pHorizScrollBar offset");
static_assert(offsetof(CHTML, m_bMousePanning) == 0x4d7, "m_bMousePanning offset");
static_assert(offsetof(CHTML, m_bMouseDown) == 0x559, "m_bMouseDown offset");
static_assert(offsetof(CHTML, m_pPopupPanel) == 0x560, "m_pPopupPanel offset");
static_assert(offsetof(CHTML, m_bCharTyped) == 0x568, "m_bCharTyped offset");
static_assert(offsetof(CHTML, m_unBrowserHandle) == 0x56c, "m_unBrowserHandle offset");
static_assert(offsetof(CHTML, m_bUseCustomWheel) == 0x6d0, "m_bUseCustomWheel offset");

// client.dll:0xb7f320 (56 B)
void CHTML::OnHTMLChar(const uint32_t* pCode) {
    m_bCharTyped = true;
    KeyData_t keyData = {};
    keyData.m_bFromHTML = true;
    keyData.m_unCode = *pCode;
    OnKeyTyped(keyData);
}

// client.dll:0xb7f360 (93 B)
void CHTML::OnHTMLString(const uint32_t* pCodes, size_t nCount) {
    for (uint32_t i = 0; i < nCount; ++i) {
        OnHTMLChar(&pCodes[i]);
    }
}

// client.dll:0xb80190 (67 B)
bool CHTML::OnGamePadAnalog(const GamePadData_t& code) {
    {
        bool bResult;
        if (HandleHTMLGamePadAnalog(code, &bResult)) {
            return bResult;
        }
    }
    return CHTMLPanel2DBase::OnGamePadAnalog(code);
}

// client.dll:0xb80520 (67 B)
bool CHTML::OnGamePadDown(const GamePadData_t& code) {
    {
        bool bResult;
        if (HandleHTMLGamePadDown(code, &bResult)) {
            return bResult;
        }
    }
    return CHTMLPanel2DBase::OnGamePadDown(code);
}

// client.dll:0xb824e0 (79 B)
void CHTML::CloseContextMenu() {
    if (m_pPopupPanel) {
        m_pPopupPanel->m_pPanel->SetVisible(false);
        if (m_pPopupPanel) {
            m_pPopupPanel->DeleteAsync(1);
        }
        m_pPopupPanel = nullptr;
    }
}

// client.dll:0xb83650 (124 B)
bool CHTML::OnMouseDoubleClick(const MouseData_t& code) {
    if (m_flIgnoreInputUntil + 2.0 >= Plat_FloatTime()) {
        return false;
    }
    if (g_pHTMLUIEngine->GetHTMLBrowser()) {
        g_pHTMLUIEngine->GetHTMLBrowser()->MouseDoubleClick(m_unBrowserHandle, code.m_nButton);
    }
    return false;
}

// client.dll:0xb83c90 (252 B)
bool CHTML::OnMouseUp(const MouseData_t& code) {
    if (!(m_flIgnoreInputUntil + 2.0 >= Plat_FloatTime())) {
        if (code.m_nButton == 2 && m_bMousePanning && m_bMouseDown) {
            m_bMousePanning = false;
            m_pPanel->RemoveClass("MousePanning");
            HTMLPanningEventTag tag;
            DispatchHTMLPanningEnded(tag, this);
            m_bMouseDown = false;
            return code.m_nButton != 1;
        }
        if (g_pHTMLUIEngine->GetHTMLBrowser()) {
            g_pHTMLUIEngine->GetHTMLBrowser()->MouseUp(m_unBrowserHandle, code.m_nButton);
        }
        m_bMouseDown = false;
        return code.m_nButton != 1;
    }
    return false;
}

// client.dll:0xb840d0 (255 B)
bool CHTML::OnMouseWheel(const MouseData_t& code) {
    if (m_flIgnoreInputUntil + 2.0 >= Plat_FloatTime()) {
        return false;
    }
    if (!m_bUseCustomWheel) {
        if (g_pHTMLUIEngine->GetHTMLBrowser()) {
            g_pHTMLUIEngine->GetHTMLBrowser()->MouseWheel(m_unBrowserHandle, code.m_nWheelDelta * 10);
        }
        return false;
    }
    if ((code.m_nModifiers & 3) != 0) {
        AdjustZoom(static_cast<float>(code.m_nWheelDelta) * 0.01f, false);
        return false;
    }
    ScrollBy(false, static_cast<float>(code.m_nWheelDelta * -50), 0.0f, false, nullptr);
    return false;
}

// client.dll:0xb84390 (140 B)
void CHTML::ShowContextMenu(const char* pszURL) {
    if (m_pPopupPanel) {
        CloseContextMenu();
    }
    m_pPopupPanel = new CHTMLPopupPanel(this, nullptr, true);
    m_pPopupPanel->InitPopup(pszURL, 1);
    m_pPopupPanel->ShowPopup();
    m_pPopupPanel->m_pPanel->SetVisible(true);
}

// client.dll:0xb84810 (210 B)
void CHTML::Paint() {
    int32_t bVProf = g_VProfCurrentProfile.m_enabled;
    if (bVProf) {
        g_VProfCurrentProfile.EnterScope("CHTML::Paint", 0, "PanoramaUI", false, 4);
    }
    ++g_nHTMLPaintCounter;
    PaintBase();
    if (m_pVertScrollBar && m_pVertScrollBar->m_pPanel->BIsVisible()) {
        m_pVertScrollBar->m_pPanel->PaintPanel(false);
    }
    if (m_pHorizScrollBar && m_pHorizScrollBar->m_pPanel->BIsVisible()) {
        m_pHorizScrollBar->m_pPanel->PaintPanel(false);
    }
    if (bVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}

// client.dll:0xb859b0 (103 B)
void CHTML::ScrollToPercentHorizontal(float flPct) {
    if (flPct > 1.0f) {
        return;
    }
    if (flPct >= 0.0f) {
        int32_t nHalf = m_nViewportWidth / 2;
        float flTarget = static_cast<float>(m_nContentWidth + nHalf) * flPct - static_cast<float>(nHalf) - m_flScrollX;
        ScrollBy(true, flTarget, 0.0f, false, nullptr);
    }
}

// client.dll:0xb85a20 (103 B)
void CHTML::ScrollToPercentVertical(float flPct) {
    if (flPct > 1.0f) {
        return;
    }
    if (flPct >= 0.0f) {
        int32_t nHalf = m_nViewportHeight / 2;
        float flTarget = static_cast<float>(m_nContentHeight + nHalf) * flPct - static_cast<float>(nHalf) - m_flScrollY;
        ScrollBy(false, flTarget, 0.0f, false, nullptr);
    }
}

} // namespace panorama
