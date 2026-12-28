#pragma once
// Canonical Panorama base types shared by panorama/iuiengine.h, panorama/iuipanel.h, panorama/panel2d.h.
// src: RTTI .?AVCPanoramaSymbol@panorama@@ (client.dll: CPanoramaSymbol is a CLASS);
//      RTTI .?AV?$CPanelPtr@VIUIPanel@panorama@@@panorama@@ / .?AV?$CPanelPtr@VCPanel2D@panorama@@@panorama@@;
//      research map work/notes/panorama-vtable-map.md (r2, 2026-11-28) for the interface set.
// Owner: i10 (work/notes/shared-header-changes.md).  Include panorama/panel2d.h (or panorama_panel2d.h) rather
// than this file directly unless only the types are needed.

#include <stddef.h>
#include <stdint.h>

#include "../tier1_containers.h"

// Source SDK DECLARE_POINTER_HANDLE(PlatWindow_t) form.
struct PlatWindow_t__;
typedef PlatWindow_t__* PlatWindow_t;

class IConCommandBaseAccessor; // public Source SDK tier1 interface
class IRenderDevice;           // Source 2 rendersystem interface
class Vector;                 // mathlib (class-keyed: RTTI .?AVVector@@)

// Panel handle (8 bytes: index + serial). Namespace unverified: no RTTI or mangled name in client.dll names it, so it
// stays in the global namespace where the recorded sources expect it.
#pragma pack(push, 4)
struct CPanelHandle {
    int32_t m_nIndex; // compared signed (client.dll:0xb8ade0)
    uint32_t m_nSerial;

    CPanelHandle();
    CPanelHandle(const CPanelHandle&) = default;
    CPanelHandle& operator=(const CPanelHandle&) = default;

    bool operator==(const CPanelHandle& rhs) const {
        return m_nIndex == rhs.m_nIndex && m_nSerial == rhs.m_nSerial;
    }
    bool operator!=(const CPanelHandle& rhs) const {
        return !(*this == rhs);
    }
    // src: client.dll:0xb8ade0 (order of the dirty panels of the debugger)
    bool operator<(const CPanelHandle& rhs) const {
        if (m_nIndex != rhs.m_nIndex)
            return m_nIndex < rhs.m_nIndex;
        return m_nSerial < rhs.m_nSerial;
    }
};
#pragma pack(pop)
static_assert(sizeof(CPanelHandle) == 0x08, "CPanelHandle size mismatch");

extern CPanelHandle g_InvalidPanelHandle; // src: client.dll:0x1052a50

// A default-constructed handle is the invalid handle, copied whole (one 8-byte move in the shipped event parsers,
// e.g. client.dll:0xb1da20; w251).
inline CPanelHandle::CPanelHandle() { *this = g_InvalidPanelHandle; }

namespace panorama {

// src: RTTI .?AVCPanoramaSymbol@panorama@@ (class, 2 bytes). The user-declared copy constructor is what makes MSVC
// pass it BY VALUE through a stack copy whose address is passed (seen at every IUIPanel / IUIPanelClient / IUIEngine
// call site that takes a symbol, research map "ABI facts").
class CPanoramaSymbol {
public:
    CPanoramaSymbol() = default;
    CPanoramaSymbol(const char* pchName); // src: client.dll:0xaff4f0
    CPanoramaSymbol(const CPanoramaSymbol& rhs) : m_nId(rhs.m_nId) {}
    const char* String() const; // src: client.dll:0xaff650 (public SDK CPanoramaSymbol::String)
    bool operator==(const CPanoramaSymbol& rhs) const { return m_nId == rhs.m_nId; }
    bool operator!=(const CPanoramaSymbol& rhs) const { return m_nId != rhs.m_nId; }

    uint16_t m_nId;
};
static_assert(sizeof(CPanoramaSymbol) == 2, "CPanoramaSymbol size");

// Delegates are 16 bytes (object + method) and passed BY VALUE (stack copy, address passed).
// Namespace: kept in panorama because recorded symbols contain CUtlAbstractDelegate@panorama@@ (29 rows); the
// public SDK declares it in the global namespace (CUtlDelegate is global in client.dll RTTI).
struct CUtlAbstractDelegate {
    void* m_pObject;
    void* m_pfnMethod;
    CUtlAbstractDelegate() {}
    CUtlAbstractDelegate(void* pObject, void* pfnMethod) : m_pObject(pObject), m_pfnMethod(pfnMethod) {}
    // User-provided copy constructor (p2; the public FastDelegate memento behind tier1 delegates has one): it makes
    // MSVC pass a delegate by value through its OWN argument temporary, so two registrations in one constructor build
    // their {object, method} pairs in two stack slots (client 0x1d9130: [rsp+0x20] and [rsp+0x30]; 0x1fb1b0, 0x144ce0).
    CUtlAbstractDelegate(const CUtlAbstractDelegate& rhs) : m_pObject(rhs.m_pObject), m_pfnMethod(rhs.m_pfnMethod) {}
};
static_assert(sizeof(CUtlAbstractDelegate) == 0x10, "CUtlAbstractDelegate size mismatch");

template <typename Sig>
class CUtlDelegate;

template <typename R, typename... Args>
class CUtlDelegate<R(Args...)> {
public:
    void* m_pObject;
    R (*m_pfnMethod)(void*, Args...);

