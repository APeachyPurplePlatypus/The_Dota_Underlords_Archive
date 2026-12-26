#pragma once
// src: RTTI (.?AVCPanel2D@panorama@@, .?AVCTooltip@panorama@@, .?AVCEdgeScrollBar@panorama@@,
//            .?AVCNumberEntry@panorama@@ in client.dll);
//      str "Text", "HorizontalScrollBar", "VerticalScrollBar", "target",
//          "DragZoomSlowTransition", "DragZoomFastTransition", "float", "bool";
//      verified against client.dll:0xb00d30..0xbad160 (Panorama toggle, drag-schedule cancel,
//      CTooltip lifecycle, CEdgeScrollBar factory, CVerticalScrollForwardingPanel, CNumberEntry,
//      and CDragZoom handlers).
// Standalone Source 2 Panorama widget operations declarations
// (reads frozen panorama_panel2d.h, panorama_tooltip_base.h, panorama_style_helpers_p20.h,
//  and loading_spawn_group.h 100% read-only; zero frozen-header edits, zero opaque filler,
//  zero shadow structs, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/panorama_tooltip_base.h"
#include "source2/panorama_style_helpers_p20.h"
#include "source2/loading_spawn_group.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 1. Toggle button check/toggle handlers (client.dll:0xb00d30, 0xb00d50, exact-refs)
// ---------------------------------------------------------------------------
class IUIPanelToggleView {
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
    virtual bool BIsChecked(); // slot 192 (+0x600)
};

class IToggleClientOps {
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
    virtual void SetChecked(bool bChecked); // slot 68 (+0x220)
};

class CToggleButtonOps : public CPanel2D {
public:
    bool OnCheckEnabled();  // src: client.dll:0xb00d30 (22 B, exact-refs)
    bool OnToggleChecked(); // src: client.dll:0xb00d50 (48 B, exact-refs)
};

// ---------------------------------------------------------------------------
// 2. Scheduled drag cancel (client.dll:0xbad160, 57 B, exact-refs)
// ---------------------------------------------------------------------------
class CPanelDragScheduleOps : public CPanel2D {
public:
    void* m_pDragSource;                 // +0x20
    void* m_pDragTarget;                 // +0x28
    float m_flStartX;                    // +0x30
    float m_flStartY;                    // +0x34
    uint64_t m_nDragFlags;               // +0x38
    CUIScheduledEventHandle m_hSchedule; // +0x40..+0x50
    void* m_pDragVisual;                 // +0x50
    void* m_pDragCallback;               // +0x58
    uint64_t m_nDragDeltaXY;             // +0x60
    int32_t m_nDragState;                // +0x68

    bool OnCancelDrag(); // src: client.dll:0xbad160 (57 B, exact-refs)
};
static_assert(offsetof(CPanelDragScheduleOps, m_hSchedule) == 0x40, "CPanelDragScheduleOps::m_hSchedule");
static_assert(offsetof(CPanelDragScheduleOps, m_nDragDeltaXY) == 0x60, "CPanelDragScheduleOps::m_nDragDeltaXY");
static_assert(offsetof(CPanelDragScheduleOps, m_nDragState) == 0x68, "CPanelDragScheduleOps::m_nDragState");

// ---------------------------------------------------------------------------
// 3. CTooltip operations (inherits frozen CTooltip read-only, 0 duplicated fields)
// ---------------------------------------------------------------------------
class IUITooltipHostPanel {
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
    virtual void v44(); virtual void v45(); virtual void v46();
    virtual IUIPanel* FindChild(const char* pszId); // slot 47 (+0x178)
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77();
    virtual void EnsureLayoutComplete();            // slot 78 (+0x270)
};

class CTooltipOps : public CTooltip {
public:
    void UpdateTooltipPosition();                  // src: client.dll:0xb766b0
    void BaseOnInitialized();                      // src: client.dll:0xaf9f90

    void OnLayoutComplete();                       // src: client.dll:0xb76380 (46 B)
};
static_assert(sizeof(CTooltipOps) == sizeof(CTooltip), "CTooltipOps size");

class CTooltipTitleTextOps : public CTooltipOps {
public:
    CPanel2D* m_pTextPanel; // +0x30

    void OnInitialized(); // src: client.dll:0xb76170 (72 B)
};
static_assert(offsetof(CTooltipTitleTextOps, m_pTextPanel) == 0x30, "CTooltipTitleTextOps::m_pTextPanel");

