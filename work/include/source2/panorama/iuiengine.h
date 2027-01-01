#pragma once
// Canonical panorama::IUIEngine: the engine singleton at client.dll 0x1121670 (g_pUIEngine), all 172 slots.
// src: RTTI .?AVIUIEngine@panorama@@ (panorama_nov8.dll IUIEngine vtable 0x3f0c70, 172 slots; implemented by
//      CUIEngine 0x3f06d8 / CUIEngineSource2 0x3ec528); names, confidence and evidence per slot from the research map
//      work/notes/panorama-vtable-map.md (r2): [H] local evidence, [M] public listing in an anchored run, [L] position
//      or body only, [-] unknown.  `guess:` = name guessed under the 2026-11-28 owner ruling (work/notes/guessed-names.md).
//      Unk_<slot> = numbered placeholder inside the full table (no usable evidence yet).
// MSVC lays overloaded virtuals out at the first declaration in REVERSE declaration order, so every overload pair below
// is declared in the opposite order of its slots (CreateTextLayout 15/16, CreatePanel 30/31, RegisterEventHandler
// 40/41, UnregisterEventHandler 42/43).
// ABI: CPanoramaSymbol and CUtlAbstractDelegate / CUtlDelegate arguments are BY VALUE (stack copy, address passed);
//      slot 52 takes const CPanoramaSymbol& (callers pass the static symbol's address directly).
// Replaces the 18 stand-in declarations of the 0x1121670 global (IClientUIEngineCmds, IDACPanoramaUIEngine, ...).
// Owner: i10.

#include "panorama_types.h"

template <class T, class LessFunc, class BaseVector>
class CUtlSortVector; // tier1/utlsortvector.h

