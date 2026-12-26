// Reconstructed Source 2 client.dll panorama/UI CPanel2D factories batch 26 (gem-w1, r19)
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
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void LoadLayout(const char* pszPath, bool bOverride, bool bCreateNew) = 0; // slot 12 (+0x60)
    virtual void LoadLayoutB(const char* pszPath, bool bOverride, bool bCreateNew) = 0; // slot 13 (+0x68)
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0; virtual void v21() = 0;
    virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0;
    virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v40() = 0; virtual void v41() = 0;
    virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0; virtual void v45() = 0;
    virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0; virtual void v49() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0;
    virtual void v58() = 0; virtual void v59() = 0; virtual void v60() = 0; virtual void v61() = 0;
    virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0; virtual void v65() = 0;
    virtual void v66() = 0; virtual void v67() = 0; virtual void v68() = 0; virtual void v69() = 0;
    virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0;
    virtual void v74() = 0; virtual void v75() = 0; virtual void v76() = 0; virtual void v77() = 0;
    virtual void v78() = 0; virtual void v79() = 0; virtual void v80() = 0; virtual void v81() = 0;
    virtual void v82() = 0; virtual void v83() = 0; virtual void v84() = 0; virtual void v85() = 0;
    virtual void v86() = 0; virtual void v87() = 0; virtual void v88() = 0; virtual void v89() = 0;
    virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0; virtual void v93() = 0;
    virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0; virtual void v97() = 0;
    virtual void v98() = 0; virtual void v99() = 0; virtual void v100() = 0; virtual void v101() = 0;
    virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0; virtual void v105() = 0;
    virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0; virtual void v109() = 0;
    virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0; virtual void v113() = 0;
    virtual void v114() = 0; virtual void v115() = 0; virtual void v116() = 0; virtual void v117() = 0;
    virtual void v118() = 0; virtual void v119() = 0; virtual void v120() = 0; virtual void v121() = 0;
    virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0; virtual void v125() = 0;
    virtual void v126() = 0; virtual void v127() = 0; virtual void v128() = 0; virtual void v129() = 0;
    virtual void v130() = 0; virtual void v131() = 0; virtual void v132() = 0; virtual void v133() = 0;
    virtual void v134() = 0; virtual void v135() = 0;
    virtual void AddClass(const char* pszClass) = 0; // slot 136 (+0x440)
    virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0; virtual void v140() = 0;
    virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0; virtual void v144() = 0;
    virtual void v145() = 0; virtual void v146() = 0; virtual void v147() = 0; virtual void v148() = 0;
    virtual void v149() = 0; virtual void v150() = 0; virtual void v151() = 0; virtual void v152() = 0;
    virtual void v153() = 0; virtual void v154() = 0; virtual void v155() = 0; virtual void v156() = 0;
    virtual void v157() = 0; virtual void v158() = 0; virtual void v159() = 0; virtual void v160() = 0;
    virtual void v161() = 0; virtual void v162() = 0; virtual void v163() = 0; virtual void v164() = 0;
    virtual void v165() = 0; virtual void v166() = 0; virtual void v167() = 0; virtual void v168() = 0;
    virtual void v169() = 0; virtual void v170() = 0; virtual void v171() = 0; virtual void v172() = 0;
    virtual void v173() = 0; virtual void v174() = 0; virtual void v175() = 0; virtual void v176() = 0;
    virtual void v177() = 0; virtual void v178() = 0; virtual void v179() = 0; virtual void v180() = 0;
    virtual void v181() = 0; virtual void v182() = 0; virtual void v183() = 0; virtual void v184() = 0;
    virtual void v185() = 0; virtual void v186() = 0; virtual void v187() = 0; virtual void v188() = 0;
    virtual void v189() = 0; virtual void v190() = 0; virtual void v191() = 0; virtual void v192() = 0;
    virtual void v193() = 0; virtual void v194() = 0; virtual void v195() = 0; virtual void v196() = 0;
    virtual void v197() = 0; virtual void v198() = 0; virtual void v199() = 0; virtual void v200() = 0;
    virtual void v201() = 0; virtual void v202() = 0;
    virtual void SetFlag658(bool bVal) = 0; // slot 203 (+0x658)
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
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void RegisterEventHandler(const UIEventSymbol_t& sym, void* pPanel, const UIDelegate_t& del) = 0; // slot 40 (+0x140)
    virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0;
    virtual void RegisterEventHandlerB(const UIEventSymbol_t& sym, const UIDelegate_t& del) = 0; // slot 45 (+0x168)
};
extern IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

struct CPanelPtr {
    PanelHandle_t m_Handle;
    CPanelPtr() : m_Handle(g_InvalidPanelHandle) {}
};

