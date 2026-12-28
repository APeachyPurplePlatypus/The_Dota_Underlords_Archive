#pragma once
// panorama::IUIScrollBar and the scroll bars of panorama.lib.
// src: client.dll RTTI .?AVIUIScrollBar@panorama@@, .?AVCBaseScrollBar@panorama@@ (vtables 0xcdb2e8 / 0xcdb578),
//      .?AVCScrollBar@panorama@@ (0xcdb628 / 0xcdb8d0), .?AVCVerticalScrollBar@panorama@@ (0xcbdb90 / 0xcbde38),
//      .?AVCHorizontalScrollBar@panorama@@ (0xcbdf00 / 0xcbe1a8), .?AVCEdgeScrollBar@panorama@@ (0xcd94e0);
//      members from the constructor client.dll:0xbaad00 and their uses. guess: member and method names.
#include <stddef.h>
#include <stdint.h>
#include "panel2d.h"

namespace panorama {

struct PanelVec3_t; // panorama_panel2d.h

struct CubicBezierCurve_t;               // transition_properties.h
enum EAnimationTimingFunction : uint8_t; // likewise

class IUIScrollBar {
public:
    virtual IUIPanel* UIPanel() = 0;                              // slot 0  client.dll:0xaff380
    virtual IUIPanelClient* ClientPtr();                          // slot 1  src: client.dll:0xaf6420
    virtual void OnScrollBarStateChanged(bool bImmediate, bool bUpdateThumb) = 0; // slot 2 (+0x10) client.dll:0xafb840 clamps the position, then slot 80 of the panel
    virtual void SetRange(float flMin, float flMax) = 0;          // slot 3  client.dll:0xaff020
    virtual float GetRangeSize() = 0;                             // slot 4  client.dll:0xaf9da0
    virtual float GetRangeMin() = 0;                              // slot 5 (+0x28) client.dll:0xaf9d90
    virtual float GetRangeMax() = 0;                              // slot 6 (+0x30) client.dll:0xaf9d80
    virtual void SetWindowSize(float flSize) = 0;                 // slot 7  client.dll:0xaff0d0
    virtual float GetWindowSize() = 0;                            // slot 8 (+0x40) client.dll:0xaf21a0
    virtual void SetScrollPosition(float flPos, bool bImmediate) = 0; // slot 9 (+0x48) client.dll:0xaff0c0
    virtual float GetLastScrollTime() = 0;                        // slot 10 (+0x50) client.dll:0xaf9070
    virtual float GetScrollPos() = 0;                             // slot 11 (+0x58) client.dll:0xaf9db0
    virtual float GetDisplayedScrollPos() = 0;                    // slot 12 (+0x60) the offset of the content now, also during a transition
    virtual bool BLastMoveImmediate() = 0;                        // slot 13 client.dll:0x638e20
    virtual EAnimationTimingFunction GetTransitionTimingFunction() = 0;            // slot 14 (+0x70) client.dll:0xaf9eb0
    virtual double GetTransitionDuration() = 0;                   // slot 15 (+0x78) client.dll:0xaf9e70
    virtual void GetTransitionCurve(CubicBezierCurve_t* pCurve) = 0; // slot 16 client.dll:0xaf9e40
    virtual bool OnDragScrollStart() = 0;                         // slot 17 (+0x88) client.dll:0x74430 returns true
    virtual bool OnDragScroll(int nPos, int nStart) = 0;          // slot 18 (+0x90) client.dll:0xbabaf0
    virtual bool OnDragScrollEnd(int nPos, float flVelocity) = 0; // slot 19 (+0x98) client.dll:0xbab890
    virtual void SetNoFlick(bool bNoFlick) = 0;                   // slot 20 client.dll:0xafe950
};

class CBaseScrollBar : public CPanel2D, public IUIScrollBar {
public:
    CBaseScrollBar(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xbaaba0
    virtual ~CBaseScrollBar();                                 // src: client.dll:0xbaaef0

    virtual CPanoramaSymbol GetPanelType() override; // slot 2 client.dll:0xbab570

    virtual void SyncScrollPosition() = 0;           // slot 79 (+0x278) takes the position of the content over
    virtual void UpdateThumb(bool bImmediate) = 0;   // slot 80 (+0x280)

    virtual IUIPanel* UIPanel() override { return m_pPanel; }
    virtual void OnScrollBarStateChanged(bool bImmediate, bool bUpdateThumb) override;
    virtual void SetRange(float flMin, float flMax) override;
    virtual float GetRangeSize() override;
    virtual float GetRangeMin() override;
    virtual float GetRangeMax() override;
    virtual void SetWindowSize(float flSize) override;
    virtual float GetWindowSize() override;
    virtual void SetScrollPosition(float flPos, bool bImmediate) override;
    virtual float GetLastScrollTime() override;
    virtual float GetScrollPos() override;
    virtual bool BLastMoveImmediate() override;
    virtual EAnimationTimingFunction GetTransitionTimingFunction() override;
    virtual double GetTransitionDuration() override;
    virtual void GetTransitionCurve(CubicBezierCurve_t* pCurve) override;
    virtual bool OnDragScrollStart() override;
    virtual bool OnDragScroll(int nPos, int nStart) override;
    virtual bool OnDragScrollEnd(int nPos, float flVelocity) override;
    virtual void SetNoFlick(bool bNoFlick) override;

    void MoveTo(float flPos, bool bImmediate, bool bStopFlick);     // src: client.dll:0xbabbf0
    void StartFlick();                                              // inline in client.dll:0xbab890
    void UpdateTransition();                                        // src: client.dll:0xbab590
    bool EventScrollFlickTimeout(const CPanelPtr<IUIPanel>& pPanel);   // src: client.dll:0xbab2b0 "ScrollFlickTimeout"
    bool EventScrollInertiaTimeout(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xbab380 "ScrollInertiaTimeout"

    bool m_bLastMoveImmediate;            // +0x28
    double m_flLastScrollTime;            // +0x30
    float m_flRangeMin;                   // +0x38
    float m_flRangeMax;                   // +0x3c
    float m_flWindowSize;                 // +0x40
    float m_flScrollPos;                  // +0x44
    float m_flInertiaVelocity;            // +0x48
    float m_flInertiaPos;                 // +0x4c
    float m_flInertiaLastTime;            // +0x50
    float m_flInertiaStartTime;           // +0x54
    EAnimationTimingFunction m_eTransitionTimingFunction;  // +0x58 0: not read from the style yet
    double m_flTransitionDuration;        // +0x60
    float m_flTransitionCurve[4][2];     // +0x68 the x and y of the four points of a "cubic-bezier"
    float m_flFlickTime;                  // +0x88 layout define "DragScrollFlickTime"
    bool m_bNoFlick;                      // +0x8c
};
static_assert(offsetof(CBaseScrollBar, m_flRangeMin) == 0x38, "CBaseScrollBar::m_flRangeMin");
static_assert(offsetof(CBaseScrollBar, m_eTransitionTimingFunction) == 0x58, "CBaseScrollBar::m_eTransitionTimingFunction");
static_assert(offsetof(CBaseScrollBar, m_flFlickTime) == 0x88, "CBaseScrollBar::m_flFlickTime");
static_assert(sizeof(CBaseScrollBar) == 0x90, "CBaseScrollBar size"); // sized delete in client.dll:0xbaaf10

class CScrollBar : public CBaseScrollBar {
public:
    CScrollBar(CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xbaad00

    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0

    void UpdateDrag();                                                // src: client.dll:0xafdf90
    virtual bool OnMouseButtonDown(const MouseData_t& code) override; // slot 14: client.dll:0xafbb60
    virtual bool OnMouseButtonUp(const MouseData_t& code) override;   // slot 15: client.dll:0xafbd30
    virtual void OnMouseMove(float x, float y) override;              // slot 19: client.dll:0xafc080

    virtual float GetBarLength() = 0;                              // slot 81 (+0x288) client.dll:0xaf8d50 / 0xaf8d60
    virtual float GetContentLength() = 0;                          // slot 82 (+0x290) client.dll:0xaf8f20 / 0xaf8f70
    virtual void SetMousePosition(const PanelVec3_t& vecPos) = 0;  // slot 83 (+0x298) client.dll:0xafe960 / 0xafe970

    CPanel2D* m_pThumb;         // +0x90
    bool m_bDragging;           // +0x98
    bool m_bRelativeDrag;       // +0x99 the drag began on the thumb: the thumb keeps its distance to the mouse
    bool m_bDragStartPending;   // +0x9a the drag begins at the next mouse move
    float m_flMousePosition;    // +0x9c along the bar, stored by SetMousePosition
    float m_flDragStartMouse;   // +0xa0
    float m_flDragStartScroll;  // +0xa4
};
static_assert(offsetof(CScrollBar, m_pThumb) == 0x90, "CScrollBar::m_pThumb");
static_assert(offsetof(CScrollBar, m_flDragStartScroll) == 0xa4, "CScrollBar::m_flDragStartScroll");
static_assert(sizeof(CScrollBar) == 0xa8, "CScrollBar size");

class CHorizontalScrollBar : public CScrollBar {
public:
    CHorizontalScrollBar(CPanel2D* pParent, const char* pchPanelID) : CScrollBar(pParent, pchPanelID) {
        m_pThumb->m_pPanel->AddClass("HorizontalScrollThumb");
    }
    virtual ~CHorizontalScrollBar() {} // client.dll:0xaf6070 sets the vtables of this class again

    virtual CPanoramaSymbol GetPanelType() override;
    virtual void SyncScrollPosition() override;                          // src: client.dll:0xbabda0
    virtual void UpdateThumb(bool bImmediate) override;                  // src: client.dll:0xb863d0
    virtual float GetBarLength() override;                               // client.dll:0xaf8d50
    virtual float GetContentLength() override;                           // src: client.dll:0xaf8f20
    virtual void SetMousePosition(const PanelVec3_t& vecPos) override;   // client.dll:0xafe960
    virtual float GetDisplayedScrollPos() override;                      // src: client.dll:0xaf8ff0
};

class CVerticalScrollBar : public CScrollBar {
public:
    CVerticalScrollBar(CPanel2D* pParent, const char* pchPanelID) : CScrollBar(pParent, pchPanelID) {
        m_pThumb->m_pPanel->AddClass("VerticalScrollThumb");
    }
    virtual ~CVerticalScrollBar() {} // client.dll:0xaf60c0 sets the vtables of this class again

    virtual CPanoramaSymbol GetPanelType() override;                     // client.dll:0xaf91b0
    virtual void SyncScrollPosition() override;                          // src: client.dll:0xbabe00
    virtual void UpdateThumb(bool bImmediate) override;                  // src: client.dll:0xb86520
    virtual float GetBarLength() override;                               // client.dll:0xaf8d60
    virtual float GetContentLength() override;                           // src: client.dll:0xaf8f70
    virtual void SetMousePosition(const PanelVec3_t& vecPos) override;   // client.dll:0xafe970
    virtual float GetDisplayedScrollPos() override;                      // src: client.dll:0xaf9030
};

class CEdgeScrollBar : public CBaseScrollBar {
public:
    // guess: name of bPageButtons (gives the class "PageScroll" and two buttons that move by a page)
    CEdgeScrollBar(CPanel2D* pParent, const char* pchPanelID, bool bHorizontal, bool bPageButtons); // src: client.dll:0xba2d20
    virtual ~CEdgeScrollBar();                                                                      // src: client.dll:0xba3220

    static void* operator new(size_t nSize); // src: client.dll:0x8d90d0

    bool EventMouseScroll(const CPanelPtr<IUIPanel>& pPanel, int nDelta); // client.dll:0xba4bd0 "MouseScroll"

    virtual CPanoramaSymbol GetPanelType() override;                         // client.dll:0xba4870
    virtual void SyncScrollPosition() override;                              // src: client.dll:0xba4f90
    virtual void UpdateThumb(bool bImmediate) override;                      // client.dll:0x8c2000 (empty)
    virtual void SetScrollPosition(float flPos, bool bImmediate) override;   // src: client.dll:0xba4f00
    virtual float GetDisplayedScrollPos() override;                          // src: client.dll:0xba47d0

    bool m_bHorizontal;      // +0x90
    CPanel2D* m_pMinButton;  // +0x98 str "MinButton", a CButton or a CMouseScrollRegion
    CPanel2D* m_pMaxButton;  // +0xa0 str "MaxButton"
};
static_assert(sizeof(CEdgeScrollBar) == 0xa8, "CEdgeScrollBar size");

} // namespace panorama
