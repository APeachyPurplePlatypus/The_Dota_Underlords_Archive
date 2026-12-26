#pragma once
// src: RTTI (.?AVCPanel2D@panorama@@, .?AVIUIScrollBar@panorama@@, .?AVCBaseScrollBar@panorama@@,
//            .?AVCStylePropertyTransform3D@panorama@@, .?AVCVideoPlayerVideoRenderer@panorama@@,
//            .?AVIUIEvent@panorama@@ in client.dll);
//      verified against client.dll:0xaf6110..0xbb99e0 (Panorama CPanel2D scroll/style/clone ops,
//      CStylePropertyTransform3D::BEquals, CStylePropertyIntScaleOps, CStyleRefPtr, CDebuggerTabPanel,
//      CVideoPlayerVideoRenderer dtor, CTypePoolIterOps, and CUIEvent/CUIPanelEvent Dispatch).
// Standalone Source 2 Panorama panel/style/event operations declarations
// (reads frozen panorama_panel2d.h, panorama_style_p16.h, and panorama_event.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero shadow structs, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <float.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/panorama_style_p16.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 1. Extended virtual interfaces for IUIPanel / IUIScrollBar / IUIStyleSet
//    (pure vtable views — zero data members, zero frozen-header edits)
// ---------------------------------------------------------------------------
struct CStyleLengthOut : public CStyleLength {
    CStyleLengthOut() : CStyleLength(FLT_MIN, 0) {}
};
static_assert(sizeof(CStyleLengthOut) == 8, "CStyleLengthOut size");

class IUIScrollBarExtended {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual float GetWindowSize();                                   // slot 8 (+0x40)
    virtual void SetScrollPosition(float flPos, bool bImmediate);    // slot 9 (+0x48)
    virtual void v10();
    virtual float GetScrollPos();                                    // slot 11 (+0x58)
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void ResetScroll();                                      // slot 17 (+0x88)
    virtual void SetScrollStep(int32_t nMode, int32_t nStep);        // slot 18 (+0x90)
    virtual void SetScrollVelocity(int32_t nMode, float flVel);      // slot 19 (+0x98)
};

class IUIStyleSetOps {
public:
    virtual void v000(); virtual void v001(); virtual void v002();
    virtual bool ApplyStyleRaw(void* a, void* b, void* c, bool d);   // slot 3 (+0x18)
    virtual void v004();
    virtual bool ApplyMutableA(void* a, void* b, void* c, bool d);   // slot 5 (+0x28)
    virtual bool ApplyMutableB(void* a, void* b, void* c, bool d);   // slot 6 (+0x30)
    virtual void v007(); virtual void v008(); virtual void v009(); virtual void v010();
    virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018();
    virtual void v019(); virtual void v020(); virtual void v021();
    virtual bool SetOpacity(float flVal);                            // slot 22 (+0xb0)
    virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026();
    virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030();
    virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038();
    virtual void v039(); virtual void v040(); virtual void v041(); virtual void v042();
    virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046();
    virtual void v047(); virtual void v048(); virtual void v049(); virtual void v050();
    virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058();
    virtual void v059(); virtual void v060(); virtual void v061(); virtual void v062();
    virtual void GetMarginY(CStyleLengthOut* pOut);                  // slot 63 (+0x1f8)
    virtual void SetBoundsA(const void* pVal);                       // slot 64 (+0x200)
    virtual void v065();
    virtual void GetMarginX(CStyleLengthOut* pOut);                  // slot 66 (+0x210)
    virtual void SetBoundsB(const void* pVal);                       // slot 67 (+0x218)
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
    virtual bool BHasProperty(const CStyleSymbol& sym);              // slot 128 (+0x400)
    virtual void RemoveProperty(const CStyleSymbol& sym);            // slot 129 (+0x408)
};

