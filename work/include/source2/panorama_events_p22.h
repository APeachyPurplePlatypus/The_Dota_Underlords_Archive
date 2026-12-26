#pragma once
// src: RTTI (.?AVCUIEventBase@panorama@@, .?AV?$CUIEvent1@H@panorama@@,
//            .?AV?$CUIPanelEvent1@H@panorama@@,
//            .?AV?$CUIPanelEvent1@W4EPanelEventSource_t@panorama@@@panorama@@,
//            .?AV?$CUIPanelEvent2@_N_N@panorama@@, .?AV?$CUIEvent3@IHH@panorama@@,
//            .?AV?$CUIEvent3@MM_N@panorama@@ in client.dll);
//      str ("Activated", "Cancelled", "ContextMenu", "MovePanelLeft", "MovePanelRight",
//           "MovePanelUp", "MovePanelDown", "MoveUp", "MoveDown", "TabForward", "TabBackward",
//           "MoviePlayerSetRepresentation", "DelayLoadListLoadVisiblePanels",
//           "SlottedSliderValueChanged", "CarouselNavSetSelectedIndex", "CarouselNavIncrementSelectedIndex",
//           "HTMLBackForwardState", "ChildIndexSelected",
//           "EdgeScrollerLeft", "EdgeScrollerRight", "EdgeScrollerUp", "EdgeScrollerDown",
//           "UpdateCountdownInternal", "DragZoomWaitForContentPanelToDisplayForZoom",
//           "MouseScroll", "FileOpenDialogSortByColumn", "TextInputPickPanelDebouncePicked");
//      verified against client.dll:0xb2c6f0..0xbbd780 (27 Panorama UI event factories).
// Standalone Source 2 Panorama UI event factories header
// (reads frozen client_panorama_uievent_factories.h, panorama_event.h, panorama_panel2d.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_panorama_uievent_factories.h"

