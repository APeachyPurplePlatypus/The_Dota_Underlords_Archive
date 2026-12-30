#pragma once
// Canonical panorama::IUIPanelClient (79 slots) and panorama::CPanel2D (client.dll CPanel2D vtable 0xcbd900).
// src: RTTI .?AVIUIPanelClient@panorama@@, .?AVCPanel2D@panorama@@ (client.dll); names, confidence and evidence per
//      slot from the research map work/notes/panorama-vtable-map.md (r2): [H] local evidence, [M] public listing,
//      [L] position or body only.  `guess:` = guessed name (work/notes/guessed-names.md); Unk_<slot> = placeholder.
// Corrections against the former panorama_panel2d.h stand-in: slot 2 GetPanelType returns the symbol by value
//      (was GetPanelTypeSym(CPanoramaSymbol* pOut)), 26 BSetProperty is virtual with the symbol BY VALUE, 33
//      OnChildStylesChanged (OnChildFocusChanged), 48-51 BCanCustomScrollUp/Down/Left/Right (IsScrollingA-D), 61-66
//      OnMoveUp/OnMoveDown/OnMoveLeft/OnMoveRight/OnTabForward/OnTabBackward (strings "onmoveup".."onmoveright"; the
//      stand-in had DispatchMoveRight/Left/Up/Down/PageUp/PageDown), 70 IsClonable (BCanClone), 71 Clone
//      (CreateChildPanel), 72 ReSortChild (recorded as CPanel2D::SetDialogVariable), 76 InitClonedPanel (CopyFrom).
// The virtual destructor sits at slot 57 (declared in the middle of the interface on purpose).
// Owner: i10.

#include "panelptr.h"
#include "parsed_panel_property.h"

struct Vector2D; // defined in mathlib_types.h

