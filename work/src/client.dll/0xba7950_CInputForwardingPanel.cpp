// src: RTTI (.?AVCInputForwardingPanel@panorama@@ in client.dll, vtable 0xcda4f8; str "targetid" @ 0xcda770)
// Reconstructed Source 2 panorama::CInputForwardingPanel input-forwarding & property virtuals (15 RVAs):
//   OnKeyDown (0xba7b30, 152 B), OnKeyUp (0xba7c70, 152 B), OnKeyTyped (0xba7bd0, 152 B),
//   OnGamePadDown (0xba79f0, 152 B), OnGamePadUp (0xba7a90, 152 B), OnGamePadAnalog (0xba7950, 152 B),
//   OnMouseDown (0xba7db0, 152 B), OnMouseUp (0xba7ef0, 152 B), OnMouseDoubleClick (0xba7d10, 155 B),
//   OnMouseTripleClick (0xba7e50, 155 B), OnMouseWheel (0xba8040, 155 B), OnMouseMove (0xba7f90, 161 B),
//   OnMouseButtonEvent (0xba78a0, 162 B), BShouldTakeFocus (0xba80e0, 130 B), BSetProperty (0xba7600, 197 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

namespace panorama {

struct CPanoramaSymbol {
    uint16_t m_nId;
    CPanoramaSymbol(const char* pchName); // src: client.dll:0xaff4f0
    CPanoramaSymbol(const CPanoramaSymbol& rhs) : m_nId(rhs.m_nId) {}
};

class CUtlStringLite {
public:
    char* m_pString;
    void Set(const char* pchValue); // src: client.dll:0xbf6550
};

struct PanelHandle_t {
    uint32_t m_nIndex;
    uint32_t m_nSerial;

    bool operator==(const PanelHandle_t& rhs) const {
        return m_nIndex == rhs.m_nIndex && m_nSerial == rhs.m_nSerial;
    }
    bool operator!=(const PanelHandle_t& rhs) const {
        return !(*this == rhs);
    }
};

extern PanelHandle_t g_InvalidPanelHandle; // src: client.dll:0x1052a50

struct KeyData_t;
struct GamePadData_t;
struct MouseData_t;
struct FocusEvent_t;
class CPanel2D;

class IUIPanel {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual CPanel2D* ClientPtr(); // slot 7 (+0x38)
};

class IUIEngine {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual IUIPanel* GetPanelFromHandle(const PanelHandle_t* pHandle); // slot 35 (+0x118)
};

extern IUIEngine* g_pUIEngine; // src: client.dll:0x1121670

class CPanel2D {
public:
    IUIPanel* m_pPanel;             // +0x08
    PanelHandle_t m_hPanelHandle;   // +0x10
    void* m_pStyleContext;          // +0x18

    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual bool OnKeyDown(const KeyData_t& code);                     // slot 8 (+0x40)
    virtual bool OnKeyUp(const KeyData_t& code);                       // slot 9 (+0x48)
    virtual bool OnKeyTyped(const KeyData_t& code);                    // slot 10 (+0x50)
    virtual bool OnGamePadDown(const GamePadData_t& code);             // slot 11 (+0x58)
    virtual bool OnGamePadUp(const GamePadData_t& code);               // slot 12 (+0x60)
    virtual bool OnGamePadAnalog(const GamePadData_t& code);           // slot 13 (+0x68)
    virtual bool OnMouseDown(const MouseData_t& code);                 // slot 14 (+0x70)
    virtual bool OnMouseUp(const MouseData_t& code);                   // slot 15 (+0x78)
    virtual bool OnMouseDoubleClick(const MouseData_t& code);          // slot 16 (+0x80)
    virtual bool OnMouseTripleClick(const MouseData_t& code);          // slot 17 (+0x88)
    virtual bool OnMouseWheel(const MouseData_t& code);                // slot 18 (+0x90)
    virtual void OnMouseMove(float flX, float flY);                    // slot 19 (+0x98)
    virtual void v20();                                                // slot 20 (+0xa0)
    virtual bool OnMouseButtonEvent(const void* pA, const void* pB);   // slot 21 (+0xa8)
    virtual bool BShouldTakeFocus(const FocusEvent_t* pEv);            // slot 22 (+0xb0)
    virtual void v23(); virtual void v24(); virtual void v25();
    virtual bool BSetProperty(CPanoramaSymbol symName, const char* pchValue); // slot 26 (+0xd0)
};
static_assert(sizeof(CPanel2D) == 0x20, "CPanel2D size");

template <typename T>
class CPanelPtr {
public:
    PanelHandle_t m_hPanel;

    T* Get() {
        if (m_hPanel != g_InvalidPanelHandle && g_pUIEngine) {
            IUIPanel* pPanel = g_pUIEngine->GetPanelFromHandle(&m_hPanel);
            if (pPanel) {
                return static_cast<T*>(pPanel->ClientPtr());
            }
            m_hPanel = g_InvalidPanelHandle;
        }
        return nullptr;
    }
};

class CInputForwardingPanel : public CPanel2D {
public:
    CUtlStringLite m_strTargetID;         // +0x20
    CPanelPtr<CPanel2D> m_pForwardTarget; // +0x28

