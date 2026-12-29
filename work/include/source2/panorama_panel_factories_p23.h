#pragma once
// src: RTTI (.?AVCPanel2D@panorama@@, .?AVCImagePanel@panorama@@, .?AVCHorizontalSplitter@panorama@@,
//            .?AVCVerticalSplitter@panorama@@, .?AVCDebugPanel@panorama@@,
//            .?AVCDebugIndividualStyle@panorama@@, .?AVCDebugStyleAnimation@panorama@@,
//            .?AVCDebugInheritedStylesHeader@panorama@@, .?AVCDebugStyleSeparator@panorama@@,
//            .?AVCTextInputDaisyGroup@panorama@@, .?AVCTextInputPickPanel@panorama@@,
//            .?AVCTabContents@panorama@@ in client.dll);
//      str "file://{resources}/layout/debuginheritedstylesheader.xml",
//          "file://{resources}/layout/textinput/text_input_daisy_group.xml";
//      verified against client.dll:0xaf67a0, 0xb034c0, 0xb03560, 0xb075c0, 0xb90980, 0xb95550,
//                       0xb955e0, 0xb95770, 0xb95890, 0xba8980, 0xbbb0d0, 0xbbb160.
// Standalone Source 2 Panorama CreatePanel factories header
// (reads frozen panorama_panel2d.h and panorama_style_helpers_p20.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/panorama_style_helpers_p20.h"

namespace panorama {

// Helper host panel view for layout loading & input/redraw flags (slots 12, 164, 320)
class IUIPanelFactoryHostView {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual bool LoadLayout(const char* pszPath, bool bOverride, bool bPartial); // slot 12 (+0x60)
    virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016();
    virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020();
    virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028();
    virtual void v029(); virtual void v030(); virtual void v031(); virtual void v032();
    virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036();
    virtual void v037(); virtual void v038(); virtual void v039(); virtual void v040();
    virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048();
    virtual void v049(); virtual void v050(); virtual void v051(); virtual void v052();
    virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056();
    virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060();
    virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068();
    virtual void v069(); virtual void v070(); virtual void v071(); virtual void v072();
    virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076();
    virtual void v077(); virtual void v078(); virtual void v079(); virtual void v080();
    virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088();
    virtual void v089(); virtual void v090(); virtual void v091(); virtual void v092();
    virtual void v093(); virtual void v094(); virtual void v095(); virtual void v096();
    virtual void v097(); virtual void v098(); virtual void v099(); virtual void v100();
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
    virtual void v161(); virtual void v162(); virtual void v163();
    virtual void SetAcceptsInput(bool bAccepts); // slot 164 (+0x520)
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
    virtual void v269(); virtual void v270(); virtual void v271(); virtual void v272();
    virtual void v273(); virtual void v274(); virtual void v275(); virtual void v276();
    virtual void v277(); virtual void v278(); virtual void v279(); virtual void v280();
    virtual void v281(); virtual void v282(); virtual void v283(); virtual void v284();
    virtual void v285(); virtual void v286(); virtual void v287(); virtual void v288();
    virtual void v289(); virtual void v290(); virtual void v291(); virtual void v292();
    virtual void v293(); virtual void v294(); virtual void v295(); virtual void v296();
    virtual void v297(); virtual void v298(); virtual void v299(); virtual void v300();
    virtual void v301(); virtual void v302(); virtual void v303(); virtual void v304();
    virtual void v305(); virtual void v306(); virtual void v307(); virtual void v308();
    virtual void v309(); virtual void v310(); virtual void v311(); virtual void v312();
    virtual void v313(); virtual void v314(); virtual void v315(); virtual void v316();
    virtual void v317(); virtual void v318(); virtual void v319();
    virtual void SetNeedsRedraw(bool bRedraw); // slot 320 (+0xa00)
};

class IUIEventRegisterEngine {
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
    virtual void RegisterEventHandler(const CUIEventType* pType, CPanel2D* pPanel, const CUtlAbstractDelegate* pDel); // slot 40 (+0x140)
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void RegisterGlobalEventHandler(const CUIEventType* pType, const CUtlAbstractDelegate* pDel); // slot 45 (+0x168)
};
extern IUIEventRegisterEngine* g_pUIEventRegisterEngine; // src: client.dll:0x1121670

// Base wrapper inheriting frozen CPanel2D read-only for 2-arg extern ctor (src: client.dll:0xaf5d30)
class CPanel2DTwoArgBase : public CPanel2D {
public:
    CPanel2DTwoArgBase(CPanel2D* pParent, const char* pszId); // src: client.dll:0xaf5d30
};
static_assert(sizeof(CPanel2DTwoArgBase) == sizeof(CPanel2D), "CPanel2DTwoArgBase size");

// 1. CreatePanel_Image (0xb075c0, 129 B) — uses frozen CImagePanel directly!
CImagePanel* CreatePanel_Image(const char* pszId, IUIPanelFactoryParent* pParent); // 129 B

// 2. Zero-extra-field 0x20-byte panel factories (0xb955e0, 0xb95890)
class CDebugInheritedStylesHeader : public CPanel2DTwoArgBase {
public:
    CDebugInheritedStylesHeader(CPanel2D* pParent, const char* pszId)
        : CPanel2DTwoArgBase(pParent, pszId) {
        static_cast<IUIPanelFactoryHostView*>(static_cast<void*>(m_pPanel))->LoadLayout(
            "file://{resources}/layout/debuginheritedstylesheader.xml", false, false);
    }
};
static_assert(sizeof(CDebugInheritedStylesHeader) == 0x20, "CDebugInheritedStylesHeader size");

class CDebugStyleSeparator : public CPanel2DTwoArgBase {
public:
    CDebugStyleSeparator(CPanel2D* pParent, const char* pszId)
        : CPanel2DTwoArgBase(pParent, pszId) {}
};
static_assert(sizeof(CDebugStyleSeparator) == 0x20, "CDebugStyleSeparator size");

// 3. Splitter & TabContents panel factories (0xb034c0, 0xb03560, 0xba8980)
class CHorizontalSplitter : public CPanel2DTwoArgBase {
public:
    virtual ~CHorizontalSplitter() {}
    CHorizontalSplitter(CPanel2D* pParent, const char* pszId)
        : CPanel2DTwoArgBase(pParent, pszId) {
        static_cast<IUIPanelFactoryHostView*>(static_cast<void*>(m_pPanel))->SetAcceptsInput(true);
        static_cast<IUIPanelFactoryHostView*>(static_cast<void*>(m_pPanel))->SetNeedsRedraw(true);
        m_bDragging = false;
        m_flLastMoveTime = 0.0f;
    }
    virtual void OnMouseMove(float x, float y) override; // slot 19 client.dll:0xb04600

