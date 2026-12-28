#pragma once
// src: RTTI (.?AVCLabel@panorama@@, .?AVCTextEntry@panorama@@, .?AVCHTML@panorama@@,
//            .?AVCHTMLSimpleNavigationWrapper@panorama@@ in client.dll);
//      imp:tier0.dll!V_vsnprintfWarnTrunc;
//      str "string", "bool";
//      verified against client.dll:0xb0b2d0..0xb93620 (CLabel/CSlider/CHTMLSimpleNavigationWrapper
//      factories, CTextEntry/CSlider panel-handle dispatchers, CHTML focus scroll & event desc,
//      CHTMLSimpleNavigationWrapper::OnMouseWheel, and CBufferString V_vsnprintfWarnTrunc formatters).
// Standalone Source 2 Panorama panel factory, handle dispatch & buffer format declarations
// (reads frozen panorama_panel2d.h, client_panorama_html.h, and panorama_style_helpers_p20.h
//  100% read-only; zero frozen-header edits, zero opaque filler, zero shadow structs, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/client_panorama_html.h"
#include "source2/panorama_style_helpers_p20.h"

extern "C" __declspec(dllimport) int V_vsnprintfWarnTrunc(char* pDest, int maxLen, bool bWarn, const char* pFormat, va_list params); // src: imp:tier0.dll!V_vsnprintfWarnTrunc

namespace panorama {

// ---------------------------------------------------------------------------
// 1. CLabel & CSlider panel factories (client.dll:0xb0b2d0, 0xb74370)
// ---------------------------------------------------------------------------
CLabel* CreateLabelPanel(const char* pszId, IUIPanelFactoryParent* pParent); // src: client.dll:0xb0b2d0 (129 B)

class CSliderPanelAlloc : public CPanel2D {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0
    CSliderPanelAlloc(void* pParent2D, const char* pszId); // src: client.dll:0xb73380

    CPanel2D* m_pTrackPanel;   // +0x20
    CPanel2D* m_pProgressBar;  // +0x28
    CPanel2D* m_pThumbPanel;   // +0x30
    float m_flMinValue;        // +0x38
    float m_flMaxValue;        // +0x3c
    float m_flCurrentValue;    // +0x40
    float m_flIncrement;       // +0x44
    bool m_bHorizontal;        // +0x48
    bool m_bDragging;          // +0x49
    uint16_t m_nSliderFlags;   // +0x4a
    float m_flDragOffset;      // +0x4c
    void* m_pStyleTarget;      // +0x50
    void* m_pChangeCallback;   // +0x58
    uint64_t m_nDragHandle;    // +0x60
    uint64_t m_nSliderState;   // +0x68
};
static_assert(sizeof(CSliderPanelAlloc) == 0x70, "CSliderPanelAlloc size");

CSliderPanelAlloc* CreateSliderPanel(const char* pszId, IUIPanelFactoryParent* pParent); // src: client.dll:0xb74370 (129 B)

// ---------------------------------------------------------------------------
// 2. CTextEntry & CSlider panel-handle dispatchers (inherits frozen CTextEntry / CPanel2D)
// ---------------------------------------------------------------------------
class ITextEntryWindowView {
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
    virtual void v64(); virtual void v65();
    virtual bool BIsInputSuppressed(); // slot 66 (+0x210)
};

class IUITextEntryEngine {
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
    virtual CUIHandle64* MakePanelHandle(CUIHandle64* pOut, IUIPanel* pPanel); // slot 34 (+0x110)
    virtual IUIPanel* ResolvePanelHandle(const CUIHandle64* pHandle);          // slot 35 (+0x118)
};
extern IUITextEntryEngine* g_pTextEntryEngine; // src: client.dll:0x1121670

class CTextEntryHandleOps : public CTextEntry {
public:
    void OnFocusTargetChanged(const CUIHandle64* pHandle); // src: client.dll:0xb6fa40

    bool OnWindowFocusChanged(void* pUnused, uint8_t nState); // src: client.dll:0xb69bf0 (138 B)
};

// ---------------------------------------------------------------------------
// 3. CHTMLSimpleNavigationWrapper (src: RTTI .?AVCHTMLSimpleNavigationWrapper@panorama@@, sizeof 0x30)
//    & CHTML focus scroll / event descriptor
// ---------------------------------------------------------------------------
class IUINavHostPanel {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044();
    virtual IUIPanel* FindChildTraverse(const char* pszId); // slot 45 (+0x168)
};

class IHTMLWheelTarget {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual bool OnMouseWheel(void* pEvent); // slot 18 (+0x90)
};

struct CNavSymbol : public CPanoramaSymbol {
    CNavSymbol() { m_nId = 0xFFFF; }
    const char* String() const; // src: client.dll:0xaff650
};
static_assert(sizeof(CNavSymbol) == 2, "CNavSymbol size");

class CHTML;

class CHTMLSimpleNavigationWrapper : public CPanel2D {
public:
    // Inline in the panel factory client.dll:0xb7eb40 (p2): the flag is cleared before the base-class vtable store is
    // replaced, the wrapped panel pointer after the symbol (shipped store order +0x2a, vtable, +0x28, +0x20).
    CHTMLSimpleNavigationWrapper(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID), m_bForwarding(false)
    {
        m_pWrappedHTML = nullptr;
    }