    virtual bool OnKeyDown(const KeyData_t& code) override;
    virtual bool OnKeyUp(const KeyData_t& code) override;
    virtual bool OnKeyTyped(const KeyData_t& code) override;
    virtual bool OnGamePadDown(const GamePadData_t& code) override;
    virtual bool OnGamePadUp(const GamePadData_t& code) override;
    virtual bool OnGamePadAnalog(const GamePadData_t& code) override;
    virtual bool OnMouseDown(const MouseData_t& code) override;
    virtual bool OnMouseUp(const MouseData_t& code) override;
    virtual bool OnMouseDoubleClick(const MouseData_t& code) override;
    virtual bool OnMouseTripleClick(const MouseData_t& code) override;
    virtual bool OnMouseWheel(const MouseData_t& code) override;
    virtual void OnMouseMove(float flX, float flY) override;
    virtual bool OnMouseButtonEvent(const void* pA, const void* pB) override;
    virtual bool BShouldTakeFocus(const FocusEvent_t* pEv) override;
    virtual bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override;
};
static_assert(offsetof(CInputForwardingPanel, m_strTargetID) == 0x20, "m_strTargetID offset");
static_assert(offsetof(CInputForwardingPanel, m_pForwardTarget) == 0x28, "m_pForwardTarget offset");

// client.dll:0xba7b30 (152 B)
bool CInputForwardingPanel::OnKeyDown(const KeyData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnKeyDown(code);
    }
    return pTarget->OnKeyDown(code);
}

// client.dll:0xba7c70 (152 B)
bool CInputForwardingPanel::OnKeyUp(const KeyData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnKeyUp(code);
    }
    return pTarget->OnKeyUp(code);
}

// client.dll:0xba7bd0 (152 B)
bool CInputForwardingPanel::OnKeyTyped(const KeyData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnKeyTyped(code);
    }
    return pTarget->OnKeyTyped(code);
}

// client.dll:0xba79f0 (152 B)
bool CInputForwardingPanel::OnGamePadDown(const GamePadData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnGamePadDown(code);
    }
    return pTarget->OnGamePadDown(code);
}

// client.dll:0xba7a90 (152 B)
bool CInputForwardingPanel::OnGamePadUp(const GamePadData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnGamePadUp(code);
    }
    return pTarget->OnGamePadUp(code);
}

// client.dll:0xba7950 (152 B)
bool CInputForwardingPanel::OnGamePadAnalog(const GamePadData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnGamePadAnalog(code);
    }
    return pTarget->OnGamePadAnalog(code);
}

// client.dll:0xba7db0 (152 B)
bool CInputForwardingPanel::OnMouseDown(const MouseData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnMouseDown(code);
    }
    return pTarget->OnMouseDown(code);
}

// client.dll:0xba7ef0 (152 B)
bool CInputForwardingPanel::OnMouseUp(const MouseData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnMouseUp(code);
    }
    return pTarget->OnMouseUp(code);
}

// client.dll:0xba7d10 (155 B)
bool CInputForwardingPanel::OnMouseDoubleClick(const MouseData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnMouseDoubleClick(code);
    }
    return pTarget->OnMouseDoubleClick(code);
}

// client.dll:0xba7e50 (155 B)
bool CInputForwardingPanel::OnMouseTripleClick(const MouseData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnMouseTripleClick(code);
    }
    return pTarget->OnMouseTripleClick(code);
}

// client.dll:0xba8040 (155 B)
bool CInputForwardingPanel::OnMouseWheel(const MouseData_t& code) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnMouseWheel(code);
    }
    return pTarget->OnMouseWheel(code);
}

// client.dll:0xba7f90 (161 B)
void CInputForwardingPanel::OnMouseMove(float flX, float flY) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (pTarget) {
        pTarget->OnMouseMove(flX, flY);
        return;
    }
    CPanel2D::OnMouseMove(flX, flY);
}

// client.dll:0xba78a0 (162 B)
bool CInputForwardingPanel::OnMouseButtonEvent(const void* pA, const void* pB) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (!pTarget) {
        return CPanel2D::OnMouseButtonEvent(pA, pB);
    }
    return pTarget->OnMouseButtonEvent(pA, pB);
}

// client.dll:0xba80e0 (130 B)
bool CInputForwardingPanel::BShouldTakeFocus(const FocusEvent_t* pEv) {
    CPanel2D* pTarget = m_pForwardTarget.Get();
    if (pTarget) {
        return pTarget->BShouldTakeFocus(pEv);
    }
    return false;
}

// client.dll:0xba7600 (197 B)
bool CInputForwardingPanel::BSetProperty(CPanoramaSymbol symName, const char* pchValue) {
    static CPanoramaSymbol s_symTargetID("targetid");
    if (symName.m_nId == s_symTargetID.m_nId) {
        m_strTargetID.Set(pchValue);
        return true;
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}

} // namespace panorama
