// src: client.dll batch 13 (gem-w4 r5) - 10 single-chunk non-split functions < 0xae0000 (+959 B)
// Compiled with canonical game recipe:
//   --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IMemAlloc {
public:
    virtual void v00();
    virtual void* Alloc(size_t nSize); // slot 1 (+0x08)
    virtual void* Realloc(void* pMem, size_t nSize);
    virtual void Free(void* pMem);
};
extern "C" {
__declspec(dllimport) extern IMemAlloc* g_pMemAlloc; // src: client.dll:imp:tier0.dll!g_pMemAlloc
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int32_t nChannel, int32_t nSeverity);
__declspec(dllimport) void LoggingSystem_Log(int32_t nChannel, int32_t nSeverity, const char* pszFmt, ...);
}

inline void* operator new(size_t nSize) noexcept { return g_pMemAlloc->Alloc(nSize); }
inline void operator delete(void* pMem) noexcept { g_pMemAlloc->Free(pMem); }

// --- 1 & 2: client.dll:0x713f60 (82 B) & 0x714080 (82 B) ---
// src: guess - property getter copying a Vector field from inner struct into variant output
struct Vec3f {
    float x;
    float y;
    float z;
};

struct PropVariantVec {
    Vec3f m_vecValue;      // +0x00
    uint32_t m_nReserved0; // +0x0c
    uint64_t m_nReserved1; // +0x10
    uint64_t m_nReserved2; // +0x18
    uint64_t m_nReserved3; // +0x20
    int32_t m_nTypeA;      // +0x28
    int32_t m_nTypeB;      // +0x2c
};

struct PropInnerData {
    uint64_t m_Header[17]; // +0x00..+0x88 // RULE-EXCEPTION: filler-member, opaque prefix before m_vecFirst (+0x88)
    Vec3f m_vecFirst;      // +0x88
    uint32_t m_Middle[25]; // +0x94..+0xf8 // RULE-EXCEPTION: filler-member, opaque gap between m_vecFirst and m_vecSecond (+0xf8)
    Vec3f m_vecSecond;     // +0xf8
};

class PropVecAccessor {
public:
    uint64_t m_vtable;       // +0x00
    uint64_t m_nId;          // +0x08
    PropInnerData* m_pInner; // +0x10

    int32_t GetFirstVecProp(void* pUnused, PropVariantVec* pOut);  // src: guess - client.dll:0x713f60
    int32_t GetSecondVecProp(void* pUnused, PropVariantVec* pOut); // src: guess - client.dll:0x714080
};

static inline Vec3f CopyVec3(Vec3f v) {
    Vec3f out;
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    return out;
}

int32_t PropVecAccessor::GetFirstVecProp(void* pUnused, PropVariantVec* pOut) {
    (void)pUnused;
    Vec3f v = CopyVec3(m_pInner->m_vecFirst);
    pOut->m_vecValue.y = v.y;
    pOut->m_vecValue.z = v.z;
    pOut->m_vecValue.x = v.x;
    pOut->m_nTypeB = 3;
    pOut->m_nTypeA = 3;
    return 1;
}

int32_t PropVecAccessor::GetSecondVecProp(void* pUnused, PropVariantVec* pOut) {
    (void)pUnused;
    Vec3f v = CopyVec3(m_pInner->m_vecSecond);
    pOut->m_vecValue.y = v.y;
    pOut->m_vecValue.z = v.z;
    pOut->m_vecValue.x = v.x;
    pOut->m_nTypeB = 3;
    pOut->m_nTypeA = 3;
    return 1;
}

// --- 3: client.dll:0x64e1c0 (88 B) ---
// src: str "voicerecord_toggle on\n", "voicerecord_toggle off\n"
class IEngineClientVoiceB13 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void ExecuteClientCmd(int32_t nSlot, const char* pszCmd); // slot 19 (+0x98)
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual bool IsInGame(); // slot 27 (+0xd8)
};
extern IEngineClientVoiceB13* g_pEngineClientVoice; // src: client.dll:0x118e828

void OnVoiceRecordToggleChanged(void* pUnused, int32_t nSlot, const int32_t* pValue) {
    (void)pUnused;
    if (g_pEngineClientVoice && g_pEngineClientVoice->IsInGame()) {
        if (*pValue != 0) {
            g_pEngineClientVoice->ExecuteClientCmd(nSlot, "voicerecord_toggle on\n");
        } else {
            g_pEngineClientVoice->ExecuteClientCmd(nSlot, "voicerecord_toggle off\n");
        }
    }
}