class IUIPanelExtended {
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
    virtual IUIStyleSetOps* GetStyle();                              // slot 68 (+0x220)
    virtual IUIStyleSetOps* GetMutableStyle();                       // slot 69 (+0x228)
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073();
    virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077();
    virtual void v078(); virtual void v079(); virtual void v080(); virtual void v081();
    virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085();
    virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093();
    virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097();
    virtual float GetContentWidth();                                 // slot 98 (+0x310)
    virtual float GetContentHeight();                                // slot 99 (+0x318)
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
    virtual bool BIsSelected();                                      // slot 192 (+0x600)
    virtual void v193(); virtual void v194(); virtual void v195(); virtual void v196();
    virtual void v197();
    virtual void SetAcceptsFocus(bool bAccepts);                     // slot 198 (+0x630)
    virtual void v199(); virtual void v200(); virtual void v201(); virtual void v202();
    virtual void v203(); virtual void v204(); virtual void v205(); virtual void v206();
    virtual void v207(); virtual void v208(); virtual void v209(); virtual void v210();
    virtual void v211(); virtual void v212(); virtual void v213(); virtual void v214();
    virtual void v215(); virtual void v216(); virtual void v217(); virtual void v218();
    virtual void v219(); virtual void v220();
    virtual void InvalidateStyle(bool bForce);                       // slot 221 (+0x6e8)
    virtual void v222(); virtual void v223(); virtual void v224(); virtual void v225();
    virtual void v226(); virtual void v227(); virtual void v228(); virtual void v229();
    virtual void v230(); virtual void v231(); virtual void v232(); virtual void v233();
    virtual void v234(); virtual void v235(); virtual void v236(); virtual void v237();
    virtual void v238(); virtual void v239(); virtual void v240(); virtual void v241();
    virtual void v242(); virtual void v243(); virtual void v244(); virtual void v245();
    virtual void v246(); virtual void v247(); virtual void v248(); virtual void v249();
    virtual void v250();
    virtual void ScrollRight();                                      // slot 251 (+0x7d8)
    virtual void ScrollLeft();                                       // slot 252 (+0x7e0)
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
    virtual void v317(); virtual void v318(); virtual void v319(); virtual void v320();
    virtual void v321();
    virtual IUIScrollBarExtended* GetHorizontalScrollBar();          // slot 322 (+0xa10)
    virtual IUIScrollBarExtended* GetVerticalScrollBar();            // slot 323 (+0xa18)
};

// ---------------------------------------------------------------------------
// 2. CPanel2D clone/style/scroll operations (inherits frozen CPanel2D read-only)
// ---------------------------------------------------------------------------
class CPanel2DExtendedOps : public CPanel2D {
public:
    static inline IUIPanelExtended* ExtPanel(IUIPanel* p) {
        return static_cast<IUIPanelExtended*>(static_cast<void*>(p));
    }

    bool BCanCloneSelf();                                                                     // src: client.dll:0xaf6110 (126 B, exact-refs)
    void RemoveStyleProperty(const CStyleSymbol* pSym);                                       // src: client.dll:0xaf63a0 (124 B, exact-refs)
    CPanel2D* GetSelfPanel2D();                                                               // src: client.dll:0xaf6420 (23 B, exact-refs)
    bool OnSetScrollBarsVelocity(void* pUnused, int32_t a, int32_t b, float flV, float flH);  // src: client.dll:0xaf6f00 (171 B, exact-refs)
    bool OnSetScrollBarsStep(void* pUnused, int32_t a, int32_t b, int32_t c, int32_t d);      // src: client.dll:0xaf6fb0 (169 B, exact-refs)
    bool OnResetScrollBars();                                                                 // src: client.dll:0xaf7060 (128 B, exact-refs)
    bool OnScrollPageHorizontal();                                                            // src: client.dll:0xaf79d0 (102 B, exact-refs)
    bool OnScrollPageVertical();                                                              // src: client.dll:0xaf7ab0 (102 B, exact-refs)
    bool OnScrollLeft();                                                                      // src: client.dll:0xaf8760 (58 B, exact-refs)
    bool OnScrollRight();                                                                     // src: client.dll:0xaf87a0 (58 B, exact-refs)
    bool OnSetAcceptsFocus(void* pUnused, bool bAccepts);                                     // src: client.dll:0xaf87e0 (28 B, exact-refs)
    float GetParentContentWidth();                                                            // src: client.dll:0xaf8f20 (67 B, exact-refs)
    float GetParentContentHeight();                                                           // src: client.dll:0xaf8f70 (67 B, exact-refs)
    bool ForwardStyleApply(void* a, void* b, void* c, bool d);                                // src: client.dll:0xaf9cb0 (80 B, exact-refs)
    CStyleLengthOut GetStyleMarginX();                                                        // src: client.dll:0xaf9dc0 (54 B, exact-refs)
    CStyleLengthOut GetStyleMarginY();                                                        // src: client.dll:0xaf9e00 (54 B, exact-refs)
    void SetVerticalScrollPosition(float flPos, bool bImmediate);                             // src: client.dll:0xafdf40 (67 B, exact-refs)
    void SetHorizontalScrollPosition(float flPos, bool bImmediate);                           // src: client.dll:0xafe2c0 (67 B, exact-refs)
    bool SetStyleOpacity(float flVal);                                                        // src: client.dll:0xafef40 (50 B, exact-refs)
    bool ForwardMutableStyleA(void* a, void* b, void* c, bool d);                             // src: client.dll:0xafef80 (80 B, exact-refs)
    bool ForwardMutableStyleB(void* a, void* b, void* c, bool d);                             // src: client.dll:0xafefd0 (80 B, exact-refs)
};
static_assert(sizeof(CPanel2DExtendedOps) == sizeof(CPanel2D), "CPanel2DExtendedOps size");

