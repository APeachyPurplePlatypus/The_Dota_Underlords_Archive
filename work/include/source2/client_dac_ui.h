#pragma once
// src: RTTI (.?AVCDACClientUI@@, .?AVCClientUI@@, .?AVCClientUIBase@@, .?AVIClientUI@@,
//      .?AVIAppSystem@@, .?AVIRenderHandler@@ in client.dll)
// Canonical Source 2 CDACClientUI header.

#include <stddef.h>
#include <stdint.h>

class IDACCommandLine {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual const char* FindParm(const char* pszParm, const char** ppszVal = nullptr) const = 0; // slot 3 (+0x18)
    virtual bool HasParm(const char* pszParm) const = 0;                                         // slot 4 (+0x20)
};

extern "C" {
__declspec(dllimport) IDACCommandLine* CommandLine(); // src: tier0.dll!CommandLine
__declspec(dllimport) void Plat_GetWindowClientSize(void* hWnd, int32_t* pWidth, int32_t* pHeight); // src: tier0.dll!Plat_GetWindowClientSize
}

struct CDACUIDelegate {
    void* m_pObj;
    void (*m_pFn)();
};
static_assert(sizeof(CDACUIDelegate) == 0x10, "CDACUIDelegate size");

class IClientUIHandler {
public:
    virtual void OnActivate(const char* pszLevelName, const char* pszParam, bool bParam) = 0; // slot 0 (+0x00)
    virtual void OnDeactivate() = 0;                                            // slot 1 (+0x08)
    virtual void v02() = 0;                                                     // slot 2 (+0x10)
    virtual void OnStateChanged(int32_t nOldState, int32_t nNewState) = 0;      // slot 3 (+0x18)
};

struct CClientUIHandlerVector {
    int32_t m_Size;               // +0x00
    IClientUIHandler** m_pMemory; // +0x08
    int32_t m_nAllocationCount;   // +0x10
    int32_t m_nGrowSize;          // +0x14
};
static_assert(sizeof(CClientUIHandlerVector) == 0x18, "CClientUIHandlerVector size");

class IDACDashboardPanel {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual bool BLoadLayout(const char* pszPath, bool bOverride, bool bPartial) = 0; // slot 12 (+0x60)
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51();
    virtual void RemoveAndDeleteChildren() = 0; // slot 52 (+0x1a0), panorama::IUIPanel
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
    virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76();
    virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80();
    virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88();
    virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92();
    virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96();
    virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100();
    virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108();
    virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112();
    virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116();
    virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120();
    virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128();
    virtual void v129(); virtual void v130(); virtual void v131(); virtual void v132();
    virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136();
    virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140();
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
    virtual void v229(); virtual void v230(); virtual void v231(); virtual void v232();
    virtual void v233(); virtual void v234(); virtual void v235(); virtual void v236();
    virtual void v237(); virtual void v238(); virtual void v239(); virtual void v240();
    virtual void v241(); virtual void v242(); virtual void v243(); virtual void v244();
    virtual void v245(); virtual void v246(); virtual void v247(); virtual void v248();
    virtual void v249(); virtual void v250(); virtual void v251(); virtual void v252();
    virtual void v253(); virtual void v254(); virtual void v255(); virtual void v256();
    virtual void v257(); virtual void v258(); virtual void v259(); virtual void v260();
    virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264();
    virtual void v265(); virtual void v266(); virtual void v267(); virtual void v268();
    virtual void v269(); virtual void v270(); virtual void v271();
    virtual void SetLayer(int32_t nLayer) = 0; // slot 272 (+0x880)
};

class IDACDashboardRootHolder {
public:
    virtual IDACDashboardPanel* GetPanel() = 0; // slot 0 (+0x00)
};

class IDACDashboardWindow {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57();
    virtual void SetFlag1D0(bool bVal) = 0; // slot 58 (+0x1d0)
    virtual void v59();
    virtual void SetFlag1E0(uint8_t mode) = 0; // slot 60 (+0x1e0), CreateHUD passes 2 in dl
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void v69(); virtual void v70();
    virtual void SetZIndex(int32_t nZ) = 0; // slot 71 (+0x238)
    virtual void v72(); virtual void v73();
    virtual void SetAspectRatio(float flAspect) = 0; // slot 74 (+0x250)
};

class IRenderHandler;

class IDACRenderPipelineMgr {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void RegisterRenderHandler(const char* pszStage, int32_t nPriority, IRenderHandler* pHandler) = 0; // slot 23 (+0xb8)
    virtual void UnregisterRenderHandler(IRenderHandler* pHandler) = 0;                                        // slot 24 (+0xc0)
};

