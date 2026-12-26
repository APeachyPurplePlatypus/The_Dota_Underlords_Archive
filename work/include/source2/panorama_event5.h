#pragma once
// src: RTTI .?AV?$CUIEvent5@...@panorama@@ (client.dll, e.g. vtable 0xd12af0): the five-argument member of the family in
//      panorama_event.h.
#include "source2/panorama_event.h"

namespace panorama {

template <typename T0, typename T1, typename T2, typename T3, typename T4>
class CUIEvent5 : public CUIEventBase {
public:
    typename CUIEventArgTraits<T0>::StorageType m_Arg0;
    typename CUIEventArgTraits<T1>::StorageType m_Arg1;
    typename CUIEventArgTraits<T2>::StorageType m_Arg2;
    typename CUIEventArgTraits<T3>::StorageType m_Arg3;
    typename CUIEventArgTraits<T4>::StorageType m_Arg4;
    CUIEvent5(CUIEventType eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4)
        : CUIEventBase(eventType, pTarget)
    {
        UIEventArgSet(m_Arg0, a0); UIEventArgSet(m_Arg1, a1); UIEventArgSet(m_Arg2, a2);
        UIEventArgSet(m_Arg3, a3); UIEventArgSet(m_Arg4, a4);
    }
    virtual ~CUIEvent5() override {
        CUIEventArgTraits<T0>::Clear(m_Arg0); CUIEventArgTraits<T1>::Clear(m_Arg1); CUIEventArgTraits<T2>::Clear(m_Arg2);
        CUIEventArgTraits<T3>::Clear(m_Arg3); CUIEventArgTraits<T4>::Clear(m_Arg4);
    }
    virtual IUIEvent* Clone() const override {
        return new CUIEvent5<T0, T1, T2, T3, T4>(GetEventType(), GetTargetPanelPtr().Get(),
                                                 CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                                                 CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3),
                                                 CUIEventArgTraits<T4>::ToArg(m_Arg4));
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2, T3, T4)> fn(del);
        return fn(CUIEventArgTraits<T0>::ToArg(m_Arg0), CUIEventArgTraits<T1>::ToArg(m_Arg1),
                  CUIEventArgTraits<T2>::ToArg(m_Arg2), CUIEventArgTraits<T3>::ToArg(m_Arg3),
                  CUIEventArgTraits<T4>::ToArg(m_Arg4));
    }
};

} // namespace panorama
