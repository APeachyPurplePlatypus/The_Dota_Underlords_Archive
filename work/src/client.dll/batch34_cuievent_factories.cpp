// src: client.dll batch 34 (gem-w4 r20) - CUIEvent4/5/6 factories (0x077410 template)
//   0x133830: CUIEvent6<uint32_t, PlayerSlot_t, uint32_t, uint32_t, uint32_t, bool> factory (288 B)
//   0x134480: CUIEvent4<uint32_t, PlayerSlot_t, PlayerSlot_t, uint32_t> factory (273 B)
//   0x134a80: CUIEvent5<uint32_t, PlayerSlot_t, uint32_t, PlayerSlot_t, bool> factory (282 B)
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

class PlayerSlot_t {
public:
    uint8_t m_Value;
    PlayerSlot_t() : m_Value(0) {}
    PlayerSlot_t(uint8_t v) : m_Value(v) {}
};
static_assert(sizeof(PlayerSlot_t) == 1, "PlayerSlot_t size mismatch");

extern CUIEventType g_EventType_10a8c78; // src: client.dll:0x10a8c78
extern CUIEventType g_EventType_10a8c8c; // src: client.dll:0x10a8c8c
extern CUIEventType g_EventType_10a8c98; // src: client.dll:0x10a8c98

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

template <typename T0, typename T1, typename T2, typename T3>
class CUIEvent4 : public CUIEventBase {
public:
    T0 m_Arg0;
    T1 m_Arg1;
    T2 m_Arg2;
    T3 m_Arg3;

    CUIEvent4(const CUIEventType& eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3)
        : CUIEventBase(eventType, pTarget), m_Arg0(a0), m_Arg1(a1), m_Arg2(a2), m_Arg3(a3) {}

    virtual ~CUIEvent4() override {}
    virtual IUIEvent* Clone() const override {
        return new CUIEvent4<T0, T1, T2, T3>(GetEventType(), GetTargetPanelPtr().Get(), m_Arg0, m_Arg1, m_Arg2, m_Arg3);
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2, T3)> fn(del);
        return fn(m_Arg0, m_Arg1, m_Arg2, m_Arg3);
    }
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
        : CUIEventBase(eventType, pTarget), m_Arg0(a0), m_Arg1(a1), m_Arg2(a2), m_Arg3(a3), m_Arg4(a4) {}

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

template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
class CUIEvent6 : public CUIEventBase {
public:
    T0 m_Arg0;
    T1 m_Arg1;
    T2 m_Arg2;
    T3 m_Arg3;
    T4 m_Arg4;
    T5 m_Arg5;

    CUIEvent6(const CUIEventType& eventType, const IUIPanel* pTarget, T0 a0, T1 a1, T2 a2, T3 a3, T4 a4, T5 a5)
        : CUIEventBase(eventType, pTarget), m_Arg0(a0), m_Arg1(a1), m_Arg2(a2), m_Arg3(a3), m_Arg4(a4), m_Arg5(a5) {}

    virtual ~CUIEvent6() override {}
    virtual IUIEvent* Clone() const override {
        return new CUIEvent6<T0, T1, T2, T3, T4, T5>(GetEventType(), GetTargetPanelPtr().Get(),
                                                     m_Arg0, m_Arg1, m_Arg2, m_Arg3, m_Arg4, m_Arg5);
    }
    virtual bool Dispatch(const CUtlAbstractDelegate& del) const override {
        CUtlDelegate<bool(T0, T1, T2, T3, T4, T5)> fn(del);
        return fn(m_Arg0, m_Arg1, m_Arg2, m_Arg3, m_Arg4, m_Arg5);
    }
};

// src: guess - factory constructing CUIEvent6<uint32_t, PlayerSlot_t, uint32_t, uint32_t, uint32_t, bool> (client.dll:0x133830)
IUIEvent* CreateUIEvent6_133830(CPanel2D* pPanel, uint32_t a0, PlayerSlot_t a1, uint32_t a2, uint32_t a3, uint32_t a4, bool a5) {
    return new CUIEvent6<uint32_t, PlayerSlot_t, uint32_t, uint32_t, uint32_t, bool>(
        g_EventType_10a8c78, pPanel ? pPanel->GetIUIPanel() : nullptr, a0, a1, a2, a3, a4, a5);
}

// src: guess - factory constructing CUIEvent4<uint32_t, PlayerSlot_t, PlayerSlot_t, uint32_t> (client.dll:0x134480)
IUIEvent* CreateUIEvent4_134480(CPanel2D* pPanel, uint32_t a0, PlayerSlot_t a1, PlayerSlot_t a2, uint32_t a3) {
    return new CUIEvent4<uint32_t, PlayerSlot_t, PlayerSlot_t, uint32_t>(
        g_EventType_10a8c8c, pPanel ? pPanel->GetIUIPanel() : nullptr, a0, a1, a2, a3);
}

// src: guess - factory constructing CUIEvent5<uint32_t, PlayerSlot_t, uint32_t, PlayerSlot_t, bool> (client.dll:0x134a80)
IUIEvent* CreateUIEvent5_134a80(CPanel2D* pPanel, uint32_t a0, PlayerSlot_t a1, uint32_t a2, PlayerSlot_t a3, bool a4) {
    return new CUIEvent5<uint32_t, PlayerSlot_t, uint32_t, PlayerSlot_t, bool>(
        g_EventType_10a8c98, pPanel ? pPanel->GetIUIPanel() : nullptr, a0, a1, a2, a3, a4);
}

} // namespace panorama
