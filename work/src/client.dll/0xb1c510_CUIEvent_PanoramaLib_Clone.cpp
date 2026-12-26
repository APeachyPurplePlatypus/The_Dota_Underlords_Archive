// src: RTTI (.?AV?$CUIPanelEvent1@W4EPanelEventSource_t@panorama@@@panorama@@ [client.dll:0xb003a0, 256 B coalesced],
//            .?AV?$CUIEvent1@PEAVIVideoPlayer@@@panorama@@ [client.dll:0xb1c850, 255 B coalesced],
//            .?AV?$CUIEvent2@V?$CPanelPtr@VIUIPanel@panorama@@@panorama@@PEBD@panorama@@ [client.dll:0xaf64e0, 288 B coalesced])
// Reconstructed Panorama UI event Clone() templates for panorama.lib-linked events (40 B parent + CHAININFO chunks).
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stddef.h>
#include <stdint.h>

extern void* operator new(size_t nSize);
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

class IUIEvent {
public:
    virtual ~IUIEvent() {}
    virtual const CPanelPtr<CPanel2D>& GetTargetPanelPtr() const = 0;
    virtual void f2() = 0;
    virtual CUIEventType GetEventType() const = 0;
    virtual IUIEvent* Clone() const = 0;
};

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

template <typename T0>
class CUIEventLib1 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    CUIEventLib1(CUIEventType t, const CPanel2D* p, T0 a0)
        : CUIEventBase(t, p), m_Arg0(CUIEventArgTraits<T0>::ToInit(a0)) {}
    virtual ~CUIEventLib1() override { CUIEventArgTraits<T0>::Clear(m_Arg0); }
    virtual IUIEvent* Clone() const override {
        return new CUIEventLib1<T0>(GetEventType(), GetTargetPanelPtr().Get(), CUIEventArgTraits<T0>::ToArg(m_Arg0));
    }
};

template <typename T0, typename T1>
class CUIEventLib2 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    CUIEventLib2(CUIEventType t, const CPanel2D* p, T0 a0, T1 a1)
        : CUIEventBase(t, p)
        , m_Arg0(CUIEventArgTraits<T0>::ToInit(a0))
        , m_Arg1(CUIEventArgTraits<T1>::ToInit(a1)) {}
    virtual ~CUIEventLib2() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEventLib2<T0, T1>(GetEventType(), GetTargetPanelPtr().Get(),
                                        CUIEventArgTraits<T0>::ToArg(m_Arg0),
                                        CUIEventArgTraits<T1>::ToArg(m_Arg1));
    }
};

template <typename T0, typename T1, typename T2>
class CUIEventLib3 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    CUIEventLib3(CUIEventType t, const CPanel2D* p, T0 a0, T1 a1, T2 a2)
        : CUIEventBase(t, p)
        , m_Arg0(CUIEventArgTraits<T0>::ToInit(a0))
        , m_Arg1(CUIEventArgTraits<T1>::ToInit(a1))
        , m_Arg2(CUIEventArgTraits<T2>::ToInit(a2)) {}
    virtual ~CUIEventLib3() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEventLib3<T0, T1, T2>(GetEventType(), GetTargetPanelPtr().Get(),
                                            CUIEventArgTraits<T0>::ToArg(m_Arg0),
                                            CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                            CUIEventArgTraits<T2>::ToArg(m_Arg2));
    }
};

template <typename T0, typename T1, typename T2, typename T3>
class CUIEventLib4 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    typename CUIEventArgTraits<T3>::StorageType m_Arg3;
    CUIEventLib4(CUIEventType t, const CPanel2D* p, T0 a0, T1 a1, T2 a2, T3 a3)
        : CUIEventBase(t, p)
        , m_Arg0(CUIEventArgTraits<T0>::ToInit(a0))
        , m_Arg1(CUIEventArgTraits<T1>::ToInit(a1))
        , m_Arg2(CUIEventArgTraits<T2>::ToInit(a2))
        , m_Arg3(CUIEventArgTraits<T3>::ToInit(a3)) {}
    virtual ~CUIEventLib4() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2);
        CUIEventArgTraits<T3>::Clear(m_Arg3);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEventLib4<T0, T1, T2, T3>(GetEventType(), GetTargetPanelPtr().Get(),
                                                CUIEventArgTraits<T0>::ToArg(m_Arg0),
                                                CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                                CUIEventArgTraits<T2>::ToArg(m_Arg2),
                                                CUIEventArgTraits<T3>::ToArg(m_Arg3));
    }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4>
class CUIEventLib5 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    typename CUIEventArgTraits<T3>::StorageType m_Arg3;
    typename CUIEventArgTraits<T4>::StorageType m_Arg4;
    CUIEventLib5(CUIEventType t, const CPanel2D* p, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4)
        : CUIEventBase(t, p)
        , m_Arg0(CUIEventArgTraits<T0>::ToInit(a0))
        , m_Arg1(CUIEventArgTraits<T1>::ToInit(a1))
        , m_Arg2(CUIEventArgTraits<T2>::ToInit(a2))
        , m_Arg3(CUIEventArgTraits<T3>::ToInit(a3))
        , m_Arg4(CUIEventArgTraits<T4>::ToInit(a4)) {}
    virtual ~CUIEventLib5() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0);
        CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2);
        CUIEventArgTraits<T3>::Clear(m_Arg3);
        CUIEventArgTraits<T4>::Clear(m_Arg4);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEventLib5<T0, T1, T2, T3, T4>(GetEventType(), GetTargetPanelPtr().Get(),
                                                    CUIEventArgTraits<T0>::ToArg(m_Arg0),
                                                    CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                                    CUIEventArgTraits<T2>::ToArg(m_Arg2),
                                                    CUIEventArgTraits<T3>::ToArg(m_Arg3),
                                                    CUIEventArgTraits<T4>::ToArg(m_Arg4));
    }
};

template class CUIEventLib1<int32_t>;
template class CUIEventLib1<uint64_t>;
template class CUIEventLib1<bool>;
template class CUIEventLib1<float>;
template class CUIEventLib1<void*>;
template class CUIEventLib1<const char*>;
template class CUIEventLib1<CPanelPtr<CPanel2D>>;

template class CUIEventLib2<int32_t, int32_t>;
template class CUIEventLib2<bool, bool>;
template class CUIEventLib2<bool, int32_t>;
template class CUIEventLib2<int32_t, bool>;
template class CUIEventLib2<float, void*>;
template class CUIEventLib2<float, float>;
template class CUIEventLib2<void*, void*>;
template class CUIEventLib2<bool, CPanelPtr<CPanel2D>>;
template class CUIEventLib2<CPanelPtr<CPanel2D>, const char*>;
template class CUIEventLib2<const char*, float>;
template class CUIEventLib2<const char*, bool>;
template class CUIEventLib2<bool, const char*>;
template class CUIEventLib2<const char*, void*>;
template class CUIEventLib2<const char*, const char*>;

template class CUIEventLib3<int32_t, int32_t, int32_t>;
template class CUIEventLib3<float, float, void*>;
template class CUIEventLib3<int32_t, int32_t, bool>;
template class CUIEventLib3<const char*, float, float>;
template class CUIEventLib3<const char*, const char*, bool>;

template class CUIEventLib4<int32_t, int32_t, int32_t, int32_t>;
template class CUIEventLib4<int32_t, int32_t, float, float>;
template class CUIEventLib4<int32_t, void*, uint32_t, uint32_t>;
template class CUIEventLib4<const char*, int32_t, int32_t, int32_t>;

template class CUIEventLib5<const char*, bool, bool, bool, const char*>;

} // namespace panorama
