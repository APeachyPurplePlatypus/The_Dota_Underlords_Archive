// src: RTTI (16 shipped Panorama IUIEvent / CUIEvent* / CUIPanelEvent* scalar deleting dtors in client.dll);
//      disasm client.dll:0x090c20 (43 B exact-refs), 0x0c3320 (76 B), 0x121550 (76 B), 0x18bdb0 (85 B).
// Canonical recipe: 14.29.30037 --profile valve (/Iwork/include; 0 /d2; read-only panorama_event.h).
// Note: 39 Clone() heads (121 rows) held cleanly pending coordinated 1-line panorama_event.h:77 fix
//       (splitting `if (m_Handle == g_InvalidPanelHandle || !g_pUIEngine)` into two `if`s removes +1B REX).

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
void operator delete(void* pMem, size_t nSize) noexcept;
#include "source2/panorama_event.h"

enum GenericPopupResult_t : int;

// Matches tier1_rbtree_newnode_instances.cpp identically (0 ODR)
class PlayerSlot_t {
public:
    PlayerSlot_t() : m_nSlot(0) {}
    uint8_t m_nSlot;
};

namespace panorama {

class IUIPanel;

// IUIEvent* / const char* argument storage (CUIEventEventArg, CUIEventStringArg): panorama_event.h.

template <typename T0, typename T1, typename T2, typename T3>
class CUIEvent4 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    typename CUIEventArgTraits<T3>::StorageType m_Arg3;
    CUIEvent4(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3)
        : CUIEventBase(eventType, pTarget)
        , m_Arg0(CUIEventArgTraits<T0>::ToInit(a0)), m_Arg1(CUIEventArgTraits<T1>::ToInit(a1))
        , m_Arg2(CUIEventArgTraits<T2>::ToInit(a2)), m_Arg3(CUIEventArgTraits<T3>::ToInit(a3)) {}
    virtual ~CUIEvent4() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1);
        CUIEventArgTraits<T2>::Clear(m_Arg2); CUIEventArgTraits<T3>::Clear(m_Arg3);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent4<T0, T1, T2, T3>(GetEventType(), GetTargetPanelPtr().Get(),
                                             CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                             CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2, T3)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3));
    }
};

template class CUIEvent1<const char*>; // src: RTTI (client.dll:0x0c3320)
template class CUIPanelEvent1<IUIEvent*>; // src: RTTI (client.dll:0x121550)
template class CUIEvent3<const char*, const char*, bool>; // src: RTTI (client.dll:0x18bdb0)
template class CUIEvent2<const char*, const char*>; // src: RTTI (client.dll:0x18c270)
template class CUIEvent2<const char*, float>; // src: RTTI (client.dll:0x18be10)
template class CUIPanelEvent2<const char*, PlayerSlot_t>; // src: RTTI (client.dll:0x18bf20)
template class CUIEvent2<const char*, PlayerSlot_t>; // src: RTTI (client.dll:0x1ca080)
template class CUIEvent4<const char*, int32_t, CPanelPtr<CPanel2D>, int32_t>; // src: RTTI (client.dll:0x1fe4b0)
template class CUIPanelEvent2<GenericPopupResult_t, const char*>; // src: RTTI (client.dll:0x9482d0)
template class CUIPanelEvent3<float, float, IUIEvent*>; // src: RTTI (client.dll:0x9481c0)
template class CUIEvent2<CPanelPtr<IUIPanel>, const char*>; // src: RTTI (client.dll:0xaf6020)
template class CUIEvent4<const char*, int32_t, int32_t, int32_t>; // src: RTTI (client.dll:0xb014d0)
template class CUIPanelEvent2<const char*, IUIEvent*>; // src: RTTI (client.dll:0xb1d0e0)
template class CUIEvent2<float, IUIEvent*>; // src: RTTI (client.dll:0xb1d3f0)
template class CUIPanelEvent2<const char*, bool*>; // src: RTTI (client.dll:0xb7c480)

} // namespace panorama