    bool OnMouseWheel(void* pEvent); // src: client.dll:0xb841d0 (126 B)
    virtual bool OnGamePadAnalog(const GamePadData_t& code) override; // slot 13: client.dll:0xb801e0
    virtual bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0xb7c8d0 (str "wrappedhtmlid")

    union {
        IHTMLWheelTarget* m_pWrappedHTML; // +0x20
        CHTML* m_pHTMLPanel;              // +0x20
    };
    CNavSymbol m_symWrappedId;            // +0x28
    bool m_bForwarding;                   // +0x2a
};
static_assert(offsetof(CHTMLSimpleNavigationWrapper, m_pWrappedHTML) == 0x20, "CHTMLSimpleNavigationWrapper::m_pWrappedHTML");
static_assert(offsetof(CHTMLSimpleNavigationWrapper, m_symWrappedId) == 0x28, "CHTMLSimpleNavigationWrapper::m_symWrappedId");
static_assert(offsetof(CHTMLSimpleNavigationWrapper, m_bForwarding) == 0x2a, "CHTMLSimpleNavigationWrapper::m_bForwarding");
static_assert(sizeof(CHTMLSimpleNavigationWrapper) == 0x30, "CHTMLSimpleNavigationWrapper size");

void* BuildHTMLLoadURLEventDesc(void* pOutDesc, void* pMeta); // src: client.dll:0xb7ef60 (79 B)

class IHTMLFocusHostPanel {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167();
    virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171();
    virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175();
    virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183();
    virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187();
    virtual void v188(); virtual void v189(); virtual void v190(); virtual void v191();
    virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199();
    virtual void v200(); virtual void v201(); virtual void v202(); virtual void v203();
    virtual void v204(); virtual void v205(); virtual void v206(); virtual void v207();
    virtual void v208(); virtual void v209(); virtual void v210(); virtual void v211();
    virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215();
    virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219();
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223();
    virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227();
    virtual void v228(); virtual void v229(); virtual void v230(); virtual void v231();
    virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235();
    virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239();
    virtual void v240(); virtual void v241(); virtual void v242(); virtual void v243();
    virtual void v244(); virtual void v245(); virtual void v246(); virtual void v247();
    virtual void v248(); virtual void v249(); virtual void v250(); virtual void v251();
    virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255();
    virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259();
    virtual void v260(); virtual void v261(); virtual void v262(); virtual void v263();
    virtual void v264(); virtual void v265(); virtual void v266(); virtual void v267();
    virtual void v268(); virtual void v269(); virtual void v270(); virtual void v271();
    virtual void v272(); virtual void v273();
    virtual bool BIsPanelVisible();               // slot 274 (+0x890)
    virtual void v275(); virtual void v276(); virtual void v277(); virtual void v278();
    virtual void v279(); virtual void v280(); virtual void v281(); virtual void v282();
    virtual void v283(); virtual void v284(); virtual void v285(); virtual void v286();
    virtual void v287(); virtual void v288(); virtual void v289(); virtual void v290();
    virtual void v291(); virtual void v292(); virtual void v293(); virtual void v294();
    virtual void v295(); virtual void v296(); virtual void v297(); virtual void v298();
    virtual void v299(); virtual void v300(); virtual void v301(); virtual void v302();
    virtual void v303(); virtual void v304(); virtual void v305(); virtual void v306();
    virtual void v307(); virtual void v308(); virtual void v309(); virtual void v310();
    virtual void v311(); virtual void v312(); virtual void v313(); virtual void v314();
    virtual void v315(); virtual void v316(); virtual void v317(); virtual void v318();
    virtual void v319();
    virtual void SetNeedsRedraw(bool bRedraw);    // slot 320 (+0xa00)
};

class CHTMLFocusScrollOps : public CHTML {
public:
    void UpdateBrowserVisibility(bool bVisible); // src: client.dll:0xb861c0
    bool OnFocusChangedScroll();                 // src: client.dll:0xb82630 (59 B)
};

// ---------------------------------------------------------------------------
// 4. Fixed-capacity CUtlBufferString Format / AppendFormat (client.dll:0xb90b30, 0xb93620, exact-refs)
// ---------------------------------------------------------------------------
class CFixedBufferString32 {
public:
    virtual void ResetBuffer(); // slot 0 (+0x00)

    bool m_bWarnTrunc;    // +0x08
    char m_szBuffer[32];  // +0x09..+0x29
    int32_t m_nLength;    // +0x2c

    const char* Format(const char* pszFmt, ...); // src: client.dll:0xb90b30 (78 B, exact-refs)
};
static_assert(offsetof(CFixedBufferString32, m_szBuffer) == 0x09, "CFixedBufferString32::m_szBuffer");
static_assert(offsetof(CFixedBufferString32, m_nLength) == 0x2c, "CFixedBufferString32::m_nLength");

class CFixedBufferString8K {
public:
    virtual void ResetBuffer(); // slot 0 (+0x00)

    bool m_bWarnTrunc;      // +0x08
    char m_szBuffer[8192];  // +0x09..+0x2009
    int32_t m_nLength;      // +0x200c

    void AppendFormat(const char* pszFmt, ...); // src: client.dll:0xb93620 (93 B, exact-refs)
};
static_assert(offsetof(CFixedBufferString8K, m_szBuffer) == 0x09, "CFixedBufferString8K::m_szBuffer");
static_assert(offsetof(CFixedBufferString8K, m_nLength) == 0x200c, "CFixedBufferString8K::m_nLength");

} // namespace panorama
