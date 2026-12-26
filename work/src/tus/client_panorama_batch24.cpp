// Reconstructed Source 2 client.dll panorama panel factories/ctors batch 24 (gem-w1, r18)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

void* operator new(size_t nSize); // src: client.dll:0x8d90d0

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

struct CFmtStr64 {
    void* m_pVTable;     // +0x00
    bool m_bQuietTrunc;  // +0x08
    char m_szText[64];   // +0x09 (fixed inline format buffer matching CFmtStrN<64>)
    int32_t m_nLength;   // +0x4c
    CFmtStr64(const char* pFmt, ...); // src: client.dll:0x1b5920
    const char* Access() const { return m_szText; }
};
static_assert(sizeof(CFmtStr64) == 0x50, "CFmtStr64 size");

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
    virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0;
    virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0;
    virtual void SetInteractive(bool bVal) = 0; // slot 29 (+0xe8)
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v40() = 0; virtual void v41() = 0;
    virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0; virtual void v45() = 0;
    virtual void v46() = 0;
    virtual IUIPanelClient* FindChildTraverse(const char* pszID) = 0; // slot 47 (+0x178)
    virtual void v48() = 0; virtual void v49() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0;
    virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0;
    virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0; virtual void v68() = 0; virtual void v69() = 0;
    virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0;
    virtual void v75() = 0; virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0; virtual void v84() = 0;
    virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0; virtual void v88() = 0; virtual void v89() = 0;
    virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0;
    virtual void v95() = 0; virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0;
    virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0; virtual void v109() = 0;
    virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0;
    virtual void v115() = 0; virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0;
    virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0; virtual void v128() = 0; virtual void v129() = 0;
    virtual void v130() = 0; virtual void v131() = 0; virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0;
    virtual void v135() = 0;
    virtual void AddClass(const char* pszClass) = 0; // slot 136 (+0x440)
    virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0; virtual void v144() = 0;
    virtual void v145() = 0; virtual void v146() = 0; virtual void v147() = 0; virtual void v148() = 0; virtual void v149() = 0;
    virtual void v150() = 0; virtual void v151() = 0; virtual void v152() = 0; virtual void v153() = 0; virtual void v154() = 0;
    virtual void v155() = 0; virtual void v156() = 0; virtual void v157() = 0; virtual void v158() = 0; virtual void v159() = 0;
    virtual void v160() = 0; virtual void v161() = 0; virtual void v162() = 0; virtual void v163() = 0;
    virtual void SetFlag520(bool bVal) = 0; // slot 164 (+0x520)
    virtual void v165() = 0; virtual void v166() = 0; virtual void v167() = 0; virtual void v168() = 0; virtual void v169() = 0;
    virtual void v170() = 0; virtual void v171() = 0; virtual void v172() = 0; virtual void v173() = 0; virtual void v174() = 0;
    virtual void v175() = 0; virtual void v176() = 0; virtual void v177() = 0; virtual void v178() = 0; virtual void v179() = 0;
    virtual void v180() = 0; virtual void v181() = 0; virtual void v182() = 0; virtual void v183() = 0; virtual void v184() = 0;
    virtual void v185() = 0; virtual void v186() = 0; virtual void v187() = 0; virtual void v188() = 0; virtual void v189() = 0;
    virtual void v190() = 0; virtual void v191() = 0; virtual void v192() = 0; virtual void v193() = 0; virtual void v194() = 0;
    virtual void v195() = 0; virtual void v196() = 0; virtual void v197() = 0; virtual void v198() = 0; virtual void v199() = 0;
    virtual void v200() = 0; virtual void v201() = 0; virtual void v202() = 0;
    virtual void SetFlag658(bool bVal) = 0; // slot 203 (+0x658)
    virtual void v204() = 0; virtual void v205() = 0; virtual void v206() = 0; virtual void v207() = 0; virtual void v208() = 0;
    virtual void v209() = 0; virtual void v210() = 0; virtual void v211() = 0; virtual void v212() = 0; virtual void v213() = 0;
    virtual void v214() = 0; virtual void v215() = 0; virtual void v216() = 0; virtual void v217() = 0; virtual void v218() = 0;
    virtual void v219() = 0; virtual void v220() = 0; virtual void v221() = 0; virtual void v222() = 0; virtual void v223() = 0;
    virtual void v224() = 0; virtual void v225() = 0; virtual void v226() = 0; virtual void v227() = 0; virtual void v228() = 0;
    virtual void v229() = 0; virtual void v230() = 0; virtual void v231() = 0; virtual void v232() = 0; virtual void v233() = 0;
    virtual void v234() = 0; virtual void v235() = 0; virtual void v236() = 0; virtual void v237() = 0; virtual void v238() = 0;
    virtual void v239() = 0; virtual void v240() = 0; virtual void v241() = 0; virtual void v242() = 0; virtual void v243() = 0;
    virtual void v244() = 0; virtual void v245() = 0; virtual void v246() = 0; virtual void v247() = 0; virtual void v248() = 0;
    virtual void v249() = 0; virtual void v250() = 0; virtual void v251() = 0; virtual void v252() = 0; virtual void v253() = 0;
    virtual void v254() = 0; virtual void v255() = 0; virtual void v256() = 0; virtual void v257() = 0; virtual void v258() = 0;
    virtual void v259() = 0; virtual void v260() = 0; virtual void v261() = 0; virtual void v262() = 0; virtual void v263() = 0;
    virtual void v264() = 0; virtual void v265() = 0; virtual void v266() = 0; virtual void v267() = 0; virtual void v268() = 0;
    virtual void v269() = 0; virtual void v270() = 0; virtual void v271() = 0; virtual void v272() = 0; virtual void v273() = 0;
    virtual void v274() = 0; virtual void v275() = 0; virtual void v276() = 0; virtual void v277() = 0; virtual void v278() = 0;
    virtual void v279() = 0; virtual void v280() = 0; virtual void v281() = 0; virtual void v282() = 0; virtual void v283() = 0;
    virtual void v284() = 0; virtual void v285() = 0; virtual void v286() = 0; virtual void v287() = 0; virtual void v288() = 0;
    virtual void v289() = 0; virtual void v290() = 0; virtual void v291() = 0; virtual void v292() = 0; virtual void v293() = 0;
    virtual void v294() = 0; virtual void v295() = 0; virtual void v296() = 0; virtual void v297() = 0; virtual void v298() = 0;
    virtual void v299() = 0; virtual void v300() = 0; virtual void v301() = 0; virtual void v302() = 0; virtual void v303() = 0;
    virtual void v304() = 0; virtual void v305() = 0; virtual void v306() = 0; virtual void v307() = 0; virtual void v308() = 0;
    virtual void v309() = 0; virtual void v310() = 0; virtual void v311() = 0; virtual void v312() = 0; virtual void v313() = 0;
    virtual void v314() = 0; virtual void v315() = 0; virtual void v316() = 0; virtual void v317() = 0; virtual void v318() = 0;
    virtual void v319() = 0;
    virtual void SetFlagA00(bool bVal) = 0; // slot 320 (+0xa00)
    virtual void v321() = 0; virtual void v322() = 0; virtual void v323() = 0; virtual void v324() = 0;
    virtual void v325() = 0; virtual void v326() = 0; virtual void v327() = 0; virtual void v328() = 0;
    virtual void v329() = 0; virtual void v330() = 0;
    virtual void SetFlagA58(bool bVal) = 0; // slot 331 (+0xa58)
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
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
    virtual void* LookupPanel(const PanelHandle_t* pHandle) = 0; // slot 35 (+0x118)
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void RegisterEventHandler(const UIEventSymbol_t& sym, void* pPanel, const UIDelegate_t& del) = 0; // slot 40 (+0x140)
    virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0;
    virtual void RegisterEventHandlerB(const UIEventSymbol_t& sym, const UIDelegate_t& del) = 0; // slot 45 (+0x168)
    virtual void v46() = 0; virtual void v47() = 0;
    virtual bool IsEventTypeRegistered(const UIEventSymbol_t& sym) = 0; // slot 48 (+0x180)
    virtual void RegisterEventTypeHandler(const UIEventSymbol_t& s1, const UIEventSymbol_t& s2, const UIDelegate_t& del, bool bFlag) = 0; // slot 49 (+0x188)
};
extern IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

