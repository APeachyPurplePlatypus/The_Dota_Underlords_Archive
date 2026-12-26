#pragma once
// src: RTTI verified Panorama UI event hierarchy (IUIEvent, CUIEventBase, CUIEvent0..6, CUIPanelEvent0..5; verified in client.dll:0x086f40, 0x118750, 0xb02870)
// The event target is the panel's IUIPanel (IUIEngine::GetPanelHandle takes const IUIPanel*; events created from a
// panel client pass IUIPanelClient::UIPanel(), w179/w251); the stored handle is a CPanelPtr<IUIPanel>.
// Owner since 2026-11-28: i10 (work/notes/shared-header-changes.md).

#include <stddef.h>
#include <stdint.h>

#include "tier0_memalloc.h"
#include "tier1_containers.h"

#include "panorama/iuiengine.h"
#include "panorama/iuipanel.h"
#include "panorama/panelptr.h"

// CPanelHandle / g_InvalidPanelHandle, CPanoramaSymbol, CUtlAbstractDelegate / CUtlDelegate: panorama/panorama_types.h.
// panorama::IUIEngine (all 172 slots, g_pUIEngine): panorama/iuiengine.h.  panorama::IUIPanel: panorama/iuipanel.h.
// panorama::CPanelPtr<T>: panorama/panelptr.h.

struct CUIEventType {
    uint16_t m_nValue;
    CUIEventType() : m_nValue(0xFFFF) {}
};
static_assert(sizeof(CUIEventType) == 0x02, "CUIEventType size mismatch");

namespace panorama {

template <typename T>
struct CUIEventArgTraits {
    using StorageType = T;
    static const T& ToArg(const T& v) { return v; }
    static T ToInit(T v) { return v; }
    static void Clear(T&) {}
};

// String event arguments are heap copies owned by the event. The copy and the release are out-of-line panorama
// helpers (not CUtlString members: neither returns `this`, the release neither tests nor clears the pointer).
// guess: names UIEventSet / UIEventFree after the public panorama uievent.h helper pair; the same pair exists for
//        IUIEvent* arguments (client.dll:0xaf4d20 copy via IUIEvent::Clone, 0xaf4ce0 delete).
class IUIEvent;
void UIEventSet(const char** ppTo, const char* const& pchFrom); // src: client.dll:0xaf4d50 (strdup through g_pMemAlloc, null stays null)
void UIEventFree(const char*& pch);                             // src: client.dll:0xaf4d00 (g_pMemAlloc->Free)
void UIEventSet(IUIEvent** ppTo, IUIEvent* const& pFrom);       // src: client.dll:0xaf4d20 (copy of the event, null stays null)
void UIEventFree(IUIEvent*& pEvent);                            // src: client.dll:0xaf4ce0 (deletes the event if set)
// Arguments that own nothing need no release.
template <typename T>
inline void UIEventFree(T&) {}

// guess: wrapper name. Storage of one `const char*` event argument (8 bytes, no destructor: the event destructor
// releases it through UIEventFree).
struct CUIEventStringArg {
    const char* m_pString;
    CUIEventStringArg() {}
    CUIEventStringArg(const char* const& pchFrom) { UIEventSet(&m_pString, pchFrom); }
};
static_assert(sizeof(CUIEventStringArg) == 0x08, "CUIEventStringArg size mismatch");

// guess: wrapper name. Storage of one `IUIEvent*` event argument (an owned copy of the event; client.dll:0x121550
// ~CUIPanelEvent1<IUIEvent*> releases it through 0xaf4ce0).
struct CUIEventEventArg {
    IUIEvent* m_pEvent;
    CUIEventEventArg() {}
    CUIEventEventArg(IUIEvent* const& pFrom) { UIEventSet(&m_pEvent, pFrom); }
};
static_assert(sizeof(CUIEventEventArg) == 0x08, "CUIEventEventArg size mismatch");

template <>
struct CUIEventArgTraits<IUIEvent*> {
    using StorageType = CUIEventEventArg;
    static IUIEvent* ToArg(const CUIEventEventArg& p) { return p.m_pEvent; }
    static IUIEvent* const& ToInit(IUIEvent* const& p) { return p; }
    static void Clear(CUIEventEventArg& p) { UIEventFree(p.m_pEvent); }
};

template <>
struct CUIEventArgTraits<const char*> {
    using StorageType = CUIEventStringArg;
    static const char* ToArg(const CUIEventStringArg& s) { return s.m_pString; }
    static const char* const& ToInit(const char* const& s) { return s; }
    static void Clear(CUIEventStringArg& s) { UIEventFree(s.m_pString); }
};

// Event constructors default-construct their argument members and then assign each one, in argument order, in the
// constructor body (p1; client 0x1399e0 CUIPanelEvent4<const char*, const char*, CPanelPtr<CPanel2D>, const char*>: the
// handle member is first set to the invalid handle, then two strings are copied, then the handle is assigned, then the
// last string; 0x13bbb0: the PlayerSlot_t member is zeroed before the string copy and assigned after it).
// guess: helper name. Plain arguments are assigned; string / event arguments are copied through UIEventSet.
template <typename TStorage, typename T>
inline void UIEventArgSet(TStorage& to, const T& from) { to = from; }
inline void UIEventArgSet(CUIEventStringArg& to, const char* const& pchFrom) { UIEventSet(&to.m_pString, pchFrom); }
inline void UIEventArgSet(CUIEventEventArg& to, IUIEvent* const& pFrom) { UIEventSet(&to.m_pEvent, pFrom); }

// src: RTTI .?AVIUIEvent@panorama@@
class IUIEvent {
public:
    virtual ~IUIEvent() {}                                            // slot 0 (+0x00)
    virtual const CPanelPtr<IUIPanel>& GetTargetPanelPtr() const = 0; // slot 1 (+0x08)
    virtual void GetEventDetails() = 0;                               // slot 2 (+0x10)
    virtual CUIEventType GetEventType() const = 0;                    // slot 3 (+0x18)
    // slot 4 (+0x20): the shared `return false` stub client.dll:0x74440 in every event vtable (CUIEvent0 0xcbf4c0,
    // CUIPanelEvent0 0xcbd840: seven slots each; p7's finding 2026-11-29).
    // guess: name (public panorama uievent.h has `virtual bool CanBubble() const` at this place)
    virtual bool CanBubble() const = 0;
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const = 0; // slot 5 (+0x28)
    virtual IUIEvent* Clone() const = 0;                              // slot 6 (+0x30): the allocating copy (0xc3c50 for CUIEvent0; called through +0x30 at client.dll:0x947682)
};
static_assert(sizeof(IUIEvent) == 0x08, "IUIEvent size mismatch");

// src: RTTI .?AVCUIEventBase@panorama@@
class CUIEventBase : public IUIEvent {
public:
    CUIEventType m_EventType;          // +0x08
    CPanelPtr<IUIPanel> m_TargetPanel; // +0x0c