namespace panorama {

class ILocalizedVar;  // defined in panorama_panel2d.h
struct PanelVec3_t;   // defined in panorama_panel2d.h
class IImageSourceRef; // panorama_panel2d.h (argument of the events "ImageLoaded" and "ImageFailedLoad")

// guess: names; client.dll:0xb63330 subtracts the left and the top border from the first two numbers.
struct PanelRect_t {
    float m_flX;
    float m_flY;
    float m_flWidth;
    float m_flHeight;
};

struct DebugPropertyOutput_t; // defined in debug_property_output.h

// src: RTTI .?AVIUIPanelClient@panorama@@. novtable as in the public SDK abstract_class: ~CPanel2D client.dll:0xaf5df0 does
// not go back to the vtable of the interface.
class __declspec(novtable) IUIPanelClient {
public:
    virtual IUIPanel* UIPanel() = 0;                                                                 // slot 0 (+0x0) [H]
    virtual void OnDeletePanel() = 0;                                                                // slot 1 (+0x8) [H]
    virtual CPanoramaSymbol GetPanelType() = 0;                                                      // slot 2 (+0x10) [H]
    virtual void Paint() = 0;                                                                        // slot 3 (+0x18) [M]
    virtual void OnVisibleRectChanged(const PanelRect_t& rect) = 0;                                  // slot 4 (+0x20) guess: name; CDelayLoadList (client.dll:0xb63330) computes its visible items from it
    virtual void Unk_05() = 0;                                                                       // slot 5 (+0x28) [L] (placeholder)
    virtual void OnContentSizeTraverse(float* pflWidth, float* pflHeight, float flMaxWidth, float flMaxHeight, bool bFinalDimensions) = 0; // slot 6 (+0x30) [H]
    virtual void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) = 0;                      // slot 7 (+0x38) [H]
    virtual bool OnKeyDown(const KeyData_t& code) = 0;                                               // slot 8 (+0x40) [H]
    virtual bool OnKeyUp(const KeyData_t& code) = 0;                                                 // slot 9 (+0x48) [M]
    virtual bool OnKeyTyped(const KeyData_t& code) = 0;                                              // slot 10 (+0x50) [M]
    virtual bool OnGamePadDown(const GamePadData_t& code) = 0;                                       // slot 11 (+0x58) [M]
    virtual bool OnGamePadUp(const GamePadData_t& code) = 0;                                         // slot 12 (+0x60) [M]
    virtual bool OnGamePadAnalog(const GamePadData_t& code) = 0;                                     // slot 13 (+0x68) [M]
    virtual bool OnMouseButtonDown(const MouseData_t& code) = 0;                                     // slot 14 (+0x70) [H]
    virtual bool OnMouseButtonUp(const MouseData_t& code) = 0;                                       // slot 15 (+0x78) [M]
    virtual bool OnMouseButtonDoubleClick(const MouseData_t& code) = 0;                              // slot 16 (+0x80) [H]
    virtual bool OnMouseButtonTripleClick(const MouseData_t& code) = 0;                              // slot 17 (+0x88) [M]
    virtual bool OnMouseWheel(const MouseData_t& code) = 0;                                          // slot 18 (+0x90) [M]
    virtual void OnMouseMove(float x, float y) = 0;                                                  // slot 19 (+0x98) [M]
    virtual bool Unk_20() = 0;                                                                       // slot 20 (+0xa0) [L] (placeholder)
    virtual bool Unk_21() = 0;                                                                       // slot 21 (+0xa8) [L] (placeholder)
    virtual bool Unk_22() = 0;                                                                       // slot 22 (+0xb0) [L] (placeholder)
    virtual bool Unk_23() = 0;                                                                       // slot 23 (+0xb8) [L] (placeholder)
    virtual bool BIsClientPanelEvent(CPanoramaSymbol symEvent) = 0;                                  // slot 24 (+0xc0) [H]
    virtual bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) = 0;         // slot 25 (+0xc8) [M]
    virtual bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) = 0;                    // slot 26 (+0xd0) [H]
    virtual bool BIsDelayedProperty(CPanoramaSymbol symName) = 0;                                    // slot 27 (+0xd8) [M]
    virtual void OnBeforeChildrenChanged() = 0;                                                      // slot 28 (+0xe0) [M]
    virtual void OnRemoveChild(IUIPanel* pChild) = 0;                                                // slot 29 (+0xe8) [M]
    virtual void OnAfterChildrenChanged() = 0;                                                       // slot 30 (+0xf0) [M]
    virtual void OnInitializedFromLayout() = 0;                                                      // slot 31 (+0xf8) [M]
    virtual void OnStylesChanged() = 0;                                                              // slot 32 (+0x100) [L]
    virtual void OnChildStylesChanged() = 0;                                                         // slot 33 (+0x108) [L]
    virtual void OnVisibilityChanged() = 0;                                                          // slot 34 (+0x110) [L]
    virtual bool OnSetFocusToNextPanel(int nRepeats, EFocusMoveDirection eDir, bool bAllowWrap, float flX, float flY, float flRepeatX, float flRepeatY, float flScale) = 0; // slot 35 (+0x118) [L]
    virtual IUIPanel* GetLocalizationParent() = 0;                                                   // slot 36 (+0x120) [M]
    virtual bool BRequiresContentClipLayer() = 0;                                                    // slot 37 (+0x128) [M]
    virtual void OnCallBeforeStyleAndLayout() = 0;                                                   // slot 38 (+0x130) [M]
    virtual void OnPanelEventSet(CPanoramaSymbol symEvent) = 0;                                      // slot 39 (+0x138) [M]
    virtual int GetMouseCursor() = 0;                                                                // slot 40 (+0x140) [M]
    virtual void OnUIScaleFactorChanged(float flScale) = 0;                                          // slot 41 (+0x148) [M]
    virtual void SetupJavascriptObjectTemplate() = 0;                                                // slot 42 (+0x150) [H]
    virtual IUIScrollBar* CreateNewVerticalScrollBar(float flInitialPos) = 0;                        // slot 43 (+0x158) [H]
    virtual IUIScrollBar* CreateNewHorizontalScrollBar(float flInitialPos) = 0;                      // slot 44 (+0x160) [H]
    virtual void HideTooltip() = 0;                                                                  // slot 45 (+0x168) [M]
    virtual IUIPanel* GetDefaultInputFocus() = 0;                                                    // slot 46 (+0x170) [H]
    virtual void GetPositionWithinAncestor(CPanel2D* pAncestor, float* px, float* py) = 0;           // slot 47 (+0x178) [M]
    virtual bool BCanCustomScrollUp() = 0;                                                           // slot 48 (+0x180) [H]
    virtual bool BCanCustomScrollDown() = 0;                                                         // slot 49 (+0x188) [H]
    virtual bool BCanCustomScrollLeft() = 0;                                                         // slot 50 (+0x190) [H]
    virtual bool BCanCustomScrollRight() = 0;                                                        // slot 51 (+0x198) [H]
    virtual bool Unk_52() = 0;                                                                       // slot 52 (+0x1a0) [L] (placeholder)
    virtual bool Unk_53() = 0;                                                                       // slot 53 (+0x1a8) [L] (placeholder)
    virtual void Unk_54() = 0;                                                                       // slot 54 (+0x1b0) [L] (placeholder)
    virtual void Unk_55() = 0;                                                                       // slot 55 (+0x1b8) [L] (placeholder)
    virtual void Unk_56() = 0;                                                                       // slot 56 (+0x1c0) [L] (placeholder)
    virtual ~IUIPanelClient() {}                                                                     // slot 57 (+0x1c8) [H] the CPanel2D destructor slot
    virtual bool GetContextUIBounds(float* px, float* py, float* pflWidth, float* pflHeight) = 0;    // slot 58 (+0x1d0) [M] CLabel client.dll:0xb0b3c0 returns bool
    virtual void ScrollToXPercent(float flPercent) = 0;                                              // slot 59 (+0x1d8) [M]
    virtual void ScrollToYPercent(float flPercent) = 0;                                              // slot 60 (+0x1e0) [M]
    virtual bool OnMoveUp(int nRepeats) = 0;                                                         // slot 61 (+0x1e8) [H]
    virtual bool OnMoveDown(int nRepeats) = 0;                                                       // slot 62 (+0x1f0) [H]
    virtual bool OnMoveLeft(int nRepeats) = 0;                                                       // slot 63 (+0x1f8) [H]
    virtual bool OnMoveRight(int nRepeats) = 0;                                                      // slot 64 (+0x200) [H]
    virtual bool OnTabForward(int nRepeats) = 0;                                                     // slot 65 (+0x208) [M]
    virtual bool OnTabBackward(int nRepeats) = 0;                                                    // slot 66 (+0x210) [M]
    virtual bool Unk_67() = 0;                                                                       // slot 67 (+0x218) [L] (placeholder)
    virtual void SetSelected(bool bSelected) = 0;                                                    // slot 68 (+0x220) [L] guess: forwards to IUIPanel slot 191 SetSelected
    // slot 69 (+0x228) guess: names; every override adds the layout attributes of its class (client.dll:0xb0b6c0, 0xb9bef0)
    virtual void GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) = 0;
    virtual bool IsClonable() = 0;                                                                   // slot 70 (+0x230) [M]
    virtual CPanel2D* Clone() = 0;                                                                   // slot 71 (+0x238) [H]
    virtual void ReSortChild(bool (*pfnLess)(IUIPanelClient* const&, IUIPanelClient* const&), CPanel2D* pChild) = 0; // slot 72 (+0x240) [H]
    virtual bool HasBeenLayedOut() = 0;                                                              // slot 73 (+0x248) [H]
    virtual IUIRenderEngine* AccessRenderingEngine() = 0;                                            // slot 74 (+0x250) [M]
    virtual void Unk_75() = 0;                                                                       // slot 75 (+0x258) [L] (placeholder)
    virtual void InitClonedPanel(CPanel2D* pOther) = 0;                                              // slot 76 (+0x260) [M]
    virtual void AddDisabledFlagToChildren() = 0;                                                    // slot 77 (+0x268) [L]
    virtual void RemoveDisabledFlagFromChildren() = 0;                                               // slot 78 (+0x270) [L]
};

