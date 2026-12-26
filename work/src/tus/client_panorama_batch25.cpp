// Reconstructed Source 2 client.dll panorama CPanel2D factories/ctors batch 25 (gem-w1, r19)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

void* operator new(size_t nSize); // src: client.dll:0x8d90d0

struct IMemAlloc {
    virtual void v00() = 0;
    virtual void* Alloc(size_t nSize) = 0; // slot 1 (+0x08)
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: client.dll:0xc89748 (imp:tier0.dll!g_pMemAlloc)

inline void* operator new(size_t nSize, IMemAlloc* pAlloc) noexcept {
    return pAlloc->Alloc(nSize);
}
inline void operator delete(void*, IMemAlloc*) noexcept {}

namespace panorama {

struct PanelHandle_t {
    uint32_t m_nLow;
    uint32_t m_nHigh;
};
extern PanelHandle_t g_InvalidPanelHandle; // src: client.dll:0x1052a50

struct UIEventSymbol_t {
    uint16_t m_nId;
};

struct UIDelegate_t {
    void* m_pObj;
    void* m_pFn;
};

struct CUtlStringLite {
    char* m_pString;
    void Set(const char* pText); // src: client.dll:0xbf7c40
    CUtlStringLite() : m_pString(nullptr) {}
};

class IUIPanel;
class CPanel2D;

class IUIPanelClient {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual CPanel2D* GetPanel() = 0; // slot 7 (+0x38)
};

class IUIPanel {
public:
    virtual void v00() = 0; // +0x00
    virtual void v01() = 0; // +0x08
    virtual void v02() = 0; // +0x10
    virtual void v03() = 0; // +0x18
    virtual void v04() = 0; // +0x20
    virtual void v05() = 0; // +0x28
    virtual void v06() = 0; // +0x30
    virtual void v07() = 0; // +0x38
    virtual void v08() = 0; // +0x40
    virtual void v09() = 0; // +0x48
    virtual void v10() = 0; // +0x50
    virtual void v11() = 0; // +0x58
    virtual void LoadLayout(const char* pszPath, bool bOverride, bool bCreateNew) = 0; // slot 12 (+0x60)
    virtual void LoadLayoutB(const char* pszPath, bool bOverride, bool bCreateNew) = 0; // slot 13 (+0x68)
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0;
    virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0;
    virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0;
    virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0; virtual void v40() = 0;
    virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0;
    virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0;
    virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0;
    virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0;
    virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0; virtual void v60() = 0;
    virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0;
    virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0; virtual void v68() = 0;
    virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0;
    virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0; virtual void v76() = 0;
    virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0; virtual void v80() = 0;
    virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0; virtual void v84() = 0;
    virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0; virtual void v88() = 0;
    virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0;
    virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0;
    virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0; virtual void v100() = 0;
    virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0;
    virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0;
    virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0;
    virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0; virtual void v116() = 0;
    virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0; virtual void v120() = 0;
    virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0;
    virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0; virtual void v128() = 0;
    virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0; virtual void v132() = 0;
    virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void AddClass(const char* pszClass) = 0; // slot 136 (+0x440)
    virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0; virtual void v140() = 0;
    virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0; virtual void v144() = 0;
    virtual void v145() = 0; virtual void v146() = 0; virtual void v147() = 0; virtual void v148() = 0;
    virtual void v149() = 0; virtual void v150() = 0; virtual void v151() = 0; virtual void v152() = 0;
    virtual void v153() = 0; virtual void v154() = 0; virtual void v155() = 0; virtual void v156() = 0;
    virtual void v157() = 0; virtual void v158() = 0; virtual void v159() = 0; virtual void v160() = 0;
    virtual void v161() = 0; virtual void v162() = 0; virtual void v163() = 0; virtual void v164() = 0;
    virtual void v165() = 0;
    virtual void SetFlag530(bool bVal) = 0; // slot 166 (+0x530)
};

class IUIEngine {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0;
    virtual const PanelHandle_t* GetPanelHandle(PanelHandle_t* pOut, IUIPanel* pPanel) = 0; // slot 34 (+0x110)
    virtual void* LookupPanel(const PanelHandle_t* pHandle) = 0; // slot 35 (+0x118)
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void RegisterEventHandler(const UIEventSymbol_t& sym, void* pPanel, const UIDelegate_t& del) = 0; // slot 40 (+0x140)
    virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0;
    virtual void RegisterEventHandlerB(const UIEventSymbol_t& sym, const UIDelegate_t& del) = 0; // slot 45 (+0x168)
};
extern IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

class CPanel2D {
public:
    CPanel2D(CPanel2D* pParent, const char* pszID); // src: client.dll:0xaf5d30
    virtual IUIPanel* GetPanel();                   // slot 0 (client.dll:0x908f0)
    virtual void v01();                             // slot 1 (client.dll:0xc3170)
    virtual ~CPanel2D();                            // slot 2
    IUIPanel* m_pPanel;       // +0x08
    uint8_t m_Opaque10[0x10]; // +0x10 // RULE-EXCEPTION: filler-member, opaque panel base
};

struct CPanelPtr {
    PanelHandle_t m_Handle;
    CPanelPtr() : m_Handle(g_InvalidPanelHandle) {}
    explicit CPanelPtr(CPanel2D* pPanel) {
        IUIPanel* pUI = pPanel ? pPanel->GetPanel() : nullptr;
        if (pUI) {
            PanelHandle_t tmp;
            m_Handle = *g_pUIEngine->GetPanelHandle(&tmp, pUI);
        } else {
            m_Handle = g_InvalidPanelHandle;
        }
    }
};

struct CUIScheduledCallback {
    double m_flTime;         // +0x00
    int32_t m_nId;           // +0x08
    UIDelegate_t m_Delegate; // +0x10
    CUIScheduledCallback(const UIDelegate_t& del); // src: client.dll:0xb63a70
    void Schedule(double flDelay);                 // src: client.dll:0xb63b30
};
static_assert(sizeof(CUIScheduledCallback) == 0x20, "CUIScheduledCallback size");

struct CDebugStyleLessFunc {
    uint8_t m_bUnused;
    CDebugStyleLessFunc() {}
};

struct CDebugStyleMapLite {
    CDebugStyleLessFunc m_Less; // +0x00 (byte copy from temp at +0x50 in owner)
    void* m_pMemory;            // +0x08
    int32_t m_nAlloc;           // +0x10
    int32_t m_nGrow;            // +0x14
    int32_t m_nRoot;            // +0x18
    int32_t m_nCount;           // +0x1c
    int32_t m_nFirstFree;       // +0x20
    int32_t m_nLastAlloc;       // +0x24
    void* m_pElements;          // +0x28