// ---------------------------------------------------------------------------
// 4. EdgeScrollBar factories (client.dll:0xba3af0, 0xba3ba0)
// ---------------------------------------------------------------------------
class IUIPanelScrollCreateHost {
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
    virtual void v272(); virtual void v273(); virtual void v274(); virtual void v275();
    virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279();
    virtual void v280(); virtual void v281(); virtual void v282(); virtual void v283();
    virtual void v284(); virtual void v285(); virtual void v286(); virtual void v287();
    virtual void v288(); virtual void v289(); virtual void v290(); virtual void v291();
    virtual void v292(); virtual void v293(); virtual void v294(); virtual void v295();
    virtual void v296(); virtual void v297(); virtual void v298(); virtual void v299();
    virtual void v300(); virtual void v301(); virtual void v302(); virtual void v303();
    virtual void v304(); virtual void v305(); virtual void v306(); virtual void v307();
    virtual void v308(); virtual void v309(); virtual void v310(); virtual void v311();
    virtual void v312(); virtual void v313(); virtual void v314(); virtual void v315();
    virtual void v316(); virtual void v317(); virtual void v318(); virtual void v319();
    virtual void v320();
    virtual void SetSuppressPanelCreateEvents(bool bSuppress); // slot 321 (+0xa08)
};

class CEdgeScrollBarCreate : public CEdgeScrollBar {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0
    CEdgeScrollBarCreate(CPanel2D* pParent, const char* pszId, bool bHorizontal, bool bOverlay); // src: client.dll:0xba2d20
};
static_assert(sizeof(CEdgeScrollBarCreate) == 0xa8, "CEdgeScrollBarCreate size");

class CPanel2DScrollFactoryOps : public CPanel2D {
public:
    bool m_bOverlayScrollBar; // +0x20

    IUIScrollBar* CreateHorizontalScrollBar(float flPos); // src: client.dll:0xba3af0 (168 B)
    IUIScrollBar* CreateVerticalScrollBar(float flPos);   // src: client.dll:0xba3ba0 (168 B)
};
static_assert(offsetof(CPanel2DScrollFactoryOps, m_bOverlayScrollBar) == 0x20, "CPanel2DScrollFactoryOps::m_bOverlayScrollBar");

// ---------------------------------------------------------------------------
// 5. CVerticalScrollForwardingPanel (client.dll:0xba5480)
// ---------------------------------------------------------------------------
class CVerticalScrollForwardingPanel : public CPanel2D {
public:
    // Inline in the panel factory client.dll:0xba5500 (p2).
    CVerticalScrollForwardingPanel(CPanel2D* pParent, const char* pchPanelID) : CPanel2D(pParent, pchPanelID)
    {
        m_pPanel->SetAcceptsInput(true);
    }

    bool BaseSetProperty(const CPanelSym16& sym, const char* pszVal);      // src: client.dll:0xaf6260
    bool BSetProperty(const CPanelSym16* pSym, const char* pszVal);        // src: client.dll:0xba5480 (116 B)

    CUtlStringAssignable m_strTarget; // +0x20
    CPanelPtr<IUIPanel> m_pTarget;    // +0x28 guess: name (panel handle next to the target id; the constructor stores
                                      //       the invalid handle there, allocation size 0x30)
};
static_assert(sizeof(CVerticalScrollForwardingPanel) == 0x30, "CVerticalScrollForwardingPanel size");
static_assert(offsetof(CVerticalScrollForwardingPanel, m_strTarget) == 0x20, "CVerticalScrollForwardingPanel::m_strTarget");

// ---------------------------------------------------------------------------
// 6. CNumberEntry (src: RTTI .?AVCNumberEntry@panorama@@, sizeof == 0x50)
// ---------------------------------------------------------------------------
struct CNumberWheelEvent {
    uint32_t m_nEventType; // +0x00
    uint32_t m_nFlags;     // +0x04
    float m_flX;           // +0x08
    float m_flY;           // +0x0c
    int32_t m_nDelta;      // +0x10
};
static_assert(offsetof(CNumberWheelEvent, m_nDelta) == 0x10, "CNumberWheelEvent::m_nDelta");

class CNumberEntry : public CPanel2D {
public:
    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0
    CNumberEntry(void* pParent2D, const char* pszId); // src: client.dll:0xba5a40

    bool BIsClientPanelEvent(CPanoramaSymbol symEvent) override; // slot 24, client.dll:0xba5ce0 (161 B)

    void SetValue(int32_t nValue, bool bNotify); // src: client.dll:0xba68a0

    bool OnDecrement();                          // src: client.dll:0xba64d0 (25 B)
    bool OnIncrement();                          // src: client.dll:0xba64f0 (25 B)
    bool OnMouseWheel(const CNumberWheelEvent* pEvt); // src: client.dll:0xba6870 (43 B)