class CPanel2D {
public:
    CPanel2D(CPanel2D* pParent, const char* pszID); // src: client.dll:0xaf5d30
    virtual IUIPanel* GetPanel();                   // slot 0 (client.dll:0x908f0)
    virtual void v01();                             // slot 1 (client.dll:0xc3170)
    virtual ~CPanel2D();                            // slot 2
    IUIPanel* m_pPanel;       // +0x08
    uint8_t m_Opaque10[0x10]; // +0x10 // RULE-EXCEPTION: filler-member, opaque panel base
};

// =============================================================================
// 1. panorama::CreateEdgeScroller (client.dll:0xba3c50, 448 B)
// =============================================================================
extern UIEventSymbol_t g_SymEdge1; // src: client.dll:0x104d260
extern UIEventSymbol_t g_SymEdge2; // src: client.dll:0x104d264
extern UIEventSymbol_t g_SymEdge3; // src: client.dll:0x104d268
extern UIEventSymbol_t g_SymEdge4; // src: client.dll:0x104d26c
extern UIEventSymbol_t g_SymEdge5; // src: client.dll:0x104c130
extern void OnEdgeEvent1();        // src: client.dll:0xba3fd0
extern void OnEdgeEvent2();        // src: client.dll:0xba4190
extern void OnEdgeEvent3();        // src: client.dll:0xba4350
extern void OnEdgeEvent4();        // src: client.dll:0xba3e10
extern void OnEdgeEvent5();        // src: client.dll:0xba4510

class CEdgeScroller : public CPanel2D {
public:
    uint8_t m_bEnabled;  // +0x20
    CPanelPtr m_hTarget; // +0x24

    ~CEdgeScroller() override;

    CEdgeScroller(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID) {
        m_bEnabled = 1;
        if (g_pUIEngine) {
            UIDelegate_t d1 = { this, reinterpret_cast<void*>(&OnEdgeEvent1) };
            UIEventSymbol_t s1 = g_SymEdge1;
            g_pUIEngine->RegisterEventHandler(s1, this, d1);
        }
        if (g_pUIEngine) {
            UIDelegate_t d2 = { this, reinterpret_cast<void*>(&OnEdgeEvent2) };
            UIEventSymbol_t s2 = g_SymEdge2;
            g_pUIEngine->RegisterEventHandler(s2, this, d2);
        }
        if (g_pUIEngine) {
            UIDelegate_t d3 = { this, reinterpret_cast<void*>(&OnEdgeEvent3) };
            UIEventSymbol_t s3 = g_SymEdge3;
            g_pUIEngine->RegisterEventHandler(s3, this, d3);
        }
        if (g_pUIEngine) {
            UIDelegate_t d4 = { this, reinterpret_cast<void*>(&OnEdgeEvent4) };
            UIEventSymbol_t s4 = g_SymEdge4;
            g_pUIEngine->RegisterEventHandler(s4, this, d4);
        }
        if (g_pUIEngine) {
            UIDelegate_t d5 = { this, reinterpret_cast<void*>(&OnEdgeEvent5) };
            UIEventSymbol_t s5 = g_SymEdge5;
            g_pUIEngine->RegisterEventHandler(s5, this, d5);
        }
        m_pPanel->AddClass("EdgeScroller");
    }
};
static_assert(sizeof(CEdgeScroller) == 0x30, "CEdgeScroller size");