struct CPanelPtr {
    PanelHandle_t m_Handle;
    CPanelPtr() : m_Handle(g_InvalidPanelHandle) {}
};

class CPanel2D {
public:
    CPanel2D(CPanel2D* pParent, const char* pszID); // src: client.dll:0xaf5d30
    virtual ~CPanel2D();
    IUIPanel* m_pPanel;       // +0x08
    uint8_t m_Opaque10[0x10]; // +0x10 // RULE-EXCEPTION: filler-member, opaque panel base
};

// =============================================================================
// 1. panorama::CDebugPanelParents factory (client.dll:0xb8cbb0, 347 B) [MATCHED]
// =============================================================================
extern UIEventSymbol_t g_SymDebugParents1; // src: client.dll:0x104ba00
extern UIEventSymbol_t g_SymDebugParents2; // src: client.dll:0x104c14c
extern UIEventSymbol_t g_SymDebugParents3; // src: client.dll:0x104c148
extern void OnDebugPanelParentsEvent1();   // src: client.dll:0xb8ce10
extern void OnDebugPanelParentsEvent2();   // src: client.dll:0xb8cd10
extern void OnDebugPanelParentsEvent3();   // src: client.dll:0xb8cd10

class CDebugPanelParents : public CPanel2D {
public:
    CPanelPtr m_hTarget; // +0x20
    uint8_t m_bFlag28;   // +0x28