// src: RTTI .?AVCPanel2D@panorama@@ (sizeof 0x20), vtable client.dll 0xcbd900 (79 slots)
class CPanel2D : public IUIPanelClient {
public:
    IUIPanel* m_pPanel;          // +0x08
    CPanelPtr<CPanel2D> m_pTooltip; // +0x10 guess: name (set by SetTooltip client.dll:0xaff1c0; shown by the event "ShowTooltip")
    void* m_pStyleContext;       // +0x18

    // panorama.lib objects (client.dll rva >= 0xa44650) allocate panels through the out-of-line operator new
    // (0x8d90d0).  Game objects (rva < 0xa44650) are built with the tier0 inline operator new (tier0_memalloc.h): panel
    // factories there show the inline g_pMemAlloc->Alloc(size) (e.g. 0x21cfa0 CDAC_UI_TalentCard).  A game source
    // defines PANORAMA_GAME_INLINE_NEW before including this header to get that behaviour (p1, 2026-11-28).
#ifndef PANORAMA_GAME_INLINE_NEW
    static void* operator new(size_t nSize);                            // src: client.dll:0x8d90d0
#endif
    CPanel2D(CPanel2D* pParent, const char* pchPanelID);                // src: client.dll:0xaf5d30 (w179: 252 open callers)
    CPanel2D(IUIWindow* pParent, const char* pchPanelID);               // src: client.dll:0xaf5db0 (public SDK panel2d.h; InitPanel(pParent, nullptr, pchPanelID, 0))
    CPanel2D(CPanel2D* pParent, const char* pchPanelID, uint32_t ePanelFlags); // src: client.dll:0xaf5d70 (public SDK panel2d.h; InitPanel(nullptr, pParent, pchPanelID, ePanelFlags))
    void InitPanel(void* pInitArg, void* pA, void* pB, int32_t nFlags); // src: client.dll:0xafa260
    void SetRepaint(int eRepaint); // src: client.dll:0xaff0b0 (public SDK panel2d.h; forwards to IUIPanel slot 64)
    void GetPositionWithinWindow(float* px, float* py); // src: client.dll:0xaf9d60 (public SDK panel2d.h; ancestor null)
    void SetSize(CUILength width, CUILength height); // src: guess - client.dll:0xaff150, sets style width and height
    void SetPosition(CUILength x, CUILength y, CUILength z, bool bImmediate); // src: guess - client.dll:0xafef80
    void SetPositionWithoutTransition(CUILength x, CUILength y, CUILength z, bool bImmediate); // src: client.dll:0xafefd0; guess: name
    void DeleteAsync(float flDelay);                                    // src: client.dll:0xaf6830 (public SDK panel2d.h; sends "DeletePanel")
    void TransformPoint(const void* pRel, const PanelVec3_t& inPos, PanelVec3_t& outPos, int32_t nMode); // src: client.dll:0xaf94a0
    // guess: names. The same for a list of 2D points, and the bounds of the four transformed corners of this panel.
    void TransformPoints(const void* pRel, const Vector2D* pIn, Vector2D* pOut, int32_t nCount); // src: client.dll:0xaf91c0
    void GetTransformedBounds(const void* pRel, float* pflMinX, float* pflMinY, float* pflMaxX, float* pflMaxY); // src: client.dll:0xaf8d70
    void FindChildrenWithClassTraverse(CPanoramaSymbol symClass, CUtlVector<CPanel2D*>& vecOut); // src: client.dll:0xaf8b80
    const char* GetLayoutDefine(const char* pchName);                   // src: client.dll:0xaf9080; guess: name (p4: named value of the panel's layout file, e.g. "ContextMenuFadoutTime")
    float GetLayoutDefineFloat(const char* pchName, float flDefault);   // src: client.dll:0xaf9100; guess: name (p4: V_atof of the define, or the default)
    bool EventTriggerClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass); // src: client.dll:0xaf8ae0; guess: name (p4: panel-event handler registered by InitPanel 0xafa260, forwards to IUIPanel::TriggerClass)
    // p6: the other style panel-event handlers registered by InitPanel 0xafa260 (guess: names; event names from the
    // registration strings next to them).
    bool EventAddClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass);       // src: client.dll:0xaf6970 "AddStyle"
    bool EventRemoveClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass);    // src: client.dll:0xaf83e0 "RemoveStyle"
    bool EventToggleClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass);    // src: client.dll:0xaf8a40 "ToggleStyle"
    bool EventSwitchClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchAttribute, const char* pchClass); // src: client.dll:0xaf8970 "SwitchStyle"
    bool EventAddTimedClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass, float flDuration, float flPreDelay); // src: client.dll:0xaf6b50 "AddTimedStyle"
    bool EventAddClassAfterDelay(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass, float flPreDelay);    // src: client.dll:0xaf6a10 "AddStyleAfterDelay"
    bool EventRemoveClassAfterDelay(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass, float flPreDelay); // src: client.dll:0xaf8480 "RemoveStyleAfterDelay"
    bool EventRemoveExpiredTimedClasses(const CPanelPtr<IUIPanel>& pPanel);            // src: client.dll:0xaf8340 "RemoveExpiredTimedStyles"
    bool EventAddClassToEachChild(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass);      // src: client.dll:0xaf6ac0 "AddStyleToEachChild"
    bool EventRemoveClassFromEachChild(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass); // src: client.dll:0xaf8530 "RemoveStyleFromEachChild"
    bool EventPanelLoaded(const CPanelPtr<IUIPanel>& pPanel);                          // src: client.dll:0xaf8190 "PanelLoaded"
    bool EventIfHasClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClasses, IUIEvent* pEvent);    // src: client.dll:0xaf70e0 "IfHasClassEvent"
    bool EventIfNotHasClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClasses, IUIEvent* pEvent); // src: client.dll:0xaf7370 "IfNotHasClassEvent"
    // Sends the event if the hovered panel or one of its hovered parents has the id, or if none has. guess: name
    bool DispatchIfHoverOther(const CPanelPtr<IUIPanel>& pPanel, const char* pchPanelID, IUIEvent* pEvent, bool bHovered); // src: client.dll:0xaf7260
    bool EventAppendChildrenFromLayoutFileAsync(const CPanelPtr<IUIPanel>& pPanel, const char* pchFile); // src: client.dll:0xaf6c00
    bool EventActivated(const CPanelPtr<IUIPanel>& pPanel, EPanelEventSource_t eSource); // src: client.dll:0xaf7b90 "Activated"
    bool EventImageLoaded(const CPanelPtr<IUIPanel>& pPanel, IImageSourceRef* pImage);     // src: client.dll:0xaf7730 "ImageLoaded"
    bool EventImageFailedLoad(const CPanelPtr<IUIPanel>& pPanel, IImageSourceRef* pImage); // src: client.dll:0xaf74e0 "ImageFailedLoad"
    bool EventShowTooltip(const CPanelPtr<IUIPanel>& pPanel);                          // src: client.dll:0xaf8890 "ShowTooltip"
    void SetTooltip(CPanel2D* pTooltip);                                               // src: client.dll:0xaff1c0; guess: name
    void ScrollHorizontally(float flDelta, bool bImmediate);                           // src: client.dll:0xafded0; guess: name
    void ScrollVertically(float flDelta, bool bImmediate);                             // src: client.dll:0xafe250; guess: name
    bool EventSetPanelEvent(const CPanelPtr<IUIPanel>& pPanel, const char* pchEvent, const char* pchValue); // src: client.dll:0xaf8800 str "Failed to parse and set new panel event for %s=\"%s\"\n"
    // public SDK forwarder style; client.dll:0xaf6ec0 copies the symbol once more for the inner call, as AddClass does
    bool DispatchPanelEvent(CPanoramaSymbol symEvent) { return m_pPanel->DispatchPanelEvent(symEvent); }
    // guess: name. Inline forwarder evidenced by 0xaf8800: the symbol built from the event name is a separate object
    // from the by-value copy handed to the IUIPanel slot, and the context argument is evaluated before it.
    bool ParsePanelEvent(CPanoramaSymbol symEvent, const char* pchValue, IUIPanel* pJSContextParent) { return m_pPanel->ParsePanelEvent(symEvent, pchValue, pJSContextParent); }
    bool BaseOnMouseDoubleClick(const MouseData_t& code);               // src: client.dll:0xafbad0 (= CPanel2D::OnMouseButtonDoubleClick, slot 16)
    // guess: name. Stores pEvent as the panel's "onactivate" panel event (function-local static symbol, then the
    // IUIPanel slot at +0x9e8); p8 / p9: called by the CDAC_UI_Party constructor client.dll:0x1a5f40.
    void SetOnActivate(IUIEvent* pEvent);                                // src: client.dll:0xafe980 str "onactivate"
    void SetOnActivate(const char* pchValue);                            // src: client.dll:0xafea20 str "onactivate"; guess: name
    void SetOnCancel(IUIEvent* pEvent);                // src: client.dll:0xafeae0 str "oncancel"; guess: name
    void SetOnContextMenu(IUIEvent* pEvent);           // src: client.dll:0xafeb80 str "oncontextmenu"; guess: name
    void SetOnDblClick(IUIEvent* pEvent);              // src: client.dll:0xafec20 str "ondblclick"; guess: name
    void SetOnMouseActivate(IUIEvent* pEvent);         // src: client.dll:0xafecc0 str "onmouseactivate"; guess: name
    void SetOnMouseOut(IUIEvent* pEvent);              // src: client.dll:0xafed60 str "onmouseout"; guess: name
    void SetOnMouseOver(IUIEvent* pEvent);             // src: client.dll:0xafee00 str "onmouseover"; guess: name
    void SetOnSelect(IUIEvent* pEvent);                // src: client.dll:0xafeea0 str "onselect"; guess: name
    void ClearOnActivate();                                              // src: client.dll:0xaf6310 str "onactivate"; guess: name
    bool EventDispatchPanelEvent(const CPanelPtr<IUIPanel>& pPanel, const char* pchEvent);     // src: client.dll:0xaf6ec0 "DispatchPanelEvent"
    bool EventClearPanelEvent(const CPanelPtr<IUIPanel>& pPanel, const char* pchEvent);        // src: client.dll:0xaf6e80 "ClearPanelEvent"
    bool EventScrollPanelIntoView(const CPanelPtr<IUIPanel>& pPanel, ScrollBehavior_t eBehavior, bool bImmediate); // src: client.dll:0xaf8680 "ScrollPanelIntoView"
    bool EventCancelled(const CPanelPtr<IUIPanel>& pPanel, EPanelEventSource_t eSource); // src: client.dll:0xaf8070 "Cancelled", str "oncancel"
    bool EventContextMenu(const CPanelPtr<IUIPanel>& pPanel); // src: client.dll:0xaf8100 "ContextMenu", str "oncontextmenu"

    explicit CPanel2D(void* pInitArg)
    {
        InitPanel(pInitArg, nullptr, nullptr, 0);
    }

    // Style-class wrappers of the public SDK CPanel2D (forward to the UI panel).  The by-value symbol is copied once
    // more for the inner call, which is the shipped order in the panorama::CToggleButton / CRadioButton constructors
    // (client 0xaff8e0 / 0xaff720: symbol read, then m_pPanel, then the argument temporary); p5.
    inline void AddClass(CPanoramaSymbol symClass) { m_pPanel->AddClass(symClass); }
    // public SDK string form (constructors client.dll:0x1ab080 pass a literal); p8 REQUEST 2026-11-29
    inline void AddClass(const char* pchClass) { m_pPanel->AddClass(pchClass); }
    inline void RemoveClass(CPanoramaSymbol symClass) { m_pPanel->RemoveClass(symClass); } // client.dll:0xaf8530

    // public SDK child-lookup forwarders (p8 REQUEST 2026-11-29): client.dll:0x22b4a0 builds the CFmtStr id before it
    // loads m_pPanel and keeps both temporaries in one slot, which the forwarder form gives.
    inline CPanel2D* FindChildInLayoutFile(const char* pchID) {
        IUIPanel* pChild = m_pPanel->FindChildInLayoutFile(pchID);
        return pChild ? static_cast<CPanel2D*>(pChild->ClientPtr()) : nullptr;
    }
    // guess: suffix (IUIPanel slot 48, +0x180)
    inline CPanel2D* FindChildInLayoutFileRequired(const char* pchID) {
        IUIPanel* pChild = m_pPanel->FindChildInLayoutFileRequired(pchID);
        return pChild ? static_cast<CPanel2D*>(pChild->ClientPtr()) : nullptr;
    }

    inline CPanel2D* GetParentClient() {
        IUIPanel* pParentUI = m_pPanel->GetParent();
        IUIPanelClient* pParentClient = pParentUI ? pParentUI->ClientPtr() : nullptr;
        return static_cast<CPanel2D*>(pParentClient);
    }

    // Style and scroll helpers. The two directions come from client.dll:0x21a5e0 (height and scale Y with 0xafe2c0) and from the
    // events of the scroll handlers below.
    void GetPosition(CUILength* pX, CUILength* pY, CUILength* pZ, bool bIncludeUIScaleFactor); // src: client.dll:0xaf9cb0 (public SDK panel2d.h)
    CUILength GetStyleWidth();                                      // src: client.dll:0xaf9e00 guess: name
    CUILength GetStyleHeight();                                     // src: client.dll:0xaf9dc0 guess: name
    void SetOpacity(float flOpacity);                               // src: client.dll:0xafef40 (public SDK panel2d.h)
    void ClearStyleProperty(const struct CStyleSymbol& symProperty);     // src: client.dll:0xaf63a0 guess: name
    void SetHorizontalScrollPosition(float flPos, bool bImmediate); // src: client.dll:0xafdf40 guess: name
    void SetVerticalScrollPosition(float flPos, bool bImmediate);   // src: client.dll:0xafe2c0 guess: name

    // Handlers registered by InitPanel client.dll:0xafa260 for the event in the comment; those with two events are one function in
    // the image. client.dll:0x1bd6c0 calls EventScrollUp and EventScrollDown without an argument. guess: function names
    bool EventScrollUp();                                           // src: client.dll:0xaf8700 "ScrollUp", "ScrollPanelUp"
    bool EventScrollDown();                                         // src: client.dll:0xaf85c0 "ScrollDown", "ScrollPanelDown"
    bool EventScrollLeft();                                         // src: client.dll:0xaf8620 "ScrollLeft", "ScrollPanelLeft"
    bool EventScrollRight();                                        // src: client.dll:0xaf86a0 "ScrollRight", "ScrollPanelRight"
    bool EventPageUp();                                             // src: client.dll:0xaf7b20 "PageUp", "PagePanelUp"
    bool EventPageDown();                                           // src: client.dll:0xaf79d0 "PageDown", "PagePanelDown"
    bool EventPageRight();                                          // src: client.dll:0xaf7ab0 "PageRight", "PagePanelRight"
    bool EventScrollToTop(const CPanelPtr<IUIPanel>& pPanel);       // src: client.dll:0xaf87a0 "ScrollToTop"
    bool EventScrollToBottom(const CPanelPtr<IUIPanel>& pPanel);    // src: client.dll:0xaf8760 "ScrollToBottom"
    bool EventSetPanelEnabled(const CPanelPtr<IUIPanel>& pPanel, bool bEnabled); // src: client.dll:0xaf87e0 "SetPanelEnabled"
    bool EventDragScrollStart(const CPanelPtr<IUIPanel>& pPanel);   // src: client.dll:0xaf7060 "DragScrollStart"
    bool EventDragScrollMouseMove(const CPanelPtr<IUIPanel>& pPanel, int nX, int nY, int nStartX, int nStartY); // src: client.dll:0xaf6fb0 "DragScrollMouseMove"
    bool EventDragScrollEnd(const CPanelPtr<IUIPanel>& pPanel, int nX, int nY, float flVelocityX, float flVelocityY); // src: client.dll:0xaf6f00 "DragScrollEnd"

    // public SDK panel2d.h forwarders: CCarousel::OnMoveRight client.dll:0xb1b110 (m_pPanel is loaded before the index
    // argument is finished, its vtable after).
    inline int GetChildCount() { return m_pPanel->GetChildCount(); }
    void MoveChildAfter(CPanel2D* pChild, CPanel2D* pAfter) { // public SDK panel2d.h; inline in client.dll:0xb17070
        m_pPanel->MoveChildAfter(pChild->UIPanel(), pAfter ? pAfter->UIPanel() : nullptr);
    }
    inline CPanel2D* GetChild(int iIndex) {
        IUIPanel* pChild = m_pPanel->GetChild(iIndex);
        return pChild ? static_cast<CPanel2D*>(pChild->ClientPtr()) : nullptr;
    }
    // src: evidenced by client.dll:0xb62641 (CDelayLoadList) and 0x0f4860 (CMagnifingScrollList): passes std::function by value through this forwarder to IUIPanel::SortChildren
    inline void SortChildren(std::function<int(IUIPanelClient*, IUIPanelClient*)> fnCompare) {
        m_pPanel->SortChildren(fnCompare);
    }
    // public SDK panel2d.h forwarders; expanded in client.dll:0xb87510.
    inline int GetHiddenChildCount() { return m_pPanel->GetHiddenChildCount(); }
    inline CPanel2D* GetHiddenChild(int iIndex) {
        IUIPanel* pChild = m_pPanel->GetHiddenChild(iIndex);
        return pChild ? static_cast<CPanel2D*>(pChild->ClientPtr()) : nullptr;
    }
    inline void MoveChildBefore(CPanel2D* pChild, CPanel2D* pBefore) {
        m_pPanel->MoveChildBefore(pChild->UIPanel(), pBefore ? pBefore->UIPanel() : nullptr);
    }

    // SwitchClass forwarder (w220 lever: SwitchClass("TabSelected", CFmtStr("TabSelected%d", n + 1)) gives the shipped
    // order, CFmtStr built before m_pPanel is loaded).
    // guess: name (public SDK forwarder style); client.dll:0xafa22b loads m_pPanel after the argument is evaluated
    void SetParent(IUIPanel* pParent) { m_pPanel->SetParent(pParent); }
    void SwitchClass(const char* pchAttribute, const char* pchClass) { m_pPanel->SwitchClass(pchAttribute, pchClass); }
    // Symbol form: client.dll:0x13d580 reads both symbols before the panel, as AddClass(CPanoramaSymbol) does.
    void SwitchClass(CPanoramaSymbol symAttribute, CPanoramaSymbol symClass) { m_pPanel->SwitchClass(symAttribute, symClass); }

    void SetDialogVariable(const char* pszName, const ILocalizedVar& val);
    void SetDialogVariable(const char* pchName, const char* pchValue);          // src: str "CPanel2D::SetDialogVariable - char *" (client.dll:0xafe340)
    void SetDialogVariable(const char* pchName, int nValue);                    // src: str "CPanel2D::SetDialogVariable - int" (client.dll:0xafe4b0)
    void SetDialogVariableTime(const char* pszVar, int64_t nTime);              // src: str CPanel2D::SetDialogVariableTime (client.dll:0xafe560)
    void SetDialogVariableInt(const char* pchName, int64_t nValue);             // src: str "CPanel2D::SetDialogVariableInt" (client.dll:0xafe6d0)
    // guess: name. client.dll:0xafe780 localizes pchToken for this panel, then runs the "SetDialogVariable - char *" body with the result
    void SetDialogVariableLocString(const char* pchName, const char* pchToken);
    void GetContentPosition(const void* pRel, float* pOutX, float* pOutY);
    bool BAllChildrenCanClone();
    bool AreChildrenClonable();                                     // src: client.dll:0xaf6110 guess: name

    virtual IUIPanel* UIPanel() override;                                                            // slot 0
    virtual void OnDeletePanel() override;                                                           // slot 1
    virtual CPanoramaSymbol GetPanelType() override;                                                 // slot 2
    virtual void Paint() override;                                                                   // slot 3
    virtual void OnVisibleRectChanged(const PanelRect_t& rect) override;                             // slot 4
    virtual void Unk_05() override;                                                                  // slot 5
    virtual void OnContentSizeTraverse(float* pflWidth, float* pflHeight, float flMaxWidth, float flMaxHeight, bool bFinalDimensions) override; // slot 6
    virtual void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override;                 // slot 7
    virtual bool OnKeyDown(const KeyData_t& code) override;                                          // slot 8
    virtual bool OnKeyUp(const KeyData_t& code) override;                                            // slot 9
    virtual bool OnKeyTyped(const KeyData_t& code) override;                                         // slot 10
    virtual bool OnGamePadDown(const GamePadData_t& code) override;                                  // slot 11
    virtual bool OnGamePadUp(const GamePadData_t& code) override;                                    // slot 12
    virtual bool OnGamePadAnalog(const GamePadData_t& code) override;                                // slot 13
    virtual bool OnMouseButtonDown(const MouseData_t& code) override;                                // slot 14
    virtual bool OnMouseButtonUp(const MouseData_t& code) override;                                  // slot 15
    virtual bool OnMouseButtonDoubleClick(const MouseData_t& code) override;                         // slot 16
    virtual bool OnMouseButtonTripleClick(const MouseData_t& code) override;                         // slot 17
    virtual bool OnMouseWheel(const MouseData_t& code) override;                                     // slot 18
    virtual void OnMouseMove(float x, float y) override;                                             // slot 19
    virtual bool Unk_20() override;                                                                  // slot 20
    virtual bool Unk_21() override;                                                                  // slot 21
    virtual bool Unk_22() override;                                                                  // slot 22
    virtual bool Unk_23() override;                                                                  // slot 23
    virtual bool BIsClientPanelEvent(CPanoramaSymbol symEvent) override;                             // slot 24
    virtual bool BSetProperties(const CUtlVector<ParsedPanelProperty_t>& vecProperties) override;    // slot 25
    virtual bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override;               // slot 26
    virtual bool BIsDelayedProperty(CPanoramaSymbol symName) override;                               // slot 27
    virtual void OnBeforeChildrenChanged() override;                                                 // slot 28
    virtual void OnRemoveChild(IUIPanel* pChild) override;                                           // slot 29
    virtual void OnAfterChildrenChanged() override;                                                  // slot 30
    virtual void OnInitializedFromLayout() override;                                                 // slot 31
    virtual void OnStylesChanged() override;                                                         // slot 32
    virtual void OnChildStylesChanged() override;                                                    // slot 33
    virtual void OnVisibilityChanged() override;                                                     // slot 34
    virtual bool OnSetFocusToNextPanel(int nRepeats, EFocusMoveDirection eDir, bool bAllowWrap, float flX, float flY, float flRepeatX, float flRepeatY, float flScale) override; // slot 35
    virtual IUIPanel* GetLocalizationParent() override;                                              // slot 36
    virtual bool BRequiresContentClipLayer() override;                                               // slot 37
    virtual void OnCallBeforeStyleAndLayout() override;                                              // slot 38
    virtual void OnPanelEventSet(CPanoramaSymbol symEvent) override;                                 // slot 39
    virtual int GetMouseCursor() override;                                                           // slot 40
    virtual void OnUIScaleFactorChanged(float flScale) override;                                     // slot 41
    virtual void SetupJavascriptObjectTemplate() override;                                           // slot 42
    virtual IUIScrollBar* CreateNewVerticalScrollBar(float flInitialPos) override;                   // slot 43
    virtual IUIScrollBar* CreateNewHorizontalScrollBar(float flInitialPos) override;                 // slot 44
    virtual void HideTooltip() override;                                                             // slot 45
    virtual IUIPanel* GetDefaultInputFocus() override;                                               // slot 46
    virtual void GetPositionWithinAncestor(CPanel2D* pAncestor, float* px, float* py) override;      // slot 47
    virtual bool BCanCustomScrollUp() override;                                                      // slot 48
    virtual bool BCanCustomScrollDown() override;                                                    // slot 49
    virtual bool BCanCustomScrollLeft() override;                                                    // slot 50
    virtual bool BCanCustomScrollRight() override;                                                   // slot 51
    virtual bool Unk_52() override;                                                                  // slot 52
    virtual bool Unk_53() override;                                                                  // slot 53
    virtual void Unk_54() override;                                                                  // slot 54
    virtual void Unk_55() override;                                                                  // slot 55
    virtual void Unk_56() override;                                                                  // slot 56
    virtual ~CPanel2D();                                                                             // slot 57
    virtual bool GetContextUIBounds(float* px, float* py, float* pflWidth, float* pflHeight) override; // slot 58
    virtual void ScrollToXPercent(float flPercent) override;                                         // slot 59
    virtual void ScrollToYPercent(float flPercent) override;                                         // slot 60
    virtual bool OnMoveUp(int nRepeats) override;                                                    // slot 61
    virtual bool OnMoveDown(int nRepeats) override;                                                  // slot 62
    virtual bool OnMoveLeft(int nRepeats) override;                                                  // slot 63
    virtual bool OnMoveRight(int nRepeats) override;                                                 // slot 64
    virtual bool OnTabForward(int nRepeats) override;                                                // slot 65
    virtual bool OnTabBackward(int nRepeats) override;                                               // slot 66
    virtual bool Unk_67() override;                                                                  // slot 67
    virtual void SetSelected(bool bSelected) override;                                               // slot 68
    virtual void GetDebugPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties) override; // slot 69: client.dll:0xaf8fc0
    virtual bool IsClonable() override;                                                              // slot 70
    virtual CPanel2D* Clone() override;                                                              // slot 71
    virtual void ReSortChild(bool (*pfnLess)(IUIPanelClient* const&, IUIPanelClient* const&), CPanel2D* pChild) override; // slot 72
    virtual bool HasBeenLayedOut() override;                                                         // slot 73
    virtual IUIRenderEngine* AccessRenderingEngine() override;                                       // slot 74
    virtual void Unk_75() override;                                                                  // slot 75
    virtual void InitClonedPanel(CPanel2D* pOther) override;                                         // slot 76
    virtual void AddDisabledFlagToChildren() override;                                               // slot 77
    virtual void RemoveDisabledFlagFromChildren() override;                                          // slot 78
};
static_assert(sizeof(CPanel2D) == 0x20, "CPanel2D size");

// The panel client of a UI panel, or null. guess: name.
// src: panel event handlers take a CPanelPtr<IUIPanel> and need the client: client.dll:0x20b220, 0xb893d0, 0xb744d0.
inline CPanel2D* ToPanel2D(IUIPanel* pPanel) {
    return pPanel ? static_cast<CPanel2D*>(pPanel->ClientPtr()) : nullptr;
}

} // namespace panorama