// --- 4: client.dll:0x9250f0 (92 B) ---
// src: RTTI (.?AVCEconItem@@, .?AVCSharedObject@GCSDK@@, .?AVIEconItemInterface@@ in client.dll)
namespace GCSDK {
class CSharedObject {
public:
    virtual ~CSharedObject() {}
};
} // namespace GCSDK

class IEconItemInterface {
public:
    virtual ~IEconItemInterface() {}
};

class CEconItem : public GCSDK::CSharedObject, public IEconItemInterface {
public:
    CEconItem()
        : m_ulID(0)
        , m_ulOriginalID(0)
        , m_unAccountID(0)
        , m_unFlags30(0)
        , m_unInitState(0x1ffff)
        , m_pCustom(nullptr)
    {}

    uint64_t m_ulID;          // +0x10
    uint64_t m_ulOriginalID;  // +0x18
    void* m_pField20;         // +0x20
    uint32_t m_unAccountID;   // +0x28
    uint32_t m_unField2c;     // +0x2c
    uint32_t m_unFlags30;     // +0x30
    uint32_t m_unInitState;   // +0x34
    uint64_t m_InlineAttr[2]; // +0x38
    void* m_pCustom;          // +0x48
};

CEconItem* CreateEconItemInstance() { // src: guess - client.dll:0x9250f0
    return new CEconItem();
}

// --- Shared Panorama panel interface for batch 13 UI handlers ---
class IPanelBatch13 {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008();
    virtual const char* GetID(); // slot 9 (+0x48)
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void SetActive(bool bActive); // slot 70 (+0x230)
    virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void DispatchEvent(const char* pszEvent); // slot 136 (+0x440)
    virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149();
    virtual bool BHasClass(const char* pszClass); // slot 150 (+0x4b0)
    virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void SetHasClass(const char* pszClass, bool bHas); // slot 156 (+0x4e0)
    virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169();
    virtual void SetVisible(bool bVisible); // slot 170 (+0x550)
    virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181();
    virtual void ResetState(); // slot 182 (+0x5b0)
    virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189();
    virtual void v190(); virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195(); virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199();
    virtual void v200(); virtual void v201(); virtual void v202();
    virtual void SetInputEnabled(bool bEnabled); // slot 203 (+0x658)
    virtual void v204(); virtual void v205(); virtual void v206(); virtual void v207(); virtual void v208(); virtual void v209();
    virtual void v210(); virtual void v211(); virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215(); virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219();
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223(); virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228(); virtual void v229();
    virtual void v230(); virtual void v231(); virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235(); virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239();
    virtual void v240(); virtual void v241(); virtual void v242(); virtual void v243(); virtual void v244(); virtual void v245(); virtual void v246(); virtual void v247(); virtual void v248(); virtual void v249();
    virtual void v250(); virtual void v251(); virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255(); virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259();
    virtual void v260(); virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264(); virtual void v265(); virtual void v266(); virtual void v267(); virtual void v268(); virtual void v269();
    virtual void v270(); virtual void v271(); virtual void v272(); virtual void v273(); virtual void v274(); virtual void v275(); virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279();
    virtual void v280(); virtual void v281(); virtual void v282(); virtual void v283(); virtual void v284(); virtual void v285(); virtual void v286(); virtual void v287(); virtual void v288(); virtual void v289();
    virtual void v290(); virtual void v291();
    virtual int32_t GetAttributeInt(const char* pszName, int32_t nDefault); // slot 292 (+0x920)
};

struct PanelWrapperB13 {
    uint64_t m_Header;       // +0x00
    IPanelBatch13* m_pPanel; // +0x08
};

// --- 5 & 6: client.dll:0x1566a0 (93 B) & 0x157110 (95 B) ---
// src: str "DebugMenuOpen" at 0xd2d660
struct DebugMenuChild {
    uint64_t m_Header;       // +0x00
    IPanelBatch13* m_pPanel; // +0x08
    uint64_t m_Fields[43];   // +0x10..+0x168
    bool m_bOpen;            // +0x168
};

class CDACDebugMenuHandler {
public:
    uint64_t m_vtable;        // +0x00
    IPanelBatch13* m_pPanel;  // +0x08
    uint64_t m_Fields[46];    // +0x10..+0x180
    DebugMenuChild* m_pChild; // +0x180