class IDACDashboardMgr {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual void* GetParentHandle(int32_t nIdx) = 0; // slot 31 (+0xf8)
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual IDACDashboardRootHolder* CreateRootPanel(const char* pszName, IDACDashboardWindow* pWindow, bool bA, bool bB) = 0; // slot 35 (+0x118)
};

struct CDACDashboardHelper {
    void InitDashboard(); // src: client.dll:0x244290
};

struct CDACDashboardEventListener {
    uint8_t m_nState;
    ~CDACDashboardEventListener(); // src: client.dll:0xc71590

    bool OnShowSettingsPopup(); // src: client.dll:0x113070 (the handler that 0x67aad0 registers with this object) guess: name
};

extern IDACDashboardMgr* g_pDACDashboardMgr;           // src: client.dll:0x111bf48
extern IDACRenderPipelineMgr* g_pDACRenderPipelineMgr; // src: client.dll:0x111bf18
extern uint16_t g_SymDACDashboardReady;                // src: client.dll:0x10a8a60
extern void OnDACDashboardEvent();                     // src: client.dll:0x113070
extern CDACDashboardHelper* GetDACDashboardHelper();   // src: client.dll:0x2441b0

class IDACPanoramaUIEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual IDACDashboardWindow* CreateWindow(int32_t x, int32_t y, int32_t w, int32_t h, bool bA, bool bB, bool bC, bool bD, const char* pszTitle, void* pParent) = 0; // slot 11 (+0x58)
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44();
    virtual void RegisterEventHandler(const uint16_t* pSym, const CDACUIDelegate* pDel) = 0;   // slot 45 (+0x168)
    virtual void UnregisterEventHandler(const uint16_t* pSym, const CDACUIDelegate* pDel) = 0; // slot 46 (+0x170)
    virtual void v47(); virtual void v48(); virtual void v49();
    virtual void DispatchEvent(void* pEvent) = 0;                    // slot 50 (+0x190)
    virtual void v51();                                              // slot 51 (+0x198)
    virtual bool BHasEventListeners(const void* pEventSymbol) = 0;   // slot 52 (+0x1a0)
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59();
    virtual void AddSearchPath(const char* pszAlias, const char* pszPath, bool bA, bool bB) = 0; // slot 60 (+0x1e0)
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
    virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76();
    virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80();
    virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88();
    virtual void v89(); virtual void v90(); virtual void v91(); virtual void v92();
    virtual void v93(); virtual void v94(); virtual void v95(); virtual void v96();
    virtual void v97(); virtual void v98(); virtual void v99(); virtual void v100();
    virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108();
    virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112();
    virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116();
    virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120();
    virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128();
    virtual void v129(); virtual void v130(); virtual void v131(); virtual void v132();
    virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136();
    virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140();
    virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146();
    virtual uint16_t FindEventSymbol(const char* pszName) = 0; // slot 147 (+0x498)
};

class IDACPanoramaUIClient {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual IDACPanoramaUIEngine* GetUIEngine() = 0; // slot 13 (+0x68)
};

class IDACInputStackSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual void* PushInputContext(const char* pszName, int32_t nPriority) = 0; // slot 11 (+0x58)
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void SetIsCursorClipped(void* pCtx, bool bClip) = 0; // slot 16 (+0x80)
    virtual void EnableInputContext(void* pCtx, bool bEnable) = 0; // slot 17 (+0x88)
    virtual void v18();
    virtual void SetDefaultCursorIcon(void* hCursor) = 0; // slot 19 (+0x98) // src: guess - client.dll:0x64de1d
    virtual void v20(); virtual void v21();
    virtual void SetMouseCapture(void* pCtx, void* pWindow) = 0; // slot 22 (+0xb0) guess: the window that gets the mouse, null for none (client.dll:0x65f692 passes the engine window)
    virtual void SetCursorVisible(void* pCtx, bool bVisible) = 0; // slot 23 (+0xb8)
    virtual void SetCursorScale() = 0; // slot 24 (+0xc0) // src: guess - reserved input stack slot
    virtual void SetCursorClipMode() = 0; // slot 25 (+0xc8) // src: guess - reserved input stack slot
    virtual void SetCursorIcon(void* pCtx, int32_t nMode, void* hCursor) = 0; // slot 26 (+0xd0) // src: guess - client.dll:0x64de7c
};

class IDACLocalize {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual bool AddFile(const char* pszFileName, const char* pszPathID) = 0; // slot 12 (+0x60)
};

class IDACEngineAppId {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33();
    virtual void ExecuteClientCmd(const char* pszCmd) = 0; // slot 34 (+0x110)
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73();
    virtual uint32_t GetAppID() = 0; // slot 74 (+0x250)
};