    CUIEventBase(CUIEventType eventType, const IUIPanel* pTarget) {
        m_EventType = eventType;
        m_TargetPanel = pTarget; // CPanelPtr::operator=(const IUIPanel*): handle of the panel, invalid for null
    }

    virtual ~CUIEventBase() override {}
    virtual const CPanelPtr<IUIPanel>& GetTargetPanelPtr() const override { return m_TargetPanel; }
    virtual void GetEventDetails() override {}
    virtual CUIEventType GetEventType() const override { return m_EventType; }
    virtual bool CanBubble() const override { return false; }
};
static_assert(offsetof(CUIEventBase, m_EventType) == 0x08, "CUIEventBase::m_EventType offset mismatch");
static_assert(offsetof(CUIEventBase, m_TargetPanel) == 0x0c, "CUIEventBase::m_TargetPanel offset mismatch");
static_assert(sizeof(CUIEventBase) == 0x18, "CUIEventBase size mismatch");

// Non-panel-prefixed dispatch events (CUIEvent0..CUIEvent6)
class CUIEvent0 : public CUIEventBase {
public:
    CUIEvent0(CUIEventType eventType, const IUIPanel* pTarget) : CUIEventBase(eventType, pTarget) {}
    virtual ~CUIEvent0() override {}
    virtual IUIEvent* Clone() const override { return new CUIEvent0(GetEventType(), GetTargetPanelPtr().Get()); }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool()> fn(del);
        return fn();
    }
};

template <typename T0>
class CUIEvent1 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    CUIEvent1(CUIEventType eventType, const IUIPanel* pTarget, T0 a0)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); }
    virtual ~CUIEvent1() override { CUIEventArgTraits<T0>::Clear(m_Arg0); }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent1<T0>(GetEventType(), GetTargetPanelPtr().Get(), CUIEventArgTraits<T0>::ToArg(m_Arg0));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0));
    }
};

template <typename T0, typename T1>
class CUIEvent2 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    CUIEvent2(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); }
    virtual ~CUIEvent2() override { CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1); }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent2<T0, T1>(GetEventType(), GetTargetPanelPtr().Get(),
                                     CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1));
    }
};

template <typename T0, typename T1, typename T2>
class CUIEvent3 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    CUIEvent3(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); UIEventArgSet(m_Arg2, a2); }
    virtual ~CUIEvent3() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1); CUIEventArgTraits<T2>::Clear(m_Arg2);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent3<T0, T1, T2>(GetEventType(), GetTargetPanelPtr().Get(),
                                         CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                         CUIEventArgTraits<T2>::ToArg(m_Arg2));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1), CUIEventArgTraits<T2>::ToArg(m_Arg2));
    }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