    explicit CDebugStyleMapLite(const CDebugStyleLessFunc& less)
        : m_Less(less)
        , m_pMemory(nullptr)
        , m_nAlloc(0)
        , m_nGrow(0)
        , m_nRoot(-1)
        , m_nCount(0)
        , m_nFirstFree(-1)
        , m_nLastAlloc(-1)
        , m_pElements(nullptr) {}
};
static_assert(sizeof(CDebugStyleMapLite) == 0x30, "CDebugStyleMapLite size");

// =============================================================================
// 1. panorama::CreateDebugPanelComputed (client.dll:0xb90a10, 284 B)
// =============================================================================
extern UIEventSymbol_t g_SymDebugComputed; // src: client.dll:0x104ba00
extern void OnDebugPanelComputedTimer();   // src: client.dll:0xb8e560
extern void OnDebugPanelComputedEvent();   // src: client.dll:0xb91110

class CDebugPanelComputed : public CPanel2D {
public:
    CPanelPtr m_hTarget;             // +0x20
    CUIScheduledCallback m_Timer;    // +0x28
    uint8_t m_bFlag48;               // +0x48
    CDebugStyleMapLite m_StyleMap;   // +0x50
    uint8_t m_Opaque80[0xb8];        // +0x80 // RULE-EXCEPTION: filler-member, opaque debug panel tail