    CUtlDelegate(const CUtlAbstractDelegate& rhs) {
        m_pfnMethod = reinterpret_cast<R (*)(void*, Args...)>(rhs.m_pfnMethod);
        m_pObject = rhs.m_pObject;
    }

    R operator()(Args... args) const {
        return m_pfnMethod(m_pObject, args...);
    }
};

// Member-function delegate maker, public SDK utldelegate.h name (UtlMakeDelegate(pObject, &Class::Method)); p1.
// The SDK reduces the bound member function to a plain code address with a union cast (its horrible_cast); only
// the single-inheritance form (member pointer = code address) is provided here.  Shipped shape (panel constructors,
// e.g. client 0x1a1950): `lea rax,[method]; mov [del.m_pObject],this; mov [del.m_pfnMethod],rax`.
template <class T, typename R, typename... Args>
inline CUtlAbstractDelegate UtlMakeDelegate(T* pObject, R (T::*pfnMethod)(Args...)) {
    static_assert(sizeof(pfnMethod) == sizeof(void*), "UtlMakeDelegate: single-inheritance member pointers only");
    union {
        R (T::*m_pfnBound)(Args...);
        void* m_pfnCode;
    } cast;
    cast.m_pfnBound = pfnMethod;
    return CUtlAbstractDelegate(pObject, cast.m_pfnCode);
}

// Static-function delegate maker (public SDK utldelegate.h UtlMakeDelegate(pfn) overload): no object, the function
// address as the method (p3 / p5).  Shipped shape (panorama::CButton constructor client 0xaff670, factory 0xb00650):
// `mov qword [del.m_pObject],0; mov [del.m_pfnMethod],fn`.
template <typename R, typename... Args>
inline CUtlAbstractDelegate UtlMakeDelegate(R (*pfnFunction)(Args...)) {
    union {
        R (*m_pfnBound)(Args...);
        void* m_pfnCode;
    } cast;
    cast.m_pfnBound = pfnFunction;
    return CUtlAbstractDelegate(nullptr, cast.m_pfnCode);
}

// Interfaces (vtables in panorama/iuiengine.h, panorama/iuipanel.h, panorama/panel2d.h).
class IUIEngine;
class IUIPanel;
class IUIPanelClient;
class CPanel2D;
class IUIEvent;

// Sub-interfaces reached through engine / panel getters (vtables not mapped yet: research map "Secondary interfaces").
class IUIWindow;
class IUIPanelStyle;
class IUISettings;
class IUITextLayout;
class IUIInputEngine;
class IUILocalization;
class IUISoundSystem;
class IUILayoutManager;
class IUIFileSystem;
class IUIHTMLController;
class IUIEngineFrameListener;
class IUIJSObject;
class IUIScrollBar;
class IUIImageManager;
class IUIRenderEngine;
class CPanel2DFactory;
class UIEventFactory;
class CUILength;
struct CascadeStyleFileInfo_t;
struct ParsedPanelProperty_t;
struct KeyData_t;
struct MouseData_t;
struct GamePadData_t;
struct RegisterJSScopeInfo_t;
struct RegisterJSEntryInfo_t;

// Enumerations named by the public Linux listing; enumerators not mapped (opaque declarations).
enum EFontWeight : uint8_t; // one byte each: client.dll:0xb8ac10 reads them from the style and hands them to CreateTextLayout
enum EFontStyle : uint8_t;
enum EFontStretch : uint8_t; // guess: name (third font property, next to weight and style)
enum ETextAlign : uint8_t;
enum EPanelRepaint : int;
enum EStyleRepaint : int;
enum EStyleFlags : int;
enum EFocusMoveDirection : uint8_t; // passed in a byte register (client.dll:0xafc3a0)
enum EMouseCanActivate : uint8_t; // returned in a byte register (client.dll:0xaf7bda)
enum ScrollBehavior_t : uint8_t; // passed in a byte register (client.dll:0xaf8680)
enum RegisterJSType_t : int;
enum EPanelEventSource_t : uint8_t; // underlying type from panorama_events_p22.h (1-byte event argument)

} // namespace panorama