namespace panorama {

class IUIStyleFactory; // panorama_style_border.h
class FontNameListSort_t; // defined where the list is searched, client.dll:0xb4bc30

// src: RTTI .?AVIUIEngine@panorama@@
class IUIEngine {
public:
    virtual ~IUIEngine() {}                                                                          // slot 0 (+0x0) [H]
    virtual void StartupSubsystems(IUISettings* pSettings, PlatWindow_t hWindow) = 0;                // slot 1 (+0x8) [H]
    virtual void ConCommandInit(IConCommandBaseAccessor* pAccessor) = 0;                             // slot 2 (+0x10) [M]
    virtual void Shutdown() = 0;                                                                     // slot 3 (+0x18) [L]
    virtual void RequestShutdown() = 0;                                                              // slot 4 (+0x20) [H]
    virtual void Run() = 0;                                                                          // slot 5 (+0x28) [M]
    virtual void RunFrame() = 0;                                                                     // slot 6 (+0x30) [H]
    virtual void SetAggressiveFrameRateLimit(bool bAggressive, bool bSecondFlag) = 0;                // slot 7 (+0x38) [M] two bools stored at +0xe0/+0xe1
    virtual bool IsRunning() = 0;                                                                    // slot 8 (+0x40) [M]
    virtual bool HasFocus() = 0;                                                                     // slot 9 (+0x48) [M]
    virtual double GetCurrentFrameTime() = 0;                                                        // slot 10 (+0x50) [H]
    virtual IUIWindow* CreateWindow(int x, int y, int nWide, int nTall, bool b1, bool b2, bool b3, bool b4, const char* pchTitle, void* pParent) = 0; // slot 11 (+0x58) [L] guess: CUIEngineSource2 override; argument list from the client call site 0x67acd0 (was IDACPanoramaUIEngine::CreateWindow)
    virtual void Unk_12() = 0;                                                                       // slot 12 (+0x60) [L] (placeholder)
    virtual void Unk_13() = 0;                                                                       // slot 13 (+0x68) [L] (placeholder)
    // The three overloads share the slots 14..16 in the reverse of this order. client.dll:0xb8ac10 calls the first,
    // 0xb698b0 the third. guess: names of the two bool parameters (from the style slots they are read from).
    virtual IUITextLayout* CreateTextLayout(const char* pchText, const char* pchFont, float flSize, float flLineHeight, EFontWeight eWeight, EFontStyle eStyle, EFontStretch eStretch, ETextAlign eAlign, bool bWrap, bool bEllipsis, int nLetterSpacing, float flMaxWidth, float flMaxHeight) = 0; // slot 16 (+0x80) [M]
    virtual IUITextLayout* CreateTextLayout(const wchar_t* pwchText, const char* pchFont, float flSize, float flLineHeight, EFontWeight eWeight, EFontStyle eStyle, EFontStretch eStretch, ETextAlign eAlign, bool bWrap, bool bEllipsis, int nLetterSpacing, float flMaxWidth, float flMaxHeight) = 0; // slot 15 (+0x78) [L]
    virtual IUITextLayout* CreateTextLayout(const uint32_t* pchText, const char* pchFont, float flSize, float flLineHeight, EFontWeight eWeight, EFontStyle eStyle, EFontStretch eStretch, ETextAlign eAlign, bool bWrap, bool bEllipsis, int nLetterSpacing, float flMaxWidth, float flMaxHeight) = 0; // slot 14 (+0x70) [M]
    virtual void FreeTextLayout(IUITextLayout*) = 0;                                                 // slot 17 (+0x88) [M]
    // slot 18 (+0x90) [H] element and order class: assert text "CUtlSortVector<class CUtlString,class panorama::FontNameListSort_t,...>" at client.dll:0xccc240
    virtual const CUtlSortVector<CUtlString, FontNameListSort_t, CUtlVector<CUtlString>>& GetSortedValidFontNames() = 0;     // client.dll:0xb4bca7
    virtual IUIInputEngine* UIInputEngine() = 0;                                                     // slot 19 (+0x98) [H]
    virtual IUILocalization* UILocalize() = 0;                                                       // slot 20 (+0xa0) [H]
    virtual IUISoundSystem* UISoundSystem() = 0;                                                     // slot 21 (+0xa8) [H]
    virtual IUISettings* UISettings() = 0;                                                           // slot 22 (+0xb0) [M]
    virtual IUILayoutManager* UILayoutManager() = 0;                                                 // slot 23 (+0xb8) [M]
    virtual IUIFileSystem* UIFileSystem() = 0;                                                       // slot 24 (+0xc0) [M]
    virtual IRenderDevice* GetRenderDevice() = 0;                                                    // slot 25 (+0xc8) [L] guess: CUIEngineSource2 override returning +0xaa8, the render device
    virtual void RegisterFrameFunc(void (*pfnFrameFunc)()) = 0;                                      // slot 26 (+0xd0) [L]
    virtual void ReloadLayoutFile(CPanoramaSymbol) = 0;                                              // slot 27 (+0xd8) [L]
    virtual void ToggleDebugMode() = 0;                                                              // slot 28 (+0xe0) [L]
    virtual const char* GetConsoleHistory() = 0;                                                     // slot 29 (+0xe8) [M]
    virtual IUIPanel* CreatePanel(IUIWindow* pWindow) = 0;                                           // slot 31 (+0xf8) [M] guess: argument type
    virtual void PanelDestroyed(IUIPanel* pPanel, IUIPanel* pParent) = 0;                            // slot 32 (+0x100) [H]
    virtual bool IsValidPanelPointer(const IUIPanel* pPanel) = 0;                                    // slot 33 (+0x108) [M]
    virtual CPanelHandle GetPanelHandle(const IUIPanel* pPanel) = 0;                                 // slot 34 (+0x110) [H]
    virtual IUIPanel* GetPanelPtr(const CPanelHandle& hPanel) = 0;                                   // slot 35 (+0x118) [H]
    virtual void CallBeforeStyleAndLayout(IUIPanel* pPanel) = 0;                                     // slot 36 (+0x120) [L]
    virtual void Unk_37() = 0;                                                                       // slot 37 (+0x128) [-] (placeholder)
    virtual void RegisterForPanelDestroyed() = 0;                                                    // slot 38 (+0x130) [L] arguments not mapped
    virtual void UnregisterForPanelDestroyed() = 0;                                                  // slot 39 (+0x138) [L] arguments not mapped
    // Declaration order of the next four = mac552 CUIEngine vtable (Itanium 40 / 41 are the two bodies with the
    // strings "CUIEngine::RegisterEventHandler" / "...UnregisterEventHandler", 42 / 43 the forwarders).
    virtual void RegisterEventHandler(CPanoramaSymbol symEvent, IUIPanel* pPanel, CUtlAbstractDelegate del) = 0; // slot 41 (+0x148) [H]
    virtual void UnregisterEventHandler(CPanoramaSymbol symEvent, IUIPanel* pPanel, CUtlAbstractDelegate del) = 0; // slot 43 (+0x158) [H]
    virtual void RegisterEventHandler(CPanoramaSymbol symEvent, IUIPanelClient* pClient, CUtlAbstractDelegate del) = 0; // slot 40 (+0x140) [H]
    virtual void UnregisterEventHandler(CPanoramaSymbol symEvent, IUIPanelClient* pClient, CUtlAbstractDelegate del) = 0; // slot 42 (+0x150) [H]
    virtual void UnregisterEventHandlersForPanel(IUIPanel* pPanel) = 0;                              // slot 44 (+0x160) [M]
    virtual void RegisterForUnhandledEvent(CPanoramaSymbol symEvent, CUtlAbstractDelegate del) = 0;  // slot 45 (+0x168) [H]
    virtual void UnregisterForUnhandledEvent(CPanoramaSymbol symEvent, CUtlAbstractDelegate del) = 0; // slot 46 (+0x170) [H]
    virtual void UnregisterForUnhandledEvents(void* pObject) = 0;                                    // slot 47 (+0x178) [M]
    virtual bool HaveEventHandlersRegisteredForType(CPanoramaSymbol symEvent) = 0;                   // slot 48 (+0x180) [M]
    virtual void RegisterPanelTypeEventHandler(CPanoramaSymbol symEvent, CPanoramaSymbol symPanelType, CUtlAbstractDelegate del, bool bHandleForChildren) = 0; // slot 49 (+0x188) [M]
    // bool result: inferred from the eight DispatchEvent<EVENT> bodies client.dll:0xb54640, 0xb73260, 0xb7a750, 0xb912c0,
    // 0xb913e0, 0xb991b0, 0xb992d0, 0xb993d0, which match only when this call's result is returned (no caller reads it).
    virtual bool DispatchEvent(IUIEvent* pEvent) = 0;                                                // slot 50 (+0x190) [H]
    virtual void DispatchEventAsync(float flDelay, IUIEvent* pEvent) = 0;                            // slot 51 (+0x198) [H]
    virtual bool AnyHandlerRegisteredForEvent(const CPanoramaSymbol& symEvent) = 0;                  // slot 52 (+0x1a0) [H]
    virtual CPanoramaSymbol GetLastDispatchedEventSymbol() = 0;                                      // slot 53 (+0x1a8) [M]
    virtual IUIPanel* GetLastDispatchedEventTargetPanel() = 0;                                       // slot 54 (+0x1b0) [M]
    virtual void RegisterEventFilter(CUtlAbstractDelegate del) = 0;                                  // slot 55 (+0x1b8) [H]
    virtual void UnregisterEventFilter(CUtlAbstractDelegate del) = 0;                                // slot 56 (+0x1c0) [H]
    virtual void LayoutAndPaintWindows() = 0;                                                        // slot 57 (+0x1c8) [M]
    virtual const char* GetApplicationInstallPath() = 0;                                             // slot 58 (+0x1d0) [M]
    virtual const char* GetApplicationUserDataPath() = 0;                                            // slot 59 (+0x1d8) [M]
    virtual void RegisterNamedLocalPath(const char* pchName, const char* pchPath, bool b1, bool b2) = 0; // slot 60 (+0x1e0) [L]
    virtual void RegisterNamedUserPath(const char* pchName, const char* pchPath, bool b1, bool b2) = 0; // slot 61 (+0x1e8) [L]
    virtual void RegisterCustomFontPath(const char*) = 0;                                            // slot 62 (+0x1f0) [L]
    virtual void GetLocalPathForNamedPath(const char* pchName) = 0;                                  // slot 63 (+0x1f8) [L] return type not mapped
    virtual void GetLocalPathForRelativePath(const char* pchName, const char* pchRelative, CUtlString* pOut) = 0; // slot 64 (+0x200) [M]
    virtual void RegisterNamedRemoteHost(const char* pchName, const char* pchHost) = 0;              // slot 65 (+0x208) [L]
    virtual void GetRemoteHostForNamedHost(const char* pchName) = 0;                                 // slot 66 (+0x210) [L] return type not mapped
    virtual void RegisterXHeader(const char* pchName, const char* pchValue) = 0;                     // slot 67 (+0x218) [L]
    virtual int GetXHeaderCount() = 0;                                                               // slot 68 (+0x220) [M]
    virtual void GetXHeader(int i, CUtlString* pName, CUtlString* pValue) = 0;                       // slot 69 (+0x228) [M]
    virtual void SetCookieHeaderForNamedRemoteHost() = 0;                                            // slot 70 (+0x230) [L]
    virtual void SetCookieHeaderForRemoteHost() = 0;                                                 // slot 71 (+0x238) [L]
    virtual void GetCookieHeadersForNamedRemoteHost(const char* pchName) = 0;                        // slot 72 (+0x240) [L] return type not mapped
    virtual void GetCookieHeadersForRemoteHost(const char* pchHost) = 0;                             // slot 73 (+0x248) [L] return type not mapped
    virtual void GetCookieValueForRemoteHost(const char* pchHost, const char* pchName, CUtlString* pOut) = 0; // slot 74 (+0x250) [M]
    virtual void BSetCookieForWebRequests(const char* pchHost, const char* pchName, const char* pchValue) = 0; // slot 75 (+0x258) [L]
    virtual void BClearCookieForWebRequests(const char* pchHost, const char* pchName, const char* pchValue) = 0; // slot 76 (+0x260) [H]
    virtual IUIHTMLController* AccessHTMLController() = 0;                                           // slot 77 (+0x268) [M]
    virtual void Unk_78() = 0;                                                                       // slot 78 (+0x270) [L] (placeholder)
    virtual void AddFrameListener(IUIEngineFrameListener*) = 0;                                      // slot 79 (+0x278) [L]
    virtual void RemoveFrameListener(IUIEngineFrameListener*) = 0;                                   // slot 80 (+0x280) [L]
    virtual void RegisterMouseCanActivateParent(IUIPanel* pPanel, const char* pchParentID) = 0;      // slot 81 (+0x288) [L]
    virtual void UnregisterMouseCanActivateParent(IUIPanel* pPanel) = 0;                             // slot 82 (+0x290) [L]
    virtual void GetMouseCanActivateParent(IUIPanel* pPanel) = 0;                                    // slot 83 (+0x298) [L] return type not mapped
    virtual bool AnyWindowHasFocus() = 0;                                                            // slot 84 (+0x2a0) [M]
    virtual bool AnyVisibleWindowHasFocus() = 0;                                                     // slot 85 (+0x2a8) [L]
    virtual bool AnyOverlayWindowHasFocus() = 0;                                                     // slot 86 (+0x2b0) [L]
    virtual IUIWindow* GetFocusedWindow(IUIWindow* pWindow) = 0;                                     // slot 87 (+0x2b8) [L] guess: argument (the callers client.dll:0xb050a3 pass null in rdx)
    virtual double GetLastInputTime() = 0;                                                           // slot 88 (+0x2c0) [M]
    virtual float UpdateLastInputTime() = 0;                                                         // slot 89 (+0x2c8) [M]
    virtual void ClearClipboard() = 0;                                                               // slot 90 (+0x2d0) [M]
    virtual void CopyToClipboard(const char* pchText, const char* pchHTML) = 0;                      // slot 91 (+0x2d8) [L]
    virtual void GetClipboardText(CUtlString* pText, CUtlString* pHTML) = 0;                         // slot 92 (+0x2e0) [H]
    virtual const char* GetDisplayLanguage() = 0;                                                    // slot 93 (+0x2e8) [L]
    virtual void Unk_94() = 0;                                                                       // slot 94 (+0x2f0) [-] (placeholder)
    virtual void Unk_95() = 0;                                                                       // slot 95 (+0x2f8) [-] (placeholder)
    virtual void Unk_96() = 0;                                                                       // slot 96 (+0x300) [-] (placeholder)
    virtual bool HasOverlayForApp(uint64_t nAppID, uint64_t nOverlayID) = 0;                         // slot 97 (+0x308) [L]
    virtual void TrackOverlayForApp(uint64_t nAppID, uint64_t nOverlayID, void* pOverlay) = 0;       // slot 98 (+0x310) [L]
    virtual void DeleteOverlayInstanceForApp(uint64_t nAppID, uint64_t nOverlayID, void* pOverlay) = 0; // slot 99 (+0x318) [L]
    virtual void OverlayForApp(uint64_t nAppID, uint64_t nOverlayID) = 0;                            // slot 100 (+0x320) [L]
    virtual void Unk_101() = 0;                                                                      // slot 101 (+0x328) [-] (placeholder)
    virtual IUIPanelStyle* AllocPanelStyle(IUIPanel* pPanel) = 0;                                    // slot 102 (+0x330) client.dll:0xb133ed passes only a null panel
    virtual void FreePanelStyle(IUIPanelStyle* pStyle) = 0;                                          // slot 103 (+0x338) [M]
    virtual void SetPanelWaitingAsyncDelete(IUIPanel* pPanel) = 0;                                   // slot 104 (+0x340) [L]
    virtual bool IsPanelWaitingAsyncDelete(IUIPanel* pPanel) = 0;                                    // slot 105 (+0x348) [L]
    virtual void PulseActiveControllerHaptic(int nController, int nPulse) = 0;                       // slot 106 (+0x350) [L] client.dll:0xaf7d3b; guess: parameter names
    virtual int GetActiveController() = 0;                                                           // slot 107 (+0x358) [-] client.dll:0xaf7d2a; guess: name
    virtual void MarkLayerToRepaintThreadSafe(uint64_t nLayerID) = 0;                                // slot 108 (+0x360) [M]
    virtual void AddDirectoryChangeWatch(const char* pchPath) = 0;                                   // slot 109 (+0x368) [L]
    virtual int GetWheelScrollLines() = 0;                                                           // slot 110 (+0x370) [H]
    virtual int RunScript(IUIPanel* pPanel, const char* pchScript, const char* pchContextPath, int nLine, int nColumn, bool bAlreadyCompiled) = 0; // slot 111 (+0x378) [M] stub in this no-V8 build
    virtual int RunScript2() = 0;                                                                    // slot 112 (+0x380) [M] guess: second RunScript entry of the listing; stub in this no-V8 build
    virtual void ExposeObjectTypeToJavaScript(const char* pchType, const CUtlAbstractDelegate& del) = 0; // slot 113 (+0x388) [M] stub in this no-V8 build
    virtual bool IsObjectTypeExposedToJavaScript(const char* pchType) = 0;                           // slot 114 (+0x390) [M] stub in this no-V8 build
    virtual void ExposeGlobalObjectToJavaScript(const char* pchName, void* pObject, const char* pchType, bool bTemporary) = 0; // slot 115 (+0x398) [M] stub in this no-V8 build
    virtual void ClearGlobalObjectForJavaScript(const char* pchName, void* pObject) = 0;             // slot 116 (+0x3a0) [M] stub in this no-V8 build
    virtual void DeleteJSObjectInstance(IUIJSObject* pObject) = 0;                                   // slot 117 (+0x3a8) [M] stub in this no-V8 build
    virtual IUIPanel* GetPanelForJavaScriptContext() = 0;                                            // slot 118 (+0x3b0) [M]
    virtual void* GetJavaScriptContextForPanel(IUIPanel* pPanel) = 0;                                // slot 119 (+0x3b8) [M] stub in this no-V8 build
    virtual void OutputJSExceptionToConsole() = 0;                                                   // slot 120 (+0x3c0) [M]
    virtual void AddGlobalV8FunctionTemplate() = 0;                                                  // slot 121 (+0x3c8) [M]
    virtual void* GetV8GlobalContext() = 0;                                                          // slot 122 (+0x3d0) [M]
    virtual void* GetCurrentV8ObjectTemplateToSetup() = 0;                                           // slot 123 (+0x3d8) [M]
    virtual IUIStyleFactory* UIStyleFactory() = 0;                                                   // slot 124 (+0x3e0) [H] public listing name (was at slot 125); client.dll:0xb95080, 0xb98c20, 0xb8d560 use the result as the style factory
    virtual void Unk_125() = 0;                                                                      // slot 125 (+0x3e8) [L] (placeholder)
    virtual void GetV8Isolate() = 0;                                                                 // slot 126 (+0x3f0) [M]
    virtual void* CreateV8PanelInstance(IUIPanel* pPanel) = 0;                                       // slot 127 (+0x3f8) [M] stub in this no-V8 build
    virtual void* CreateV8PanelStyleInstance(IUIPanelStyle* pStyle) = 0;                             // slot 128 (+0x400) [M] stub in this no-V8 build
    virtual void* CreateV8ObjectInstance(const char* pchType, void* pObject, IUIJSObject* pJSObject) = 0; // slot 129 (+0x408) [M] stub in this no-V8 build
    virtual void InitiateAsyncJSONWebAPIRequest() = 0;                                               // slot 130 (+0x410) [M]
    virtual void InitiateAsyncJSONWebAPIRequest2() = 0;                                              // slot 131 (+0x418) [M]
    virtual void CancelAsyncJSONWebAPIRequest(uint32_t nRequest) = 0;                                // slot 132 (+0x420) [L]
    virtual CUtlString ResolvePath(const char* pchPath) = 0;                                         // slot 133 (+0x428) [M] returns a string: client.dll:0xbb17f1
    virtual void RegisterEventWithEngine(CPanoramaSymbol& symEvent, UIEventFactory* pFactory) = 0;   // slot 134 (+0x430) [L]
    virtual bool IsValidEventName(CPanoramaSymbol symEvent) = 0;                                     // slot 135 (+0x438) [L]
    virtual bool IsValidPanelEvent(CPanoramaSymbol symEvent, int* pnArgs) = 0;                       // slot 136 (+0x440) [L]
    virtual void CreateInputEventFromSymbol(CPanoramaSymbol symEvent, IUIPanel* pPanel, EPanelEventSource_t eSource, int nRepeats) = 0; // slot 137 (+0x448) [L]
    virtual IUIEvent* CreateEventFromString(IUIPanel* pPanel, const char* pchString, const char** ppchEnd) = 0; // slot 138 (+0x450) [H] 1012 B event-string parser (was IClientUIEngineCmds::ParseEvent)
    virtual void Unk_139() = 0;                                                                      // slot 139 (+0x458) [-] (placeholder)
    virtual void RegisterPanelFactoryWithEngine(CPanoramaSymbol symType, CPanel2DFactory* pFactory) = 0; // slot 140 (+0x460) [H]
    virtual bool RegisteredPanelType(CPanoramaSymbol symType) = 0;                                   // slot 141 (+0x468) [M]
    // Declared here (mac552 CUIEngine vtable: Itanium slot 142, right after the two functions that use the same
    // panel-factory map); MSVC places it with its overload CreatePanel(IUIWindow*) above, ahead of it.
    virtual IUIPanelClient* CreatePanel(const CPanoramaSymbol* pType, const char* pchID, IUIPanel* pParent) = 0; // slot 30 (+0xf0) [H]
    virtual void CreateDebuggerWindow() = 0;                                                         // slot 142 (+0x470) [M]
    virtual void CloseDebuggerWindow() = 0;                                                          // slot 143 (+0x478) [M]
    virtual int RegisterScheduledDelegate(double flDelay, CUtlDelegate<void()> del) = 0;             // slot 144 (+0x480) [H]
    virtual void CancelScheduledDelegate(int nID) = 0;                                               // slot 145 (+0x488) [M]
    virtual double GetLastScheduledDelegateRunTime() = 0;                                            // slot 146 (+0x490) [M]
    virtual uint16_t MakeSymbol(const char* pchName) = 0;                                            // slot 147 (+0x498) [H] returns the id in ax: client.dll:0xaff3b8, 0xaff587
    virtual const char* ResolveSymbol(CPanoramaSymbol sym) = 0;                                      // slot 148 (+0x4a0) [H]
    virtual void QueueDecrementRefNextFrame() = 0;                                                   // slot 149 (+0x4a8) [M] arguments not mapped
    virtual int RegisterJSGenericCallback() = 0;                                                     // slot 150 (+0x4b0) [M] stub in this no-V8 build
    virtual void InvokeJSGenericCallback() = 0;                                                      // slot 151 (+0x4b8) [M] stub in this no-V8 build
    virtual void UnregisterJSGenericCallback(int nCallback) = 0;                                     // slot 152 (+0x4c0) [M] stub in this no-V8 build
    virtual int GetNumRegisterJSScopes() = 0;                                                        // slot 153 (+0x4c8) [M]
    virtual void GetRegisterJSScopeInfo(int nScope, RegisterJSScopeInfo_t* pInfo) = 0;               // slot 154 (+0x4d0) [M] stub in this no-V8 build
    virtual void GetRegisterJSEntryInfo(int nScope, int nEntry, RegisterJSEntryInfo_t* pInfo) = 0;   // slot 155 (+0x4d8) [M] stub in this no-V8 build
    virtual void StartRegisterJSScope(const char* pchName, const char* pchDescription) = 0;          // slot 156 (+0x4e0) [M] stub in this no-V8 build
    virtual void EndRegisterJSScope() = 0;                                                           // slot 157 (+0x4e8) [M]
    virtual void NewRegisterJSEntry(const char* pchName, uint32_t nFlags, const char* pchDescription, RegisterJSType_t eType) = 0; // slot 158 (+0x4f0) [M] stub in this no-V8 build
    virtual void SetRegisterJSEntryParams(int nEntry, uint8_t nParams, RegisterJSType_t* pTypes) = 0; // slot 159 (+0x4f8) [M] stub in this no-V8 build
    virtual void ClearFileCache() = 0;                                                               // slot 160 (+0x500) [L]
    virtual void ReloadLocalization() = 0;                                                           // slot 161 (+0x508) [-] guess: CUIEngineSource2 override; name used by the client concommand source (was IClientUIEngineCmds::ReloadLocalization)
    virtual void PrintCacheStatus() = 0;                                                             // slot 162 (+0x510) [L]
    virtual void GetWindowsForDebugger(CUtlVector<IUIWindow*>* pvecWindows) = 0;                     // slot 163 (+0x518) [L] src: client.dll:0xb88783
    virtual void SetPaintCountTrackingEnabled(bool) = 0;                                             // slot 164 (+0x520) [L]
    virtual bool GetPaintCountTrackingEnabled() = 0;                                                 // slot 165 (+0x528) [L]
    virtual void IncrementPaintCountForPanel(uint64_t nPanel, bool bCached, double flTime) = 0;      // slot 166 (+0x530) [L]
    virtual void GetPanelPaintInfo(uint64_t nPanel, uint32_t& nCount, bool& bCached, double& flTime) = 0; // slot 167 (+0x538) [L]
    virtual void Unk_168() = 0;                                                                      // slot 168 (+0x540) [-] (placeholder)
    virtual void Unk_169() = 0;                                                                      // slot 169 (+0x548) [-] (placeholder)
    virtual bool HasAnyWindows() = 0;                                                                // slot 170 (+0x550) [L]
    virtual void TextEntryFocusChange(IUIPanel* pPanel) = 0;                                         // slot 171 (+0x558) [L]
};

} // namespace panorama

extern panorama::IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

namespace panorama {
// Public panorama accessor name (p1).  Calling through it loads the engine pointer BEFORE the call's arguments are
// evaluated, which is the shipped order of dispatch sites such as client 0x115420
// (`mov rsi,[g_pUIEngine]` ... build the event ... `call [rax+0x198]`); `g_pUIEngine->F(args)` loads it after them.
inline IUIEngine* UIEngine() { return ::g_pUIEngine; }
} // namespace panorama