    bool OpenDebugMenu();  // src: str "DebugMenuOpen", client.dll:0x1566a0
    bool ResetDebugMenu(); // src: guess - client.dll:0x157110
};

bool CDACDebugMenuHandler::OpenDebugMenu() {
    m_pChild->m_pPanel->ResetState();
    m_pChild->m_bOpen = true;
    m_pChild->m_pPanel->SetVisible(false);
    m_pPanel->DispatchEvent("DebugMenuOpen");
    return true;
}

bool CDACDebugMenuHandler::ResetDebugMenu() {
    m_pChild->m_pPanel->ResetState();
    m_pChild->m_bOpen = true;
    m_pChild->m_pPanel->SetVisible(false);
    m_pChild->m_pPanel->SetActive(true);
    return true;
}

// --- 7: client.dll:0x225710 (93 B) ---
// src: str "value" at 0xd36d38
int32_t ComparePanelValueAttrDesc(void* pCtx, const PanelWrapperB13* const* ppA, const PanelWrapperB13* const* ppB) {
    (void)pCtx;
    const PanelWrapperB13* pA = *ppA;
    const PanelWrapperB13* pB = *ppB;
    int32_t nA = pA->m_pPanel->GetAttributeInt("value", 0);
    int32_t nB = pB->m_pPanel->GetAttributeInt("value", 0);
    return (nA > nB) ? -1 : 1;
}

// --- 8: client.dll:0x191210 (108 B) ---
// src: guess - predicate setting a Panorama panel CSS class when its ID matches
struct SetClassByIdPredicate {
    void* m_pReserved;          // +0x00
    const char* const* m_ppID;  // +0x08
    const char* const* m_ppCls; // +0x10
    const bool* m_pbHasClass;   // +0x18
    bool* m_pbFound;            // +0x20

    bool operator()(PanelWrapperB13* const* ppItem) const {
        PanelWrapperB13* pItem = *ppItem;
        const char* pszId = pItem->m_pPanel->GetID();
        if (strcmp(pszId, *m_ppID) == 0) {
            pItem->m_pPanel->SetHasClass(*m_ppCls, *m_pbHasClass);
            *m_pbFound = true;
        }
        return true;
    }
};

bool InvokeSetClassByIdPredicate(const SetClassByIdPredicate* pPred, PanelWrapperB13* const* ppItem) {
    return (*pPred)(ppItem);
}

// --- 9: client.dll:0x143d50 (109 B) ---
// src: str "Hidden", "Collapsed"
class CDACCollapsiblePanel {
public:
    uint64_t m_vtable;          // +0x00
    IPanelBatch13* m_pPanel;    // +0x08
    uint64_t m_Fields[46];      // +0x10..+0x180
    PanelWrapperB13* m_pToggle; // +0x180

    bool HideIfVisible();
};

bool CDACCollapsiblePanel::HideIfVisible() {
    if (!m_pPanel->BHasClass("Hidden")) {
        m_pPanel->SetInputEnabled(false);
        m_pPanel->SetHasClass("Hidden", true);
        m_pToggle->m_pPanel->SetHasClass("Collapsed", false);
    }
    return true;
}

// --- 10: client.dll:0x15d350 (117 B) ---
// src: str "CDAC_UI_Hud::OnMatchWaitingForPlayers(), gamestate: %u\n", "HUDWaiting"
struct GameRulesState {
    uint64_t m_Fields[8];  // +0x00..+0x40
    uint32_t m_nGameState; // +0x40
};
extern GameRulesState* g_pDACGameRulesState; // src: client.dll:0x115a338
extern int32_t LOG_DAC_UI;                   // src: client.dll:0x115ac8c

class CDAC_UI_Hud {
public:
    uint64_t m_vtable;       // +0x00
    IPanelBatch13* m_pPanel; // +0x08

    bool OnMatchWaitingForPlayers();
};

bool CDAC_UI_Hud::OnMatchWaitingForPlayers() {
    uint32_t nState = (g_pDACGameRulesState == nullptr) ? 0 : g_pDACGameRulesState->m_nGameState;
    if (LoggingSystem_IsChannelEnabled(LOG_DAC_UI, 1)) {
        LoggingSystem_Log(LOG_DAC_UI, 1, "CDAC_UI_Hud::OnMatchWaitingForPlayers(), gamestate: %u\n", nState);
    }
    if (nState == 0) {
        m_pPanel->DispatchEvent("HUDWaiting");
    }
    return true;
}