namespace panorama {

enum EPanelEventSource_t : uint8_t {
    PANEL_EVENT_SOURCE_UNKNOWN = 0,
};

// Registered Panorama library event type IDs (client.dll .bss 0x104c120..0x104de30)
extern CUIEventType g_EventType_Activated;                                   // 0x104c120
extern CUIEventType g_EventType_Cancelled;                                   // 0x104c124
extern CUIEventType g_EventType_ContextMenu;                                 // 0x104c128
extern CUIEventType g_EventType_MovePanelLeft;                               // 0x104c1d0
extern CUIEventType g_EventType_MovePanelRight;                              // 0x104c1d4
extern CUIEventType g_EventType_MovePanelUp;                                 // 0x104c1d8
extern CUIEventType g_EventType_MovePanelDown;                               // 0x104c1dc
extern CUIEventType g_EventType_MoveUp;                                      // 0x104c258
extern CUIEventType g_EventType_MoveDown;                                    // 0x104c25c
extern CUIEventType g_EventType_TabForward;                                  // 0x104c288
extern CUIEventType g_EventType_TabBackward;                                 // 0x104c28c
extern CUIEventType g_EventType_MoviePlayerSetRepresentation;                // 0x104cd9c
extern CUIEventType g_EventType_DelayLoadListLoadVisiblePanels;              // 0x104ce28
extern CUIEventType g_EventType_SlottedSliderValueChanged;                   // 0x104cf4c
extern CUIEventType g_EventType_CarouselNavSetSelectedIndex;                 // 0x104cfa0
extern CUIEventType g_EventType_CarouselNavIncrementSelectedIndex;           // 0x104cfa4
extern CUIEventType g_EventType_HTMLBackForwardState;                        // 0x104d0ac
extern CUIEventType g_EventType_ChildIndexSelected;                          // 0x104d220
extern CUIEventType g_EventType_EdgeScrollerLeft;                            // 0x104d260
extern CUIEventType g_EventType_EdgeScrollerRight;                           // 0x104d264
extern CUIEventType g_EventType_EdgeScrollerUp;                              // 0x104d268
extern CUIEventType g_EventType_EdgeScrollerDown;                            // 0x104d26c
extern CUIEventType g_EventType_UpdateCountdownInternal;                     // 0x104d2b4
extern CUIEventType g_EventType_DragZoomWaitForContentPanelToDisplayForZoom; // 0x104d2e0
extern CUIEventType g_EventType_MouseScroll;                                 // 0x104dc68
extern CUIEventType g_EventType_FileOpenDialogSortByColumn;                  // 0x104dd50
extern CUIEventType g_EventType_TextInputPickPanelDebouncePicked;            // 0x104de30

// 3 CUIPanelEvent1<EPanelEventSource_t> factories (210 B x3)
CUIPanelEvent1<EPanelEventSource_t>* CreateUIEvent_Activated(IUIPanelClient* pTarget, EPanelEventSource_t eSource);
CUIPanelEvent1<EPanelEventSource_t>* CreateUIEvent_Cancelled(IUIPanelClient* pTarget, EPanelEventSource_t eSource);
CUIPanelEvent1<EPanelEventSource_t>* CreateUIEvent_ContextMenu(IUIPanelClient* pTarget, EPanelEventSource_t eSource);

// 9 CUIPanelEvent1<int> factories (208 B x9)
CUIPanelEvent1<int>* CreateUIEvent_MovePanelDown(IUIPanelClient* pTarget, int nRepeatCount);
CUIPanelEvent1<int>* CreateUIEvent_MovePanelLeft(IUIPanelClient* pTarget, int nRepeatCount);
CUIPanelEvent1<int>* CreateUIEvent_MovePanelRight(IUIPanelClient* pTarget, int nRepeatCount);
CUIPanelEvent1<int>* CreateUIEvent_MovePanelUp(IUIPanelClient* pTarget, int nRepeatCount);
CUIPanelEvent1<int>* CreateUIEvent_SlottedSliderValueChanged(IUIPanelClient* pTarget, int nValue);
CUIPanelEvent1<int>* CreateUIEvent_ChildIndexSelected(IUIPanelClient* pTarget, int nIndex);
CUIPanelEvent1<int>* CreateUIEvent_MouseScroll(IUIPanelClient* pTarget, int nDelta);
CUIPanelEvent1<int>* CreateUIEvent_FileOpenDialogSortByColumn(IUIPanelClient* pTarget, int nColumn);
CUIPanelEvent1<int>* CreateUIEvent_TextInputPickPanelDebouncePicked(IUIPanelClient* pTarget, int nIndex);

// 12 CUIEvent1<int> factories (208 B x12)
CUIEvent1<int>* CreateUIEvent_MoveDown(IUIPanelClient* pTarget, int nRepeatCount);
CUIEvent1<int>* CreateUIEvent_MoveUp(IUIPanelClient* pTarget, int nRepeatCount);
CUIEvent1<int>* CreateUIEvent_TabBackward(IUIPanelClient* pTarget, int nRepeatCount);
CUIEvent1<int>* CreateUIEvent_TabForward(IUIPanelClient* pTarget, int nRepeatCount);
CUIEvent1<int>* CreateUIEvent_MoviePlayerSetRepresentation(IUIPanelClient* pTarget, int nRep);
CUIEvent1<int>* CreateUIEvent_CarouselNavIncrementSelectedIndex(IUIPanelClient* pTarget, int nDelta);
CUIEvent1<int>* CreateUIEvent_CarouselNavSetSelectedIndex(IUIPanelClient* pTarget, int nIndex);
CUIEvent1<int>* CreateUIEvent_EdgeScrollerDown(IUIPanelClient* pTarget, int nAmount);
CUIEvent1<int>* CreateUIEvent_EdgeScrollerLeft(IUIPanelClient* pTarget, int nAmount);
CUIEvent1<int>* CreateUIEvent_EdgeScrollerRight(IUIPanelClient* pTarget, int nAmount);
CUIEvent1<int>* CreateUIEvent_EdgeScrollerUp(IUIPanelClient* pTarget, int nAmount);
CUIEvent1<int>* CreateUIEvent_UpdateCountdownInternal(IUIPanelClient* pTarget, int nToken);

// 3 multi-argument factories (212 B, 228 B, 230 B)
CUIPanelEvent2<bool, bool>* CreateUIEvent_HTMLBackForwardState(IUIPanelClient* pTarget, bool bCanBack, bool bCanForward);
CUIEvent3<uint32_t, int, int>* CreateUIEvent_DelayLoadListLoadVisiblePanels(IUIPanelClient* pTarget, uint32_t unFlags, int nStart, int nEnd);
CUIEvent3<float, float, bool>* CreateUIEvent_DragZoomWaitForContentPanelToDisplayForZoom(IUIPanelClient* pTarget, float flX, float flY, bool bImmediate);

} // namespace panorama
