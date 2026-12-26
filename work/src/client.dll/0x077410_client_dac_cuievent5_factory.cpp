// src: client.dll batch 33 (gem-w4 r19)
//   0x077410: CUIEvent5<uint32_t, CPanelPtr<CPanel2D>, float, float, float> factory (292 B)
//   0x18a220: CUIEvent2<uint32_t, CUtlVector<SNotificationSubtype>>::Dispatch (356 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1_containers.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panelptr.h"

struct CUIEventType {
    uint16_t m_nValue;
    CUIEventType() : m_nValue(0xFFFF) {}
};
static_assert(sizeof(CUIEventType) == 0x02, "CUIEventType size mismatch");

extern CUIEventType g_EventType_10a8260; // src: client.dll:0x10a8260

namespace panorama {

class CPanel2D {
public:
    virtual IUIPanel* GetIUIPanel() const = 0;
};

class IUIEvent {
public:
    virtual ~IUIEvent() {}
    virtual const CPanelPtr<IUIPanel>& GetTargetPanelPtr() const = 0;
    virtual void GetEventDetails() = 0;
    virtual CUIEventType GetEventType() const = 0;
    virtual bool CanBubble() const = 0;
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const = 0;
    virtual IUIEvent* Clone() const = 0;
};

class CUIEventBase : public IUIEvent {
public:
    CUIEventType m_EventType;          // +0x08
    CPanelPtr<IUIPanel> m_TargetPanel; // +0x0c

    CUIEventBase(CUIEventType eventType, const IUIPanel* pTarget) {
        m_EventType = eventType;
        m_TargetPanel = pTarget;
    }

    virtual ~CUIEventBase() override {}
    virtual const CPanelPtr<IUIPanel>& GetTargetPanelPtr() const override { return m_TargetPanel; }
    virtual void GetEventDetails() override {}
    virtual CUIEventType GetEventType() const override { return m_EventType; }
    virtual bool CanBubble() const override { return false; }
};

template <typename T0, typename T1, typename T2, typename T3, typename T4>
class CUIEvent5 : public CUIEventBase {
public:
    T0 m_Arg0;
    T1 m_Arg1;
    T2 m_Arg2;
    T3 m_Arg3;
    T4 m_Arg4;

    CUIEvent5(const CUIEventType& eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4)
        : CUIEventBase(eventType, pTarget) {
        m_Arg0 = a0;
        m_Arg1 = a1;
        m_Arg2 = a2;
        m_Arg3 = a3;
        m_Arg4 = a4;
    }

    virtual ~CUIEvent5() override {}
    virtual IUIEvent* Clone() const override {
        return new CUIEvent5<T0, T1, T2, T3, T4>(GetEventType(), GetTargetPanelPtr().Get(),
                                                 m_Arg0, m_Arg1, m_Arg2, m_Arg3, m_Arg4);
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2, T3, T4)> fn(del);
        return fn(m_Arg0, m_Arg1, m_Arg2, m_Arg3, m_Arg4);
    }
};

// src: guess - factory constructing CUIEvent5<uint32_t, CPanelPtr<CPanel2D>, float, float, float> (client.dll:0x077410)
IUIEvent* CreateUIEvent5_Panel2D_FFF(CPanel2D* pPanel, uint32_t nArg0, const CPanelPtr<CPanel2D>& hArg1,
                                     float flArg2, float flArg3, float flArg4) {
    return new CUIEvent5<uint32_t, CPanelPtr<CPanel2D>, float, float, float>(
        g_EventType_10a8260, pPanel ? pPanel->GetIUIPanel() : nullptr,
        nArg0, hArg1, flArg2, flArg3, flArg4);
}

} // namespace panorama
