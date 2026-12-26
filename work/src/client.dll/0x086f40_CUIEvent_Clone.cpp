// src: RTTI (.?AV?$CUIEvent2@HH@panorama@@, .?AV?$CUIPanelEvent1@H@panorama@@, .?AV?$CUIEvent1@PEBD@panorama@@, .?AV?$CUIEvent2@IV?$CPanelPtr@VCPanel2D@panorama@@@panorama@@@panorama@@)
// Reconstructed Panorama UI event Clone(), Dispatch(), and scalar deleting destructor templates
// (client.dll inline g_pMemAlloc operator new linkage).
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stddef.h>
#include <stdint.h>

struct IMemAlloc {
    virtual void v0();
    virtual void* Alloc(size_t nSize);
};

extern "C" __declspec(dllimport) extern IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

inline void* operator new(size_t nSize) {
    return g_pMemAlloc->Alloc(nSize);
}

extern void operator delete(void* pMem, size_t nSize) noexcept;

struct CUtlString {
    char* m_pString;
    CUtlString(const char* const& rhs); // src: client.dll:0xaf4d50
    void Purge();                       // src: client.dll:0xaf4d00
};

#pragma pack(push, 4)
struct CPanelHandle {
    uint32_t m_nIndex;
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
};
#pragma pack(pop)

extern CPanelHandle g_InvalidPanelHandle; // src: client.dll:0x1052a50

inline CPanelHandle::CPanelHandle()
    : m_nIndex(g_InvalidPanelHandle.m_nIndex)
    , m_nSerial(g_InvalidPanelHandle.m_nSerial)
{}

struct CUIEventType {
    uint16_t m_nValue;
    CUIEventType() : m_nValue(0xFFFF) {}
};

namespace panorama {

class CPanel2D;

struct IUIEngine {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33();
    virtual CPanelHandle GetPanelHandle(const CPanel2D* pPanel);      // slot 34 (+0x110)
    virtual CPanel2D* GetPanelFromHandle(const CPanelHandle& hPanel); // slot 35 (+0x118)
};

} // namespace panorama

extern panorama::IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

namespace panorama {

template <typename T>
class CPanelPtr {
public:
    mutable CPanelHandle m_Handle;

    CPanelPtr() : m_Handle(g_InvalidPanelHandle) {}
    CPanelPtr(const CPanelPtr& rhs) : m_Handle(rhs.m_Handle) {}

    CPanel2D* Get() const {
        if (m_Handle == g_InvalidPanelHandle) {
            return nullptr;
        }
        if (!g_pUIEngine) {
            return nullptr;
        }
        CPanel2D* pPanel = g_pUIEngine->GetPanelFromHandle(m_Handle);
        if (!pPanel) {
            m_Handle = g_InvalidPanelHandle;
            return nullptr;
        }
        return pPanel;
    }
};

struct CUtlAbstractDelegate {
    void* m_pObject;
    void* m_pfnMethod;
};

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

template <typename T>
struct CUIEventArgTraits {
    using StorageType = T;
    static T ToArg(const T& v) { return v; }
    static T ToInit(T v) { return v; }
    static void Clear(T&) {}
};

template <>
struct CUIEventArgTraits<const char*> {
    using StorageType = CUtlString;
    static const char* ToArg(const CUtlString& s) { return s.m_pString; }
    static const char* const& ToInit(const char* const& s) { return s; }
    static void Clear(CUtlString& s) { s.Purge(); }
};

// src: RTTI .?AVIUIEvent@panorama@@
class IUIEvent {
public:
    virtual ~IUIEvent() {}
    virtual const CPanelPtr<CPanel2D>& GetTargetPanelPtr() const = 0; // slot 1 (+0x08)
    virtual void f2() = 0;                                            // slot 2 (+0x10)
    virtual CUIEventType GetEventType() const = 0;                    // slot 3 (+0x18)
    virtual IUIEvent* Clone() const = 0;                              // slot 4 (+0x20)
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const = 0; // slot 5 (+0x28)
};

// src: RTTI .?AVCUIEventBase@panorama@@
class CUIEventBase : public IUIEvent {
public:
    CUIEventType m_EventType;
    CPanelPtr<CPanel2D> m_TargetPanel;