    ~CDebugPanelParents() override;

    CDebugPanelParents(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID)
        , m_bFlag28(0) {
        m_pPanel->SetInteractive(false);
        if (g_pUIEngine) {
            UIDelegate_t d1 = { this, reinterpret_cast<void*>(&OnDebugPanelParentsEvent1) };
            UIEventSymbol_t s1 = g_SymDebugParents1;
            g_pUIEngine->RegisterEventHandlerB(s1, d1);
        }
        if (g_pUIEngine) {
            UIDelegate_t d2 = { this, reinterpret_cast<void*>(&OnDebugPanelParentsEvent2) };
            UIEventSymbol_t s2 = g_SymDebugParents2;
            g_pUIEngine->RegisterEventHandlerB(s2, d2);
        }
        if (g_pUIEngine) {
            UIDelegate_t d3 = { this, reinterpret_cast<void*>(&OnDebugPanelParentsEvent3) };
            UIEventSymbol_t s3 = g_SymDebugParents3;
            g_pUIEngine->RegisterEventHandlerB(s3, d3);
        }
    }
};
static_assert(sizeof(CDebugPanelParents) == 0x30, "CDebugPanelParents size");

// src: RTTI (.?AVCDebugPanelParents@panorama@@ at client.dll:0xcd5ee0)
CDebugPanelParents* CreateDebugPanelParents(const char* pszID, IUIPanelClient* pParent) {
    return new CDebugPanelParents(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 2. panorama::CAnimatedImageStrip::CAnimatedImageStrip (client.dll:0xb63be0, 199 B)
// =============================================================================
extern UIEventSymbol_t g_SymAnimImg1; // src: client.dll:0x104c0fc
extern UIEventSymbol_t g_SymAnimImg2; // src: client.dll:0x104ce44
extern void OnAnimImgEvent1();        // src: client.dll:0xb642c0
extern void OnAnimImgEvent2();        // src: client.dll:0xb642b0

class CImagePanelBase {
public:
    CImagePanelBase(CPanel2D* pParent, const char* pszID); // src: client.dll:0xb05fc0
    virtual ~CImagePanelBase();
    uint8_t m_Opaque08[0xd0]; // +0x08 // RULE-EXCEPTION: filler-member, opaque image panel base
};

class CAnimatedImageStrip : public CImagePanelBase {
public:
    uint32_t m_nFrame;   // +0xd8
    float m_flDelay;     // +0xdc
    int32_t m_nStart;    // +0xe0
    int32_t m_nEnd;      // +0xe4
    uint8_t m_bFlagE8;   // +0xe8
    uint8_t m_bFlagE9;   // +0xe9

    ~CAnimatedImageStrip() override;

    // src: RTTI (.?AVCAnimatedImageStrip@panorama@@ at client.dll:0xcd0c08)
    CAnimatedImageStrip(CPanel2D* pParent, const char* pszID);
};
static_assert(sizeof(CAnimatedImageStrip) == 0xf0, "CAnimatedImageStrip size");

CAnimatedImageStrip::CAnimatedImageStrip(CPanel2D* pParent, const char* pszID)
    : CImagePanelBase(pParent, pszID)
    , m_nFrame(0)
    , m_flDelay(0.1f)
    , m_nStart(-1)
    , m_nEnd(-1)
    , m_bFlagE8(1)
    , m_bFlagE9(0) {
    if (g_pUIEngine) {
        UIDelegate_t d1 = { this, reinterpret_cast<void*>(&OnAnimImgEvent1) };
        UIEventSymbol_t s1 = g_SymAnimImg1;
        g_pUIEngine->RegisterEventHandler(s1, this, d1);
    }
    if (g_pUIEngine) {
        UIDelegate_t d2 = { this, reinterpret_cast<void*>(&OnAnimImgEvent2) };
        UIEventSymbol_t s2 = g_SymAnimImg2;
        g_pUIEngine->RegisterEventHandler(s2, this, d2);
    }
}

// =============================================================================
// 3. panorama::CInputForwardingPanel factory (client.dll:0xba76d0, 278 B)
// =============================================================================
extern UIEventSymbol_t g_SymInputFwdType; // src: client.dll:0x104d2b8
extern UIEventSymbol_t g_SymInputFwdEvt;  // src: client.dll:0x104c0fc
extern void OnInputForwardingEvent();     // src: client.dll:0xba77f0

class CInputForwardingPanel : public CPanel2D {
public:
    void* m_pPtr20;      // +0x20
    CPanelPtr m_hTarget; // +0x28

    ~CInputForwardingPanel() override;

    CInputForwardingPanel(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID) {
        m_pPtr20 = nullptr;
        m_pPanel->SetFlag520(true);
        UIEventSymbol_t sType = g_SymInputFwdType;
        if (!g_pUIEngine->IsEventTypeRegistered(sType)) {
            if (g_pUIEngine) {
                UIDelegate_t del = { nullptr, reinterpret_cast<void*>(&OnInputForwardingEvent) };
                UIEventSymbol_t sType2 = g_SymInputFwdType;
                UIEventSymbol_t sEvt = g_SymInputFwdEvt;
                g_pUIEngine->RegisterEventTypeHandler(sEvt, sType2, del, false);
            }
        }
    }
};
static_assert(sizeof(CInputForwardingPanel) == 0x30, "CInputForwardingPanel size");

// src: RTTI (.?AVCInputForwardingPanel@panorama@@ at client.dll:0xcda4f8)
CInputForwardingPanel* CreateInputForwardingPanel(const char* pszID, IUIPanelClient* pParent) {
    return new CInputForwardingPanel(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 4. panorama::CDebugIndividualStyle ctor (client.dll:0xb914e0, 286 B)
// =============================================================================
extern UIEventSymbol_t g_SymDebugStyle1; // src: client.dll:0x104c354
extern UIEventSymbol_t g_SymDebugStyle2; // src: client.dll:0x104d1ac
extern void OnDebugIndivStyleEvent1();   // src: client.dll:0xb95f30
extern void OnDebugIndivStyleEvent2();   // src: client.dll:0xb967a0

class CDebugIndividualStyle : public CPanel2D {
public:
    uint16_t m_nVal20;     // +0x20
    uint32_t m_nVal24;     // +0x24
    CPanel2D* m_pStyleLink;// +0x28
    CPanel2D* m_pStyleBlk; // +0x30

    ~CDebugIndividualStyle() override;

    // src: RTTI (.?AVCDebugIndividualStyle@panorama@@ at client.dll:0xcd7510)
    CDebugIndividualStyle(CPanel2D* pParent, const char* pszID);
};
static_assert(sizeof(CDebugIndividualStyle) == 0x38, "CDebugIndividualStyle size");

CDebugIndividualStyle::CDebugIndividualStyle(CPanel2D* pParent, const char* pszID)
    : CPanel2D(pParent, pszID) {
    m_nVal20 = 0xFFFF;
    m_nVal24 = 0;
    m_pPanel->LoadLayout("file://{resources}/layout/debugindividualstyle.xml", false, false);
    IUIPanelClient* pLink = m_pPanel->FindChildTraverse("StyleLink");
    m_pStyleLink = pLink ? pLink->GetPanel() : nullptr;
    IUIPanelClient* pBlk = m_pPanel->FindChildTraverse("StyleBlock");
    m_pStyleBlk = pBlk ? pBlk->GetPanel() : nullptr;
    if (g_pUIEngine) {
        UIDelegate_t d1 = { this, reinterpret_cast<void*>(&OnDebugIndivStyleEvent1) };
        UIEventSymbol_t s1 = g_SymDebugStyle1;
        g_pUIEngine->RegisterEventHandlerB(s1, d1);
    }
    if (g_pUIEngine) {
        UIDelegate_t d2 = { this, reinterpret_cast<void*>(&OnDebugIndivStyleEvent2) };
        UIEventSymbol_t s2 = g_SymDebugStyle2;
        g_pUIEngine->RegisterEventHandler(s2, this, d2);
    }
}

// =============================================================================
// 5. panorama::CProgressBar factory (client.dll:0xba22c0, 306 B)
// =============================================================================
class CProgressBar : public CPanel2D {
public:
    float m_flMin;       // +0x20
    float m_flMax;       // +0x24
    float m_flValue;     // +0x28
    uint8_t m_bFlag2C;   // +0x2c
    CPanel2D* m_pLeft;   // +0x30
    CPanel2D* m_pRight;  // +0x38

    ~CProgressBar() override;

    CProgressBar(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID)
        , m_flMin(0.0f)
        , m_flMax(1.0f)
        , m_flValue(0.0f)
        , m_bFlag2C(0) {
        m_pLeft = new CPanel2D(this, CFmtStr64("%s_Left", pszID).Access());
        m_pLeft->m_pPanel->AddClass("ProgressBarLeft");
        m_pRight = new CPanel2D(this, CFmtStr64("%s_Right", pszID).Access());
        m_pRight->m_pPanel->AddClass("ProgressBarRight");
    }
};
static_assert(sizeof(CProgressBar) == 0x40, "CProgressBar size");

// src: RTTI (.?AVCProgressBar@panorama@@ at client.dll:0xcd8c88)
CProgressBar* CreateProgressBar(const char* pszID, IUIPanelClient* pParent) {
    return new CProgressBar(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 6. panorama::CProgressBarWithMiddle factory (client.dll:0xba2930, 391 B)
// =============================================================================
class CProgressBarWithMiddle : public CPanel2D {
public:
    float m_flMin;       // +0x20
    float m_flMax;       // +0x24
    float m_flLower;     // +0x28
    float m_flUpper;     // +0x2c
    CPanel2D* m_pLeft;   // +0x30
    CPanel2D* m_pMiddle; // +0x38
    CPanel2D* m_pRight;  // +0x40

    ~CProgressBarWithMiddle() override;

    CProgressBarWithMiddle(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID)
        , m_flMin(0.0f)
        , m_flMax(1.0f)
        , m_flLower(0.0f)
        , m_flUpper(0.0f) {
        m_pLeft = new CPanel2D(this, CFmtStr64("%s_Left", pszID).Access());
        m_pLeft->m_pPanel->AddClass("ProgressBarLeft");
        m_pMiddle = new CPanel2D(this, CFmtStr64("%s_Middle", pszID).Access());
        m_pMiddle->m_pPanel->AddClass("ProgressBarMiddle");
        m_pRight = new CPanel2D(this, CFmtStr64("%s_Right", pszID).Access());
        m_pRight->m_pPanel->AddClass("ProgressBarRight");
    }
};
static_assert(sizeof(CProgressBarWithMiddle) == 0x48, "CProgressBarWithMiddle size");

// src: RTTI (.?AVCProgressBarWithMiddle@panorama@@ at client.dll:0xcd8f20)
CProgressBarWithMiddle* CreateProgressBarWithMiddle(const char* pszID, IUIPanelClient* pParent) {
    return new CProgressBarWithMiddle(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 7. panorama::CDebugStyleAnimation ctor (client.dll:0xb91600, 394 B)
// =============================================================================
extern UIEventSymbol_t g_SymDebugAnim3; // src: client.dll:0x104c120
extern void OnDebugStyleAnimEvent1();   // src: client.dll:0xb95f50
extern void OnDebugStyleAnimEvent2();   // src: client.dll:0xb967b0
extern void OnDebugStyleAnimEvent3();   // src: client.dll:0xb95f70

class CDebugStyleAnimation : public CPanel2D {
public:
    int32_t m_nVal20;      // +0x20
    int32_t m_nVal24;      // +0x24
    uint32_t m_nVal28;     // +0x28
    CPanel2D* m_pStyleLink;// +0x30
    CPanel2D* m_pAnimName; // +0x38
    CPanel2D* m_pFrameSec; // +0x40

    ~CDebugStyleAnimation() override;

    // src: RTTI (.?AVCDebugStyleAnimation@panorama@@ at client.dll:0xcd7790)
    CDebugStyleAnimation(CPanel2D* pParent, const char* pszID);
};
static_assert(sizeof(CDebugStyleAnimation) == 0x48, "CDebugStyleAnimation size");

CDebugStyleAnimation::CDebugStyleAnimation(CPanel2D* pParent, const char* pszID)
    : CPanel2D(pParent, pszID) {
    m_nVal20 = -1;
    m_nVal28 = 0;
    m_pPanel->LoadLayout("file://{resources}/layout/debugstyleanimation.xml", false, false);
    IUIPanelClient* pAnim = m_pPanel->FindChildTraverse("AnimationName");
    m_pAnimName = pAnim ? pAnim->GetPanel() : nullptr;
    IUIPanelClient* pLink = m_pPanel->FindChildTraverse("StyleLink");
    m_pStyleLink = pLink ? pLink->GetPanel() : nullptr;
    IUIPanelClient* pFrame = m_pPanel->FindChildTraverse("FrameSection");
    m_pFrameSec = pFrame ? pFrame->GetPanel() : nullptr;
    if (g_pUIEngine) {
        UIDelegate_t d1 = { this, reinterpret_cast<void*>(&OnDebugStyleAnimEvent1) };
        UIEventSymbol_t s1 = g_SymDebugStyle1;
        g_pUIEngine->RegisterEventHandlerB(s1, d1);
    }
    if (g_pUIEngine) {
        UIDelegate_t d2 = { this, reinterpret_cast<void*>(&OnDebugStyleAnimEvent2) };
        UIEventSymbol_t s2 = g_SymDebugStyle2;
        g_pUIEngine->RegisterEventHandler(s2, this, d2);
    }
    if (g_pUIEngine) {
        UIDelegate_t d3 = { this, reinterpret_cast<void*>(&OnDebugStyleAnimEvent3) };
        UIEventSymbol_t s3 = g_SymDebugAnim3;
        g_pUIEngine->RegisterEventHandler(s3, this, d3);
    }
}

// =============================================================================
// 8. panorama::CCountdown factory (client.dll:0xba7070, 395 B)
// =============================================================================
extern UIEventSymbol_t g_SymCountdownType; // src: client.dll:0x104d2b0
extern UIEventSymbol_t g_SymCountdownEvt1; // src: client.dll:0x104c1e8
extern UIEventSymbol_t g_SymCountdownEvt2; // src: client.dll:0x104d2b4
extern void OnCountdownEvent1();           // src: client.dll:0xba7200
extern void OnCountdownEvent2();           // src: client.dll:0xba7210

class CCountdown : public CPanel2D {
public:
    double m_flStartTime;       // +0x20
    double m_flDuration;        // +0x28
    float m_flUpdateInterval;   // +0x30
    CUtlStringLite m_sDialogVar;// +0x38
    uint32_t m_nVal40;          // +0x40

    ~CCountdown() override;

    CCountdown(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID)
        , m_flStartTime(0.0)
        , m_flDuration(0.0)
        , m_flUpdateInterval(1.0f) {
        m_sDialogVar.Set("countdown_time");
        m_nVal40 = 0;
        m_pPanel->SetFlagA58(true);
        UIEventSymbol_t sType = g_SymCountdownType;
        if (!g_pUIEngine->IsEventTypeRegistered(sType)) {
            if (g_pUIEngine) {
                UIDelegate_t d1 = { nullptr, reinterpret_cast<void*>(&OnCountdownEvent1) };
                UIEventSymbol_t sType1 = g_SymCountdownType;
                UIEventSymbol_t sEvt1 = g_SymCountdownEvt1;
                g_pUIEngine->RegisterEventTypeHandler(sEvt1, sType1, d1, false);
            }
            if (g_pUIEngine) {
                UIDelegate_t d2 = { nullptr, reinterpret_cast<void*>(&OnCountdownEvent2) };
                UIEventSymbol_t sType2 = g_SymCountdownType;
                UIEventSymbol_t sEvt2 = g_SymCountdownEvt2;
                g_pUIEngine->RegisterEventTypeHandler(sEvt2, sType2, d2, false);
            }
        }
    }
};
static_assert(sizeof(CCountdown) == 0x48, "CCountdown size");

// src: RTTI (.?AVCCountdown@panorama@@ at client.dll:0xcda1b0)
CCountdown* CreateCountdown(const char* pszID, IUIPanelClient* pParent) {
    return new CCountdown(pParent ? pParent->GetPanel() : nullptr, pszID);
}

// =============================================================================
// 9. panorama::CDragZoom factory (client.dll:0xba9a70, 401 B)
// =============================================================================
extern UIEventSymbol_t g_SymDragZoom2; // src: client.dll:0x104d2e0
extern void OnDragZoomEvent1();        // src: client.dll:0xbaa4e0
extern void OnDragZoomEvent2();        // src: client.dll:0xbaa860

class CDragZoom : public CPanel2D {
public:
    double m_flVal20;     // +0x20
    double m_flVal28;     // +0x28
    uint8_t m_bFlag30;    // +0x30
    uint8_t m_bFlag31;    // +0x31
    float m_flScale34;    // +0x34
    uint32_t m_nVal38;    // +0x38
    CPanel2D* m_pContent; // +0x40
    void* m_pPtr48;       // +0x48
    uint32_t m_nVal50;    // +0x50
    float m_flVal54;      // +0x54
    float m_flVal58;      // +0x58
    float m_flVal5C;      // +0x5c
    float m_flVal60;      // +0x60
    uint8_t m_bFlag64;    // +0x64
    float m_flVal68;      // +0x68
    void* m_pPtr70;       // +0x70
    void* m_pPtr78;       // +0x78

    ~CDragZoom() override;

    CDragZoom(CPanel2D* pParent, const char* pszID)
        : CPanel2D(pParent, pszID) {
        m_bFlag30 = 1;
        m_bFlag31 = 0;
        m_nVal38 = 8;
        m_pPtr78 = nullptr;
        m_bFlag64 = 1;
        m_flVal28 = 0.0;
        m_flScale34 = 1.0f;
        m_flVal20 = 0.0;
        m_pPtr48 = nullptr;
        m_flVal68 = 1.0f;
        m_flVal54 = 0.0f;
        m_flVal58 = 0.0f;
        m_nVal50 = 0;
        m_flVal5C = 1.0f;
        m_flVal60 = 1.0f;
        m_pPtr70 = nullptr;
        m_pPanel->SetFlag520(true);
        m_pPanel->SetFlagA00(true);
        if (g_pUIEngine) {
            UIDelegate_t d1 = { this, reinterpret_cast<void*>(&OnDragZoomEvent1) };
            UIEventSymbol_t s1 = g_SymAnimImg1;
            g_pUIEngine->RegisterEventHandler(s1, this, d1);
        }
        if (g_pUIEngine) {
            UIDelegate_t d2 = { this, reinterpret_cast<void*>(&OnDragZoomEvent2) };
            UIEventSymbol_t s2 = g_SymDragZoom2;
            g_pUIEngine->RegisterEventHandler(s2, this, d2);
        }
        m_pContent = new CPanel2D(this, "DragZoomContentPanel");
        m_pContent->m_pPanel->SetFlag658(false);
    }
};
static_assert(sizeof(CDragZoom) == 0x80, "CDragZoom size");

// src: RTTI (.?AVCDragZoom@panorama@@ at client.dll:0xcdad30)
CDragZoom* CreateDragZoom(const char* pszID, IUIPanelClient* pParent) {
    return new CDragZoom(pParent ? pParent->GetPanel() : nullptr, pszID);
}

} // namespace panorama