    float m_flLastMoveTime; // +0x20 guess: name; frame time of the last resize (client.dll:0xb048cd)
    bool m_bDragging;       // +0x24
};
static_assert(sizeof(CHorizontalSplitter) == 0x28, "CHorizontalSplitter size");

class CVerticalSplitter : public CPanel2DTwoArgBase {
public:
    CVerticalSplitter(CPanel2D* pParent, const char* pszId)
        : CPanel2DTwoArgBase(pParent, pszId) {
        static_cast<IUIPanelFactoryHostView*>(static_cast<void*>(m_pPanel))->SetAcceptsInput(true);
        static_cast<IUIPanelFactoryHostView*>(static_cast<void*>(m_pPanel))->SetNeedsRedraw(true);
        m_bDragging = false;
        m_flLastMoveTime = 0.0;
    }
    virtual void OnMouseMove(float x, float y) override; // slot 19 client.dll:0xb048f0

    double m_flLastMoveTime; // +0x20 guess: name; frame time of the last resize (client.dll:0xb04baf)
    bool m_bDragging;        // +0x28
};
static_assert(sizeof(CVerticalSplitter) == 0x30, "CVerticalSplitter size");

extern CUIEventType g_EventType_PickPanelDebounce; // src: client.dll:0x104de30
extern CUIEventType g_EventType_TabSelected;       // src: client.dll:0x104d2d0

class CTabContents : public CPanel2DTwoArgBase {
public:
    virtual ~CTabContents() {}
    virtual bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override; // slot 25: client.dll:0xba84b0
    bool OnTabSelected(); // src: client.dll:0xba8b70

    CTabContents(CPanel2D* pParent, const char* pszId)
        : CPanel2DTwoArgBase(pParent, pszId)
        , m_bSelected(false) {
        if (g_pUIEventRegisterEngine) {
            CUtlAbstractDelegate del;
            del.m_pObject = this;
            bool (CTabContents::*pfn)() = &CTabContents::OnTabSelected;
            del.m_pfnMethod = *static_cast<void* const*>(static_cast<const void*>(&pfn));
            CUIEventType evType = g_EventType_TabSelected;
            g_pUIEventRegisterEngine->RegisterGlobalEventHandler(&evType, &del);
        }
    }

    // guess: names. BSetProperties (client.dll:0xba84b0) fills both; the handler 0xba8b70 compares the second one with the tab.
    CUtlString m_strTabGroup; // +0x20
    CUtlString m_strTabID;    // +0x28
    bool m_bSelected;         // +0x30
};
static_assert(sizeof(CTabContents) == 0x38, "CTabContents size");

// 4. Out-of-line ctor 129 B panel factories (0xb95550, 0xb90980, 0xb95770)
class CDebugIndividualStyleAlloc : public CPanel2D {
public:
    CDebugIndividualStyleAlloc(CPanel2D* pParent, const char* pszId); // src: client.dll:0xb914e0