    CUIEventBase(CUIEventType eventType, const CPanel2D* pTarget) {
        m_EventType = eventType;
        if (pTarget) {
            m_TargetPanel.m_Handle = g_pUIEngine->GetPanelHandle(pTarget);
        } else {
            m_TargetPanel.m_Handle = g_InvalidPanelHandle;
        }
    }

    virtual ~CUIEventBase() override {}
    virtual const CPanelPtr<CPanel2D>& GetTargetPanelPtr() const override;
    virtual void f2() override;
    virtual CUIEventType GetEventType() const override;
};

// src: RTTI .?AVCUIPanelEvent0@panorama@@
class CUIPanelEvent0 : public CUIEventBase {
public:
    CUIPanelEvent0(CUIEventType eventType, const CPanel2D* pTarget)
        : CUIEventBase(eventType, pTarget)
    {}

    virtual ~CUIPanelEvent0() override;
    virtual IUIEvent* Clone() const override;
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override;
};

CUIPanelEvent0::~CUIPanelEvent0() {}
IUIEvent* CUIPanelEvent0::Clone() const {
    return new CUIPanelEvent0(GetEventType(), GetTargetPanelPtr().Get());
}
bool CUIPanelEvent0::Dispatch(const CUtlAbstractDelegate& del) const {
    CUtlDelegate<bool(const CPanelPtr<CPanel2D>&)> fn(del);
    return fn(GetTargetPanelPtr());
}

template <typename T0>
class CUIPanelEvent1 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;

    CUIPanelEvent1(CUIEventType eventType, const CPanel2D* pTarget, T0 a0)
        : CUIEventBase(eventType, pTarget), m_Arg0(CUIEventArgTraits<T0>::ToInit(a0)) {}
    virtual ~CUIPanelEvent1() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIPanelEvent1<T0>(GetEventType(), GetTargetPanelPtr().Get(), CUIEventArgTraits<T0>::ToArg(m_Arg0));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<CPanel2D>&, T0)> fn(del);
        return fn(GetTargetPanelPtr(), CUIEventArgTraits<T0>::ToArg(m_Arg0));
    }
};

template <typename T0, typename T1>
class CUIPanelEvent2 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;

    CUIPanelEvent2(CUIEventType eventType, const CPanel2D* pTarget, T0 a0, T1 a1)
        : CUIEventBase(eventType, pTarget)
        , m_Arg0(CUIEventArgTraits<T0>::ToInit(a0))
        , m_Arg1(CUIEventArgTraits<T1>::ToInit(a1)) {}
    virtual ~CUIPanelEvent2() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIPanelEvent2<T0, T1>(GetEventType(), GetTargetPanelPtr().Get(),
                                          CUIEventArgTraits<T0>::ToArg(m_Arg0),
                                          CUIEventArgTraits<T1>::ToArg(m_Arg1));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<CPanel2D>&, T0, T1)> fn(del);
        return fn(GetTargetPanelPtr(), CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1));
    }
};