    ~CDebugPanelComputed() override;

    CDebugPanelComputed(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID)
        , m_Timer(UIDelegate_t{ this, reinterpret_cast<void*>(&OnDebugPanelComputedTimer) })
        , m_StyleMap(CDebugStyleLessFunc()) {
        m_bFlag48 = 0;
        if (g_pUIEngine) {
            UIDelegate_t del = { this, reinterpret_cast<void*>(&OnDebugPanelComputedEvent) };
            UIEventSymbol_t sym = g_SymDebugComputed;
            g_pUIEngine->RegisterEventHandlerB(sym, del);
        }
        m_Timer.Schedule(50000.0);
    }
};
static_assert(sizeof(CDebugPanelComputed) == 0x138, "CDebugPanelComputed size");

// src: RTTI (.?AVCDebugPanelComputed@panorama@@ at client.dll:0xcd66d0)
CDebugPanelComputed* CreateDebugPanelComputed(const char* pszID, IUIPanelClient* pParent) {
    return new CDebugPanelComputed(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 2. CreateCustomLayoutPanel (client.dll:0x93b860, 207 B)
// =============================================================================
class CUI_CustomLayoutPanel : public CPanel2D {
public:
    CPanelPtr m_hPanel;     // +0x20
    void* m_pPtr28;         // +0x28
    void* m_pPtr30;         // +0x30
    uint32_t m_nVal38;      // +0x38
    void* m_pPtr40;         // +0x40
    void* m_pPtr48;         // +0x48

    ~CUI_CustomLayoutPanel() override;

    CUI_CustomLayoutPanel(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID)
        , m_hPanel(this)
        , m_pPtr28(nullptr) {
        m_pPtr30 = nullptr;
        m_nVal38 = 0;
        m_pPtr40 = nullptr;
        m_pPtr48 = nullptr;
    }
};
static_assert(sizeof(CUI_CustomLayoutPanel) == 0x50, "CUI_CustomLayoutPanel size");

// src: RTTI (.?AVCUI_CustomLayoutPanel@@ at client.dll:0xebcda0)
CUI_CustomLayoutPanel* CreateCustomLayoutPanel(const char* pszID, IUIPanelClient* pParent) {
    return new (g_pMemAlloc) CUI_CustomLayoutPanel(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 3. CreateTooltipContents (client.dll:0x9456f0, 225 B)
// =============================================================================
class CUI_TooltipContents : public CUI_CustomLayoutPanel {
public:
    void* m_pPtr50; // +0x50

    ~CUI_TooltipContents() override;

    CUI_TooltipContents(CPanel2D* pParent, const char* pszID)
        : CUI_CustomLayoutPanel(pParent, pszID)
        , m_pPtr50(nullptr) {}
};
static_assert(sizeof(CUI_TooltipContents) == 0x58, "CUI_TooltipContents size");

// src: RTTI (.?AVCUI_TooltipContents@@ at client.dll:0xebb578)
CUI_TooltipContents* CreateTooltipContents(const char* pszID, IUIPanelClient* pParent) {
    return new (g_pMemAlloc) CUI_TooltipContents(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 4. CUI_Popup::CUI_Popup (client.dll:0x93f200, 293 B)
// =============================================================================
extern UIEventSymbol_t g_SymPopupEvt1; // src: client.dll:0x10c9cb8
extern UIEventSymbol_t g_SymPopupEvt2; // src: client.dll:0x10c9bdc
extern void OnPopupEvent1();           // src: client.dll:0x93f570
extern void OnPopupEvent2();           // src: client.dll:0x93f590

class CUI_Popup : public CPanel2D {
public:
    CPanelPtr m_hTarget; // +0x20
    uint32_t m_nVal28;   // +0x28
    void* m_pPtr30;      // +0x30
    void* m_pPtr38;      // +0x38
    uint16_t m_nVal40;   // +0x40
    void* m_pPtr48;      // +0x48
    uint32_t m_nVal50;   // +0x50

    ~CUI_Popup() override;

    // src: RTTI (.?AVCUI_Popup@@ at client.dll:0xebc380)
    CUI_Popup(CPanel2D* pParent, const char* pszID, CPanel2D* pTarget);
};
static_assert(sizeof(CUI_Popup) == 0x58, "CUI_Popup size");

CUI_Popup::CUI_Popup(CPanel2D* pParent, const char* pszID, CPanel2D* pTarget)
    : CPanel2D(pParent, pszID)
    , m_hTarget(pTarget)
    , m_nVal28(0)
    , m_pPtr30(nullptr)
    , m_pPtr38(nullptr)
    , m_nVal40(0)
    , m_pPtr48(nullptr)
    , m_nVal50(0) {
    m_pPanel->SetFlag530(true);
    m_pPanel->AddClass("Hidden");
    m_pPanel->SetFlag530(true);
    m_pPanel->AddClass("Hidden");
    if (g_pUIEngine) {
        UIDelegate_t d1 = { this, reinterpret_cast<void*>(&OnPopupEvent1) };
        UIEventSymbol_t s1 = g_SymPopupEvt1;
        g_pUIEngine->RegisterEventHandler(s1, this, d1);
    }
    if (g_pUIEngine) {
        UIDelegate_t d2 = { this, reinterpret_cast<void*>(&OnPopupEvent2) };
        UIEventSymbol_t s2 = g_SymPopupEvt2;
        g_pUIEngine->RegisterEventHandler(s2, this, d2);
    }
}

// =============================================================================
// 5. CreateDAC_UI_AchievementPanel (client.dll:0x09f200, 260 B)
// =============================================================================
extern UIEventSymbol_t g_SymAchievementEvt; // src: client.dll:0x10a85d0
extern void OnAchievementEvent();           // src: client.dll:0xa0050

class CDAC_UI_AchievementPanel : public CPanel2D {
public:
    uint32_t m_nVal20;      // +0x20
    uint16_t m_nVal24;      // +0x24
    void* m_pPtr28;         // +0x28
    struct SSub30 {
        uint32_t m_nVal;
        uint8_t m_bFlag;
    };
    SSub30 m_Sub30;         // +0x30
    uint16_t m_nVal38;      // +0x38
    CUtlStringLite m_sName; // +0x40

    ~CDAC_UI_AchievementPanel() override;

    CDAC_UI_AchievementPanel(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID) {
        m_sName.Set("");
        m_nVal20 = 0;
        m_nVal24 = 0;
        m_pPtr28 = nullptr;
        m_Sub30.m_nVal = 0;
        m_Sub30.m_bFlag = 0;
        m_nVal38 = 0;
        m_pPanel->LoadLayoutB("file://{resources}/layout/dac_ui_achievement_panel.xml", false, false);
        if (g_pUIEngine) {
            UIDelegate_t del = { this, reinterpret_cast<void*>(&OnAchievementEvent) };
            UIEventSymbol_t sym = g_SymAchievementEvt;
            g_pUIEngine->RegisterEventHandler(sym, this, del);
        }
    }
};
static_assert(sizeof(CDAC_UI_AchievementPanel) == 0x48, "CDAC_UI_AchievementPanel size");

// src: RTTI (.?AVCDAC_UI_AchievementPanel@@ at client.dll:0xd0d848)
CDAC_UI_AchievementPanel* CreateDAC_UI_AchievementPanel(const char* pszID, IUIPanelClient* pParent) {
    return new (g_pMemAlloc) CDAC_UI_AchievementPanel(pParent ? pParent->GetPanel() : nullptr, pszID);
}

} // namespace panorama