    CPanel2D* m_pTextEntry; // +0x20
    CPanel2D* m_pIncButton; // +0x28
    CPanel2D* m_pDecButton; // +0x30
    int32_t m_nMinValue;    // +0x38
    int32_t m_nMaxValue;    // +0x3c
    int32_t m_nIncrement;   // +0x40
    int32_t m_nValue;       // +0x44
    uint64_t m_nEntryFlags; // +0x48
};
static_assert(offsetof(CNumberEntry, m_nIncrement) == 0x40, "CNumberEntry::m_nIncrement");
static_assert(offsetof(CNumberEntry, m_nValue) == 0x44, "CNumberEntry::m_nValue");
static_assert(sizeof(CNumberEntry) == 0x50, "CNumberEntry size");

CNumberEntry* CreateNumberEntryPanel(const char* pszId, IUIPanelFactoryParent* pParent); // src: client.dll:0xba6440 (129 B)

// ---------------------------------------------------------------------------
// 7. CDragZoom handlers & event descriptor (client.dll:0xba9c30..0xba9f60)
// ---------------------------------------------------------------------------
void* BuildDragZoomEventDesc(void* pOutDesc, void* pMeta); // src: client.dll:0xba9c30 (66 B)

class IDragZoomWindow {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void SetCursorShape(int32_t eCursor); // slot 26 (+0xd0)
};

struct CDragZoomMouseData {
    uint32_t m_nEventType; // +0x00
    int32_t m_nButton;     // +0x04
    uint32_t m_nFlags;     // +0x08
};
static_assert(offsetof(CDragZoomMouseData, m_nFlags) == 0x08, "CDragZoomMouseData::m_nFlags");

class CDragZoomOps : public CPanel2D {
public:
    void SetZoomOffset(float flY, float flX);               // src: client.dll:0xbaa6f0
    bool BaseOnMouseEvent(const CDragZoomMouseData* pData); // src: client.dll:0x074440

    bool EventPanelLoaded(const CPanelPtr<IUIPanel>& hPanel); // src: client.dll:0xbaa4e0 (528 B, event "PanelLoaded"), named as in CPanel2D
    bool OnMouseDoubleClick(const MouseData_t& code);       // src: client.dll:0xba9eb0 (58 B)
    bool OnMouseDown(const CDragZoomMouseData* pData);      // src: client.dll:0xba9ef0 (99 B)
    bool OnMouseUp(const CDragZoomMouseData* pData);        // src: client.dll:0xba9f60 (112 B)

    float m_flAnchorX;       // +0x20
    float m_flAnchorY;       // +0x24
    float m_flMinZoom;       // +0x28
    float m_flMaxZoom;       // +0x2c
    bool m_bZoomEnabled;     // +0x30
    bool m_bDragging;        // +0x31
    uint16_t m_nZoomFlags;   // +0x32
    float m_flCurrentZoom;   // +0x34
    float m_flTargetZoom;    // +0x38
    float m_flZoomSpeed;     // +0x3c
    CPanel2D* m_pZoomChild;  // +0x40
    float m_flPanX;          // +0x48
    float m_flPanY;          // +0x4c
    float m_flVelX;          // +0x50
    float m_flVelY;          // +0x54
    double m_flLastTime;     // +0x58
    float m_flDragStartX;    // +0x60
    float m_flDragStartY;    // +0x64
    float m_flDragLastX;     // +0x68
    float m_flDragLastY;     // +0x6c
    int32_t m_nDragTicks;    // +0x70
    float m_flDamping;       // +0x74
    float m_flOverscroll;    // +0x78
    bool m_bClampEdges;      // +0x7c
    bool m_bDisableReset;    // +0x7d
    bool m_bSmoothDrag;      // +0x7e
    bool m_bHasMoved;        // +0x7f
};
static_assert(offsetof(CDragZoomOps, m_bDragging) == 0x31, "CDragZoomOps::m_bDragging");
static_assert(offsetof(CDragZoomOps, m_pZoomChild) == 0x40, "CDragZoomOps::m_pZoomChild");
static_assert(offsetof(CDragZoomOps, m_nDragTicks) == 0x70, "CDragZoomOps::m_nDragTicks");
static_assert(offsetof(CDragZoomOps, m_bDisableReset) == 0x7d, "CDragZoomOps::m_bDisableReset");
static_assert(offsetof(CDragZoomOps, m_bHasMoved) == 0x7f, "CDragZoomOps::m_bHasMoved");

} // namespace panorama