template <typename T0, typename T1, typename T2>
class CUIPanelEvent3 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;

    CUIPanelEvent3(CUIEventType eventType, const CPanel2D* pTarget, T0 a0, T1 a1, T2 a2)
        : CUIEventBase(eventType, pTarget)
        , m_Arg0(CUIEventArgTraits<T0>::ToInit(a0))
        , m_Arg1(CUIEventArgTraits<T1>::ToInit(a1))
        , m_Arg2(CUIEventArgTraits<T2>::ToInit(a2)) {}
    virtual ~CUIPanelEvent3() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIPanelEvent3<T0, T1, T2>(GetEventType(), GetTargetPanelPtr().Get(),
                                              CUIEventArgTraits<T0>::ToArg(m_Arg0),
                                              CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                              CUIEventArgTraits<T2>::ToArg(m_Arg2));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<CPanel2D>&, T0, T1, T2)> fn(del);
        return fn(GetTargetPanelPtr(),
                  CUIEventArgTraits<T0>::ToArg(m_Arg0),
                  CUIEventArgTraits<T1>::ToArg(m_Arg1),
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

    CUIPanelEvent4(CUIEventType eventType, const CPanel2D* pTarget, T0 a0, T1 a1, T2 a2, T3 a3)
        : CUIEventBase(eventType, pTarget)
        , m_Arg0(CUIEventArgTraits<T0>::ToInit(a0))
        , m_Arg1(CUIEventArgTraits<T1>::ToInit(a1))
        , m_Arg2(CUIEventArgTraits<T2>::ToInit(a2))
        , m_Arg3(CUIEventArgTraits<T3>::ToInit(a3)) {}
    virtual ~CUIPanelEvent4() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2);
        CUIEventArgTraits<T3>::Clear(m_Arg3);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIPanelEvent4<T0, T1, T2, T3>(GetEventType(), GetTargetPanelPtr().Get(),
                                                  CUIEventArgTraits<T0>::ToArg(m_Arg0),
                                                  CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                                  CUIEventArgTraits<T2>::ToArg(m_Arg2),
                                                  CUIEventArgTraits<T3>::ToArg(m_Arg3));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<CPanel2D>&, T0, T1, T2, T3)> fn(del);
        return fn(GetTargetPanelPtr(),
                  CUIEventArgTraits<T0>::ToArg(m_Arg0),
                  CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2),
                  CUIEventArgTraits<T3>::ToArg(m_Arg3));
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

    CUIPanelEvent5(CUIEventType eventType, const CPanel2D* pTarget, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4)
        : CUIEventBase(eventType, pTarget)
        , m_Arg0(CUIEventArgTraits<T0>::ToInit(a0))
        , m_Arg1(CUIEventArgTraits<T1>::ToInit(a1))
        , m_Arg2(CUIEventArgTraits<T2>::ToInit(a2))
        , m_Arg3(CUIEventArgTraits<T3>::ToInit(a3))
        , m_Arg4(CUIEventArgTraits<T4>::ToInit(a4)) {}
    virtual ~CUIPanelEvent5() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2);
        CUIEventArgTraits<T3>::Clear(m_Arg3);
        CUIEventArgTraits<T4>::Clear(m_Arg4);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIPanelEvent5<T0, T1, T2, T3, T4>(GetEventType(), GetTargetPanelPtr().Get(),
                                                      CUIEventArgTraits<T0>::ToArg(m_Arg0),
                                                      CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                                      CUIEventArgTraits<T2>::ToArg(m_Arg2),
                                                      CUIEventArgTraits<T3>::ToArg(m_Arg3),
                                                      CUIEventArgTraits<T4>::ToArg(m_Arg4));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(const CPanelPtr<CPanel2D>&, T0, T1, T2, T3, T4)> fn(del);
        return fn(GetTargetPanelPtr(),
                  CUIEventArgTraits<T0>::ToArg(m_Arg0),
                  CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2),
                  CUIEventArgTraits<T3>::ToArg(m_Arg3),
                  CUIEventArgTraits<T4>::ToArg(m_Arg4));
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

    CUIEvent6(CUIEventType eventType, const CPanel2D* pTarget, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4, T5 a5)
        : CUIEventBase(eventType, pTarget)
        , m_Arg0(CUIEventArgTraits<T0>::ToInit(a0))
        , m_Arg1(CUIEventArgTraits<T1>::ToInit(a1))
        , m_Arg2(CUIEventArgTraits<T2>::ToInit(a2))
        , m_Arg3(CUIEventArgTraits<T3>::ToInit(a3))
        , m_Arg4(CUIEventArgTraits<T4>::ToInit(a4))
        , m_Arg5(CUIEventArgTraits<T5>::ToInit(a5)) {}
    virtual ~CUIEvent6() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2);
        CUIEventArgTraits<T3>::Clear(m_Arg3);
        CUIEventArgTraits<T4>::Clear(m_Arg4);
        CUIEventArgTraits<T5>::Clear(m_Arg5);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent6<T0, T1, T2, T3, T4, T5>(GetEventType(), GetTargetPanelPtr().Get(),
                                                     CUIEventArgTraits<T0>::ToArg(m_Arg0),
                                                     CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                                     CUIEventArgTraits<T2>::ToArg(m_Arg2),
                                                     CUIEventArgTraits<T3>::ToArg(m_Arg3),
                                                     CUIEventArgTraits<T4>::ToArg(m_Arg4),
                                                     CUIEventArgTraits<T5>::ToArg(m_Arg5));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2, T3, T4, T5)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0),
                  CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2),
                  CUIEventArgTraits<T3>::ToArg(m_Arg3),
                  CUIEventArgTraits<T4>::ToArg(m_Arg4),
                  CUIEventArgTraits<T5>::ToArg(m_Arg5));
    }
};

