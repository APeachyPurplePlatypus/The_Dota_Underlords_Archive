// src: client.dll batch 34 (gem-w4 r20) - CUIEvent3 DACLaunchPuzzle factory
//   0x147d90: CUIEvent3<DACPuzzleID_t, bool, EDACLastGameLaunchOrigin> factory (265 B)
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

class DACPuzzleID_t {
public:
    uint32_t m_Value;
    DACPuzzleID_t() : m_Value(0) {}
    DACPuzzleID_t(uint32_t v) : m_Value(v) {}
};
static_assert(sizeof(DACPuzzleID_t) == 4, "DACPuzzleID_t size mismatch");

enum EDACLastGameLaunchOrigin : int32_t {
    k_EDACLastGameLaunchOrigin_None = 0,
};

extern CUIEventType g_EventType_10a8eb0; // src: client.dll:0x10a8eb0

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

template <typename T0, typename T1, typename T2>
class CUIEvent3 : public CUIEventBase {
public:
    T0 m_Arg0;
    T1 m_Arg1;
    T2 m_Arg2;

    CUIEvent3(const CUIEventType& eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2)
        : CUIEventBase(eventType, pTarget) {
        m_Arg1 = a1;
        m_Arg0 = a0;
        m_Arg2 = a2;
    }

    virtual ~CUIEvent3() override {}
    virtual IUIEvent* Clone() const override {
        return new CUIEvent3<T0, T1, T2>(GetEventType(), GetTargetPanelPtr().Get(), m_Arg0, m_Arg1, m_Arg2);
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2)> fn(del);
        return fn(m_Arg0, m_Arg1, m_Arg2);
    }
};

// src: guess - factory constructing CUIEvent3<DACPuzzleID_t, bool, EDACLastGameLaunchOrigin> (client.dll:0x147d90)
IUIEvent* CreateUIEvent3_147d90(CPanel2D* pPanel, DACPuzzleID_t a0, bool a1, EDACLastGameLaunchOrigin a2) {
    return new CUIEvent3<DACPuzzleID_t, bool, EDACLastGameLaunchOrigin>(
        g_EventType_10a8eb0, pPanel ? pPanel->GetIUIPanel() : nullptr, a0, a1, a2);
}

} // namespace panorama