class CUIEvent6 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    typename CUIEventArgTraits<T3>::StorageType m_Arg3;
    typename CUIEventArgTraits<T4>::StorageType m_Arg4;
    typename CUIEventArgTraits<T5>::StorageType m_Arg5;
    CUIEvent6(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4, T5 a5)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); UIEventArgSet(m_Arg2, a2); UIEventArgSet(m_Arg3, a3); UIEventArgSet(m_Arg4, a4); UIEventArgSet(m_Arg5, a5); }
    virtual ~CUIEvent6() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1); CUIEventArgTraits<T2>::Clear(m_Arg2);
        CUIEventArgTraits<T3>::Clear(m_Arg3); CUIEventArgTraits<T4>::Clear(m_Arg4); CUIEventArgTraits<T5>::Clear(m_Arg5);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent6<T0, T1, T2, T3, T4, T5>(GetEventType(), GetTargetPanelPtr().Get(),
                                                     CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                                     CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3),
                                                     CUIEventArgTraits<T4>::ToArg(m_Arg4), CUIEventArgTraits<T5>::ToArg(m_Arg5));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2, T3, T4, T5)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3),
                  CUIEventArgTraits<T4>::ToArg(m_Arg4), CUIEventArgTraits<T5>::ToArg(m_Arg5));
    }
};

// Panel-prefixed dispatch events (CUIPanelEvent0..CUIPanelEvent5)
class CUIPanelEvent0 : public CUIEventBase {
public:
    CUIPanelEvent0(CUIEventType eventType, const IUIPanel* pTarget) : CUIEventBase(eventType, pTarget) {}
    virtual ~CUIPanelEvent0() override {}
    virtual IUIEvent* Clone() const override { return new CUIPanelEvent0(GetEventType(), GetTargetPanelPtr().Get()); }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<IUIPanel>&)> fn(del);
        return fn(GetTargetPanelPtr());
    }
};

template <typename T0>
class CUIPanelEvent1 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    CUIPanelEvent1(CUIEventType eventType, const IUIPanel* pTarget, T0 a0)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); }
    virtual ~CUIPanelEvent1() override { CUIEventArgTraits<T0>::Clear(m_Arg0); }
    virtual IUIEvent* Clone() const override {
        return new CUIPanelEvent1<T0>(GetEventType(), GetTargetPanelPtr().Get(), CUIEventArgTraits<T0>::ToArg(m_Arg0));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<IUIPanel>&, T0)> fn(del);
        return fn(GetTargetPanelPtr(), CUIEventArgTraits<T0>::ToArg(m_Arg0));
    }
};

template <typename T0, typename T1>
class CUIPanelEvent2 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    CUIPanelEvent2(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); }
    virtual ~CUIPanelEvent2() override { CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1); }
    virtual IUIEvent* Clone() const override {
        return new CUIPanelEvent2<T0, T1>(GetEventType(), GetTargetPanelPtr().Get(),
                                          CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<IUIPanel>&, T0, T1)> fn(del);
        return fn(GetTargetPanelPtr(), CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1));
    }
};

template <typename T0, typename T1, typename T2>
class CUIPanelEvent3 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    CUIPanelEvent3(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); UIEventArgSet(m_Arg2, a2); }
    virtual ~CUIPanelEvent3() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1); CUIEventArgTraits<T2>::Clear(m_Arg2);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIPanelEvent3<T0, T1, T2>(GetEventType(), GetTargetPanelPtr().Get(),
                                              CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                              CUIEventArgTraits<T2>::ToArg(m_Arg2));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<IUIPanel>&, T0, T1, T2)> fn(del);
        return fn(GetTargetPanelPtr(), CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2));
    }
};

template <typename T0, typename T1, typename T2, typename T3>
class CUIPanelEvent4 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    typename CUIEventArgTraits<T3>::StorageType m_Arg3;
    CUIPanelEvent4(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); UIEventArgSet(m_Arg2, a2); UIEventArgSet(m_Arg3, a3); }
    virtual ~CUIPanelEvent4() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2); CUIEventArgTraits<T3>::Clear(m_Arg3);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIPanelEvent4<T0, T1, T2, T3>(GetEventType(), GetTargetPanelPtr().Get(),
                                                  CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                                  CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<IUIPanel>&, T0, T1, T2, T3)> fn(del);
        return fn(GetTargetPanelPtr(), CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3));
    }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4>
class CUIPanelEvent5 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    typename CUIEventArgTraits<T3>::StorageType m_Arg3;
    typename CUIEventArgTraits<T4>::StorageType m_Arg4;
    CUIPanelEvent5(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4)
        : CUIEventBase(eventType, pTarget) { UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); UIEventArgSet(m_Arg2, a2); UIEventArgSet(m_Arg3, a3); UIEventArgSet(m_Arg4, a4); }
    virtual ~CUIPanelEvent5() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2); CUIEventArgTraits<T3>::Clear(m_Arg3);
        CUIEventArgTraits<T4>::Clear(m_Arg4);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIPanelEvent5<T0, T1, T2, T3, T4>(GetEventType(), GetTargetPanelPtr().Get(),
                                                      CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                                      CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3),
                                                      CUIEventArgTraits<T4>::ToArg(m_Arg4));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<IUIPanel>&, T0, T1, T2, T3, T4)> fn(del);
        return fn(GetTargetPanelPtr(), CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3),
                  CUIEventArgTraits<T4>::ToArg(m_Arg4));
    }
};

} // namespace panorama