// src: RTTI (.?AVCEdgeScroller@panorama@@ at client.dll:0xcd9260)
CEdgeScroller* CreateEdgeScroller(const char* pszID, IUIPanelClient* pParent) {
    return new CEdgeScroller(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 2. CreateDAC_HUD_RankDisplay (client.dll:0x0f1cb0, 214 B)
// =============================================================================
extern UIEventSymbol_t g_SymRankDisp; // src: client.dll:0x10a8f28
extern void OnRankDisplayEvent();     // src: client.dll:0xf1e40

class CDAC_HUD_RankDisplay : public CPanel2D {
public:
    uint32_t m_nVal20; // +0x20
    void* m_pPtr28;    // +0x28
    void* m_pPtr30;    // +0x30

    ~CDAC_HUD_RankDisplay() override;

    CDAC_HUD_RankDisplay(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID) {
        m_nVal20 = 0;
        m_pPtr28 = nullptr;
        m_pPtr30 = nullptr;
        if (g_pUIEngine) {
            UIDelegate_t del = { this, reinterpret_cast<void*>(&OnRankDisplayEvent) };
            UIEventSymbol_t sym = g_SymRankDisp;
            g_pUIEngine->RegisterEventHandlerB(sym, del);
        }
    }
};
static_assert(sizeof(CDAC_HUD_RankDisplay) == 0x38, "CDAC_HUD_RankDisplay size");

// src: RTTI (.?AVCDAC_HUD_RankDisplay@@ at client.dll:0xd1efb0)
CDAC_HUD_RankDisplay* CreateDAC_HUD_RankDisplay(const char* pszID, IUIPanelClient* pParent) {
    return new (g_pMemAlloc) CDAC_HUD_RankDisplay(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 3. CreateDAC_UI_Poster_Prestige_Level (client.dll:0x1d4450, 240 B)
// =============================================================================
extern UIEventSymbol_t g_SymPrestige; // src: client.dll:0x10a8b14

class CDAC_UI_Poster_Prestige_Level : public CPanel2D {
public:
    int32_t m_nLevel; // +0x20

    ~CDAC_UI_Poster_Prestige_Level() override;
    void SetLevel(uint16_t nVal, bool bFlag); // src: client.dll:0x1d4540

    CDAC_UI_Poster_Prestige_Level(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID)
        , m_nLevel(-1) {
        m_pPanel->LoadLayoutB("file://{resources}/layout/dac_ui_poster_prestige_level.xml", false, false);
        m_nLevel = 0;
        SetLevel(0, false);
        if (g_pUIEngine) {
            typedef void (CDAC_UI_Poster_Prestige_Level::*Method_t)(uint16_t, bool);
            union { Method_t m; void* p; } conv;
            conv.m = &CDAC_UI_Poster_Prestige_Level::SetLevel;
            UIDelegate_t del = { this, conv.p };
            UIEventSymbol_t sym = g_SymPrestige;
            g_pUIEngine->RegisterEventHandlerB(sym, del);
        }
    }
};
static_assert(sizeof(CDAC_UI_Poster_Prestige_Level) == 0x28, "CDAC_UI_Poster_Prestige_Level size");

// src: RTTI (.?AVCDAC_UI_Poster_Prestige_Level@@ at client.dll:0xd45670)
CDAC_UI_Poster_Prestige_Level* CreateDAC_UI_Poster_Prestige_Level(const char* pszID, IUIPanelClient* pParent) {
    return new (g_pMemAlloc) CDAC_UI_Poster_Prestige_Level(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 4. CreateDAC_UI_ContextMenuManager (client.dll:0x11a0d0, 352 B)
// =============================================================================
extern UIEventSymbol_t g_SymCtxMenu1; // src: client.dll:0x10a8b04
extern UIEventSymbol_t g_SymCtxMenu2; // src: client.dll:0x10a8a94
extern UIEventSymbol_t g_SymCtxMenu3; // src: client.dll:0x10a8ab4
extern void OnCtxMenuEvent1();        // src: client.dll:0x11a2c0
extern void OnCtxMenuEvent2();        // src: client.dll:0x11a4f0
extern void OnCtxMenuEvent3();        // src: client.dll:0x11aaa0

class CUI_ContextMenuManager : public CPanel2D {
public:
    ~CUI_ContextMenuManager() override;

    CUI_ContextMenuManager(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID) {
        m_pPanel->SetFlag658(false);
    }
};

class CDAC_UI_ContextMenuManager : public CUI_ContextMenuManager {
public:
    ~CDAC_UI_ContextMenuManager() override;

    CDAC_UI_ContextMenuManager(CPanel2D* pParent, const char* pszID)
        : CUI_ContextMenuManager(pParent, pszID) {
        if (g_pUIEngine) {
            UIDelegate_t d1 = { this, reinterpret_cast<void*>(&OnCtxMenuEvent1) };
            UIEventSymbol_t s1 = g_SymCtxMenu1;
            g_pUIEngine->RegisterEventHandlerB(s1, d1);
        }
        if (g_pUIEngine) {
            UIDelegate_t d2 = { this, reinterpret_cast<void*>(&OnCtxMenuEvent2) };
            UIEventSymbol_t s2 = g_SymCtxMenu2;
            g_pUIEngine->RegisterEventHandlerB(s2, d2);
        }
        if (g_pUIEngine) {
            UIDelegate_t d3 = { this, reinterpret_cast<void*>(&OnCtxMenuEvent3) };
            UIEventSymbol_t s3 = g_SymCtxMenu3;
            g_pUIEngine->RegisterEventHandlerB(s3, d3);
        }
    }
};
static_assert(sizeof(CDAC_UI_ContextMenuManager) == 0x20, "CDAC_UI_ContextMenuManager size");

// src: RTTI (.?AVCDAC_UI_ContextMenuManager@@ at client.dll:0xd1bc88)
CDAC_UI_ContextMenuManager* CreateDAC_UI_ContextMenuManager(const char* pszID, IUIPanelClient* pParent) {
    return new (g_pMemAlloc) CDAC_UI_ContextMenuManager(pParent ? pParent->GetPanel() : nullptr, pszID);
}

} // namespace panorama
