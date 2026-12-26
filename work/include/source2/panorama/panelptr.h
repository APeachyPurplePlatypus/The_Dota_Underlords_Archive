#pragma once
// Canonical panorama::CPanelPtr<T>: a CPanelHandle resolved through IUIEngine::GetPanelPtr (slot 35).
// src: RTTI .?AV?$CPanelPtr@VIUIPanel@panorama@@@panorama@@ and .?AV?$CPanelPtr@VCPanel2D@panorama@@@panorama@@
//      (client.dll; both instantiations exist, e.g. CUIPanelEvent1<CPanelPtr<IUIPanel>>, CUIEvent1<CPanelPtr<CPanel2D>>).
// Get() shape (w252, work/notes/client.dll-panelptr-get-w252.md): early returns, slot 35 returns IUIPanel*, the client
// pointer (IUIPanel slot 7 ClientPtr) is taken last; CPanelPtr<IUIPanel> returns the IUIPanel* itself (the event
// Clone() rows, e.g. client 0x086f40 / 0x118750 / 0xb02870, pass the slot-35 result straight to slot 34).
// opus56d: separate bodies for a panel client (Get) and for the UI panel (Get of CPanelPtr<IUIPanel>, GetUIPanel).
// Owner: i10.

#include "iuiengine.h"
#include "iuipanel.h"

namespace panorama {

template <class T>
class CPanelPtr {
public:
    mutable CPanelHandle m_Handle;

    CPanelPtr() : m_Handle(g_InvalidPanelHandle) {}
    CPanelPtr(const CPanelPtr& rhs) : m_Handle(rhs.m_Handle) {}

    bool operator<(const CPanelPtr& rhs) const { return m_Handle < rhs.m_Handle; }

    // Assignment from a panel (public SDK CPanelPtr is assigned from a panel pointer): the panel's handle, or the
    // invalid handle for null.  p11: this is the form the event constructors use (CUIEventBase, panorama_event.h):
    // the one-argument plain-type event parsers (client.dll:0xb03000 ShowDebugDevInfo and six more in panorama.lib,
    // 0x14dff0 DACUpdateShopGold in the game range) keep the handle store before the derived vtable store only
    // when the if / else sits in a member function of the pointer.
    CPanelPtr& operator=(const T* pPanel) {
        if (pPanel)
            m_Handle = UIEngine()->GetPanelHandle(pPanel);
        else
            m_Handle = g_InvalidPanelHandle;
        return *this;
    }

    // Re-point the handle at a panel (p5; guess: name Set, the public SDK CPanelPtr is assigned from a panel pointer).
    // Shipped shapes: panorama::CRadioButton::SetSelected client 0xb01070 (client form: null test, engine read,
    // UIPanel(), GetPanelHandle) and the RadioSelected handler 0xb00d80 (UI-panel form).
    void Set(const IUIPanel* pPanel) {
        CPanelHandle hPanel;
        if (pPanel)
            hPanel = UIEngine()->GetPanelHandle(pPanel);
        m_Handle = hPanel;
    }
    // The form that returns its argument, for a pointer to a client class. src: client.dll:0xe86e0. guess: name
    T* Assign(T* pClient) {
        if (pClient)
            m_Handle = UIEngine()->GetPanelHandle(pClient->UIPanel());
        else
            m_Handle = g_InvalidPanelHandle;
        return pClient;
    }
    template <class TClient>
    void SetClient(TClient* pClient) {
        if (pClient)
            m_Handle = UIEngine()->GetPanelHandle(pClient->UIPanel());
        else
            m_Handle = g_InvalidPanelHandle;
    }

    // The panel of the handle, or null; a handle whose panel is gone is reset to the invalid handle.
    // src: client.dll:0xb9e9b0 (CGrid), 0xb8a2c0, 0xb8aaa0 (CDebugLayout): the engine is tested in memory and read again,
    // which needs the two early returns; the client pointer is taken in the branch of a live panel.
    T* Get() const {
        if (m_Handle == g_InvalidPanelHandle)
            return nullptr;
        if (!UIEngine())
            return nullptr;
        if (IUIPanel* pPanel = UIEngine()->GetPanelPtr(m_Handle))
            return static_cast<T*>(pPanel->ClientPtr());
        m_Handle = g_InvalidPanelHandle;
        return nullptr;
    }

    // guess: name. The UI panel of the handle, resolved in the same way.
    // src: client.dll:0xb05ba0 holds this shape (the compare, 0xb05c09..0xb05c51) and that of CPanelPtr<IUIPanel>::Get
    // (0xb05c67..0xb05ca0) side by side, so these are two inline functions; also 0xb88ff0.
    IUIPanel* GetUIPanel() const {
        if (m_Handle == g_InvalidPanelHandle)
            return nullptr;
        if (!UIEngine())
            return nullptr;
        if (IUIPanel* pPanel = UIEngine()->GetPanelPtr(m_Handle))
            return pPanel;
        m_Handle = g_InvalidPanelHandle;
        return nullptr;
    }
};

// A pointer to the UI panel itself needs no client.
template <>
inline IUIPanel* CPanelPtr<IUIPanel>::Get() const {
    if (m_Handle == g_InvalidPanelHandle || !UIEngine())
        return nullptr;
    IUIPanel* pPanel = UIEngine()->GetPanelPtr(m_Handle);
    if (!pPanel) {
        m_Handle = g_InvalidPanelHandle;
        return nullptr;
    }
    return pPanel;
}
static_assert(sizeof(CPanelPtr<IUIPanel>) == 0x08, "CPanelPtr size mismatch");

} // namespace panorama