// Explicit instantiations across client.dll Panorama UI event signatures
template class CUIPanelEvent1<int32_t>;
template class CUIPanelEvent1<uint64_t>;
template class CUIPanelEvent1<uint16_t>;
template class CUIPanelEvent1<uint8_t>;
template class CUIPanelEvent1<bool>;
template class CUIPanelEvent1<float>;
template class CUIPanelEvent1<const char*>;
template class CUIPanelEvent1<CPanelPtr<CPanel2D>>;

template class CUIPanelEvent2<int32_t, int32_t>;
template class CUIPanelEvent2<uint16_t, uint16_t>;
template class CUIPanelEvent2<uint8_t, uint8_t>;
template class CUIPanelEvent2<bool, bool>;
template class CUIPanelEvent2<bool, int32_t>;
template class CUIPanelEvent2<int32_t, bool>;
template class CUIPanelEvent2<int32_t, uint8_t>;
template class CUIPanelEvent2<int32_t, uint64_t>;
template class CUIPanelEvent2<uint64_t, int32_t>;
template class CUIPanelEvent2<uint64_t, uint64_t>;
template class CUIPanelEvent2<void*, void*>;
template class CUIPanelEvent2<const char*, float>;
template class CUIPanelEvent2<const char*, bool>;
template class CUIPanelEvent2<bool, const char*>;
template class CUIPanelEvent2<const char*, int32_t>;
template class CUIPanelEvent2<int32_t, const char*>;
template class CUIPanelEvent2<const char*, uint8_t>;
template class CUIPanelEvent2<const char*, const char*>;
template class CUIPanelEvent2<const char*, void*>;
template class CUIPanelEvent2<float, void*>;
template class CUIPanelEvent2<float, float>;
template class CUIPanelEvent2<uint32_t, CPanelPtr<CPanel2D>>;
template class CUIPanelEvent2<bool, CPanelPtr<CPanel2D>>;
template class CUIPanelEvent2<CPanelPtr<CPanel2D>, const char*>;
template class CUIPanelEvent2<uint16_t, bool>;
template class CUIPanelEvent2<uint8_t, int32_t>;

template class CUIPanelEvent3<int32_t, int32_t, int32_t>;
template class CUIPanelEvent3<int32_t, int32_t, void*>;
template class CUIPanelEvent3<int32_t, int32_t, bool>;
template class CUIPanelEvent3<int32_t, uint8_t, bool>;
template class CUIPanelEvent3<uint64_t, uint32_t, uint32_t>;
template class CUIPanelEvent3<float, float, void*>;
template class CUIPanelEvent3<const char*, float, float>;
template class CUIPanelEvent3<const char*, const char*, bool>;
template class CUIPanelEvent3<const char*, const char*, const char*>;
template class CUIPanelEvent3<int32_t, bool, bool>;

template class CUIPanelEvent4<int32_t, int32_t, int32_t, int32_t>;
template class CUIPanelEvent4<int32_t, int32_t, float, float>;
template class CUIPanelEvent4<int32_t, void*, uint32_t, uint32_t>;
template class CUIPanelEvent4<int32_t, uint8_t, uint8_t, int32_t>;
template class CUIPanelEvent4<const char*, int32_t, int32_t, int32_t>;
template class CUIPanelEvent4<const char*, int32_t, CPanelPtr<CPanel2D>, int32_t>;
template class CUIPanelEvent4<const char*, const char*, const char*, const char*>;
template class CUIPanelEvent4<const char*, const char*, CPanelPtr<CPanel2D>, const char*>;

template class CUIPanelEvent5<uint32_t, CPanelPtr<CPanel2D>, float, float, float>;
template class CUIPanelEvent5<uint32_t, uint8_t, uint32_t, uint8_t, bool>;
template class CUIPanelEvent5<int32_t, int32_t, uint32_t, bool, int32_t>;
template class CUIPanelEvent5<const char*, bool, bool, bool, const char*>;

template class CUIEvent6<uint32_t, uint8_t, uint32_t, uint32_t, uint32_t, bool>;

} // namespace panorama