    CPanoramaSymbol m_symProperty; // +0x20
    int32_t m_nSourceFlags;        // +0x24
    CPanel2D* m_pNameLabel;        // +0x28
    CPanel2D* m_pValueLabel;       // +0x30
};
static_assert(sizeof(CDebugIndividualStyleAlloc) == 0x38, "CDebugIndividualStyleAlloc size");

class CDebugPanel : public CPanel2D {
public:
    CDebugPanel(CPanel2D* pParent, const char* pszId); // src: client.dll:0xb8e190

    CPanel2D* m_pTreePanel;    // +0x20
    CPanel2D* m_pLayoutPanel;  // +0x28
    CPanel2D* m_pStylePanel;   // +0x30
    CPanel2D* m_pInspectPanel; // +0x38
};
static_assert(sizeof(CDebugPanel) == 0x40, "CDebugPanel size");

class CDebugStyleAnimationAlloc : public CPanel2D {
public:
    CDebugStyleAnimationAlloc(CPanel2D* pParent, const char* pszId); // src: client.dll:0xb91600

    int32_t m_nAnimIndex;      // +0x20
    int32_t m_nReserved24;     // +0x24
    int32_t m_nActiveFlags;    // +0x28
    int32_t m_nReserved2C;     // +0x2c
    CPanel2D* m_pNameLabel;    // +0x30
    CPanel2D* m_pStateLabel;   // +0x38
    CPanel2D* m_pFramesPanel;  // +0x40
};
static_assert(sizeof(CDebugStyleAnimationAlloc) == 0x48, "CDebugStyleAnimationAlloc size");

CDebugInheritedStylesHeader* CreatePanel_DebugInheritedStylesHeader(const char* pszId, IUIPanelFactoryParent* pParent); // 140 B
CDebugStyleSeparator* CreatePanel_DebugStyleSeparator(const char* pszId, IUIPanelFactoryParent* pParent);               // 117 B
CHorizontalSplitter* CreatePanel_HorizontalSplitter(const char* pszId, IUIPanelFactoryParent* pParent);                 // 158 B
CVerticalSplitter* CreatePanel_VerticalSplitter(const char* pszId, IUIPanelFactoryParent* pParent);                     // 159 B
CTabContents* CreatePanel_TabContents(const char* pszId, IUIPanelFactoryParent* pParent);                               // 201 B
CDebugIndividualStyleAlloc* CreatePanel_DebugIndividualStyle(const char* pszId, IUIPanelFactoryParent* pParent);        // 129 B
CDebugPanel* CreatePanel_DebugPanel(const char* pszId, IUIPanelFactoryParent* pParent);                                 // 129 B
CDebugStyleAnimationAlloc* CreatePanel_DebugStyleAnimation(const char* pszId, IUIPanelFactoryParent* pParent);          // 129 B

} // namespace panorama

// Global-namespace Panorama text-input panels (RTTI: .?AVCTextInputDaisyGroup@@, .?AVCTextInputPickPanel@@)
class CTextInputDaisyGroup : public panorama::CPanel2DTwoArgBase {
public:
    CTextInputDaisyGroup(panorama::CPanel2D* pParent, const char* pszId)
        : panorama::CPanel2DTwoArgBase(pParent, pszId) {
        static_cast<panorama::IUIPanelFactoryHostView*>(static_cast<void*>(m_pPanel))->LoadLayout(
            "file://{resources}/layout/textinput/text_input_daisy_group.xml", false, false);
    }
};
static_assert(sizeof(CTextInputDaisyGroup) == 0x20, "CTextInputDaisyGroup size");

class CTextInputPickPanel : public panorama::CPanel2DTwoArgBase {
public:
    virtual ~CTextInputPickPanel() {}
    bool OnDebouncePicked(); // src: client.dll:0xbbc910

    CTextInputPickPanel(panorama::CPanel2D* pParent, const char* pszId)
        : panorama::CPanel2DTwoArgBase(pParent, pszId)
        , m_nSelectedIndex(0)
        , m_bActive(false) {
        if (panorama::g_pUIEventRegisterEngine) {
            panorama::CUtlAbstractDelegate del;
            del.m_pObject = this;
            bool (CTextInputPickPanel::*pfn)() = &CTextInputPickPanel::OnDebouncePicked;
            del.m_pfnMethod = *static_cast<void* const*>(static_cast<const void*>(&pfn));
            CUIEventType evType = panorama::g_EventType_PickPanelDebounce;
            panorama::g_pUIEventRegisterEngine->RegisterEventHandler(&evType, this, &del);
        }
    }

    int32_t m_nSelectedIndex; // +0x20
    bool m_bActive;           // +0x24
};
static_assert(sizeof(CTextInputPickPanel) == 0x28, "CTextInputPickPanel size");

CTextInputDaisyGroup* CreatePanel_TextInputDaisyGroup(const char* pszId, panorama::IUIPanelFactoryParent* pParent); // 140 B
CTextInputPickPanel* CreatePanel_TextInputPickPanel(const char* pszId, panorama::IUIPanelFactoryParent* pParent);   // 195 B