class IDACWindowMgr {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void* GetMainWindow() = 0; // slot 18 (+0x90)
};

class IDACUISubSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual uint32_t GetCurrentTime() = 0; // slot 3 (+0x18); guess: name. src: client.dll:0x696ac5, kept as an RTime32
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void SetMode(int32_t nMode) = 0; // slot 10 (+0x50)
};

struct CDACUIHelperA { void Init(); }; // src: client.dll:0x0e5b70
struct CDACUIHelperB { void Init(); }; // src: client.dll:0x63fa80

extern IDACPanoramaUIEngine* g_pDACUIEngine;         // src: client.dll:0x1121670
extern IDACPanoramaUIClient* g_pDACPanoramaUIClient; // src: client.dll:0x111bcd8
extern IDACInputStackSystem* g_pDACInputStackSystem; // src: client.dll:0x111bc90
extern IDACLocalize* g_pDACLocalize;                 // src: client.dll:0x111bbe8
extern IDACEngineAppId* g_pDACEngineAppId;           // src: client.dll:0x118e828
extern IDACWindowMgr* g_pDACWindowMgr;               // src: client.dll:0x111bed8
extern IDACUISubSystem* g_pDACUISubSystem;           // src: client.dll:0x10c9d28
extern uint16_t g_SymDACUIStateChanged;              // src: client.dll:0x10a8230

extern void InitDACPanoramaEngine(IDACPanoramaUIEngine* pEngine); // src: client.dll:0xaf4470
extern void* CreateDACUIStateChangedEvent(void* pPanel, int32_t nOldState, int32_t nNewState); // src: client.dll:0x073eb0
extern void OnDACTopLevelWindowClose();              // src: client.dll:0x67aa00
extern CDACUIHelperA* GetDACUIHelperA();             // src: client.dll:0x0e5780
extern CDACUIHelperB* GetDACUIHelperB();             // src: client.dll:0x63f920

class IClientUI {
public:
    virtual ~IClientUI();
};

class IRenderHandler {
public:
    virtual ~IRenderHandler();
};

class CClientUIBase : public IClientUI {
public:
    uint8_t m_OpaqueBase[0x20];             // +0x08..+0x28 // RULE-EXCEPTION: filler-member, opaque CClientUIBase fields before m_nUIState (+0x28)
    int32_t m_nUIState;                     // +0x28
    CClientUIHandlerVector m_vecHandlers;   // +0x30..+0x48
    bool m_bFlag48;                         // +0x48
    bool m_bActive;                         // +0x49
    void* m_pInputContext;                  // +0x50
};
static_assert(offsetof(CClientUIBase, m_nUIState) == 0x28, "CClientUIBase::m_nUIState");
static_assert(offsetof(CClientUIBase, m_vecHandlers) == 0x30, "CClientUIBase::m_vecHandlers");
static_assert(offsetof(CClientUIBase, m_bActive) == 0x49, "CClientUIBase::m_bActive");
static_assert(sizeof(CClientUIBase) == 0x58, "CClientUIBase size");

class CClientUI : public CClientUIBase, public IRenderHandler {
public:
    void* m_pDashboardWindow; // +0x60
};
static_assert(offsetof(CClientUI, m_pDashboardWindow) == 0x60, "CClientUI::m_pDashboardWindow");

class CDACClientUI : public CClientUI {
public:
    void SetUIState(int32_t nNewState) {
        int32_t nOldState = m_nUIState;
        if (nOldState != nNewState) {
            m_nUIState = nNewState;
            for (int32_t i = 0; i < m_vecHandlers.m_Size; ++i) {
                m_vecHandlers.m_pMemory[i]->OnStateChanged(nOldState, nNewState);
            }
            if (g_pDACUIEngine && g_pDACUIEngine->BHasEventListeners(&g_SymDACUIStateChanged)) {
                IDACPanoramaUIEngine* pEngine = g_pDACUIEngine;
                pEngine->DispatchEvent(CreateDACUIStateChangedEvent(nullptr, nOldState, nNewState));
            }
        }
    }

    void* GetCloseDelegateTarget(); // src: client.dll:0x074420
    int32_t Init();
    void Shutdown();
    void CreateDashboard();
    static void CreateHUD(); // src: str at client.dll:0xe38d48, called without this at 0x67b78c
    static IDACDashboardWindow* m_pWindowHUD; // src: str at client.dll:0xe38ce8, stored at 0x10aed98
    void ActivateUI();
    void SetStateDisconnected();
    void DeactivateUI();
    void OnLevelLoadingStarted(const char* pszLevelName, const char* pszParam, bool bParam); // slot 14, src: client.dll:0x67b0e0; guess: name
};