// ---------------------------------------------------------------------------
// 3. CBaseScrollBar offset/sync operations (inherits frozen CBaseScrollBar read-only)
// ---------------------------------------------------------------------------
class CHTMLHorizontalScrollBar : public CBaseScrollBar {
public:
    float GetScrollPos() override; // src: client.dll:0xaf8ff0 (56 B)
};

class CHTMLVerticalScrollBar : public CBaseScrollBar {
public:
    float GetScrollPos() override; // src: client.dll:0xaf9030 (56 B)
};

class CBaseScrollBarSyncOps : public CBaseScrollBar {
public:
    void SyncHorizontalScrollPos(); // src: client.dll:0xbabda0 (83 B, exact-refs)
    void SyncVerticalScrollPos();   // src: client.dll:0xbabe00 (83 B, exact-refs)
};

// ---------------------------------------------------------------------------
// 4. CStylePropertyTransform3D::BEquals & CStylePropertyIntScaleOps
//    (inherits frozen CStylePropertyTransform3D & CStyleProperty read-only)
// ---------------------------------------------------------------------------
class CTransform3DComparable : public CTransform3D {
public:
    virtual void v05() = 0;
    virtual bool BEquals(const CTransform3D* pOther) const = 0; // slot 6 (+0x30)
};

class CStylePropertyTransform3DCompare : public CStylePropertyTransform3D {
public:
    bool BEquals(const CStylePropertyTransform3D* pOther) const; // src: client.dll:0xb4d270 (172 B, exact-refs)
};
static_assert(sizeof(CStylePropertyTransform3DCompare) == sizeof(CStylePropertyTransform3D), "CStylePropertyTransform3DCompare size");

class CStylePropertyIntScaleOps : public CStyleProperty {
public:
    int32_t m_nValue; // +0x10

    void ApplyScale(const float* pScale); // src: client.dll:0xb4c3a0 (39 B, exact-refs)
};
static_assert(offsetof(CStylePropertyIntScaleOps, m_nValue) == 0x10, "CStylePropertyIntScaleOps::m_nValue");

// ---------------------------------------------------------------------------
// 5. CDebuggerTabPanel, CVideoPlayerVideoRenderer dtor, and CUIPanelEvent Dispatch
// ---------------------------------------------------------------------------
class CDebuggerTabPanel : public CPanel2D {
public:
    CPanel2D* m_pTabContainer; // +0x20
    CPanel2D* m_pTabB;         // +0x28
    CPanel2D* m_pTabA;         // +0x30
    CPanel2D* m_pTabToggle;    // +0x38

    bool OnToggleVisibility(bool bHidden); // src: client.dll:0xb910f0 (31 B, exact-refs)
    bool OnShowTabA();                     // src: client.dll:0xb91130 (151 B, exact-refs)
    bool OnShowTabB();                     // src: client.dll:0xb911d0 (151 B, exact-refs)
};
static_assert(offsetof(CDebuggerTabPanel, m_pTabToggle) == 0x38, "CDebuggerTabPanel::m_pTabToggle");

class IVideoSurfaceRef {
public:
    virtual void v00();
    virtual void Release(); // slot 1 (+0x08)
};

// src: RTTI (.?AVCVideoPlayerVideoRenderer@panorama@@, client.dll:0xbb1700, sizeof == 0x18)
class CVideoPlayerVideoRenderer {
public:
    virtual ~CVideoPlayerVideoRenderer(); // src: client.dll:0xbb1700 (81 B, exact-refs)

    void* m_pOwner;             // +0x08
    IVideoSurfaceRef* m_pSurf;  // +0x10
};
static_assert(sizeof(CVideoPlayerVideoRenderer) == 0x18, "CVideoPlayerVideoRenderer size");

// Event dispatch payload & instantiation (inherits frozen CUIEventBase read-only)
struct CDragDropPayload44 {
    uint32_t m_nEventFlags;    // +0x00
    int32_t m_nCursorX;        // +0x04
    int32_t m_nCursorY;        // +0x08
    float m_flOffsetX;         // +0x0c
    float m_flOffsetY;         // +0x10
    float m_flDeltaX;          // +0x14
    float m_flDeltaY;          // +0x18
    uint32_t m_nButtonMask;    // +0x1c
    uint32_t m_nModifierMask;  // +0x20
    int32_t m_nSourceIndex;    // +0x24
    int32_t m_nTargetIndex;    // +0x28
};
static_assert(sizeof(CDragDropPayload44) == 0x2c, "CDragDropPayload44 size");

class CUIPanelEventDragDrop : public CUIEventBase {
public:
    CDragDropPayload44 m_Arg0; // +0x18

    bool Dispatch(const CUtlAbstractDelegate& del) const override; // src: client.dll:0xbb33b0 (128 B, exact-refs)
};

} // namespace panorama
