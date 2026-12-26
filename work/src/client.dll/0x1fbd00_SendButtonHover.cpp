// src: str "SendButtonContainer", "Hovered" (client.dll:0x1fbd00, 0x1fbe10)
#include <stddef.h>
#include <stdint.h>

struct IUIPanelRaw {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual class CSendPanel* GetClientPtr() = 0; // +0x38
};

class CSendPanel {
public:
    void* m_pVTable;
    IUIPanelRaw* m_pUIPanel; // +0x08

    CSendPanel* FindChildTraverse(const char* pszId) const {
        typedef IUIPanelRaw* (*FnFind)(IUIPanelRaw*, const char*);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        IUIPanelRaw* pRaw = reinterpret_cast<FnFind>(vt[0x178 / 8])(m_pUIPanel, pszId);
        return pRaw ? pRaw->GetClientPtr() : nullptr;
    }

    CSendPanel* GetParent() const {
        typedef IUIPanelRaw* (*FnParent)(IUIPanelRaw*);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        IUIPanelRaw* pRaw = reinterpret_cast<FnParent>(vt[0xd8 / 8])(m_pUIPanel);
        return pRaw ? pRaw->GetClientPtr() : nullptr;
    }

    void SetHasClass(const char* pszClass, bool bHas) const {
        typedef void (*FnSetHasClass)(IUIPanelRaw*, const char*, bool);
        void** vt = *reinterpret_cast<void***>(m_pUIPanel);
        reinterpret_cast<FnSetHasClass>(vt[0x4e0 / 8])(m_pUIPanel, pszClass, bHas);
    }
};

struct CSendPanelHandle {
    int32_t m_nIndex;
    int32_t m_nSerial;

    bool IsValid() const;
    CSendPanel* Get() const;
};

static CSendPanelHandle s_InvalidPanelHandle = { 0, -1 };

struct IUIEngineSend {
    IUIPanelRaw* GetPanel(const CSendPanelHandle& h) {
        typedef IUIPanelRaw* (*FnGetPanel)(IUIEngineSend*, const CSendPanelHandle&);
        void** vt = *reinterpret_cast<void***>(this);
        return reinterpret_cast<FnGetPanel>(vt[0x118 / 8])(this, h);
    }
};

struct CSendHoverState {
    uint8_t m_aPrefix[0x84];
    bool m_bHovered;
};

extern IUIEngineSend* g_pUIEngineSend;
extern CSendHoverState* g_pSendHoverState;

inline bool CSendPanelHandle::IsValid() const {
    return m_nIndex != s_InvalidPanelHandle.m_nIndex || m_nSerial != s_InvalidPanelHandle.m_nSerial;
}

inline CSendPanel* CSendPanelHandle::Get() const {
    if (!IsValid() || g_pUIEngineSend == nullptr)
        return nullptr;
    IUIPanelRaw* pRaw = g_pUIEngineSend->GetPanel(*this);
    if (pRaw != nullptr) {
        return pRaw->GetClientPtr();
    }
    *const_cast<CSendPanelHandle*>(this) = s_InvalidPanelHandle;
    return nullptr;
}

class CSendButtonContainerPanel : public CSendPanel {
public:
    bool OnPanelHoverStart(const CSendPanelHandle& hPanel); // client.dll:0x1fbd00
    bool OnPanelHoverEnd(const CSendPanelHandle& hPanel);   // client.dll:0x1fbe10
};

bool CSendButtonContainerPanel::OnPanelHoverStart(const CSendPanelHandle& hPanel) {
    CSendPanel* pPanel = hPanel.Get();
    CSendPanel* pContainer = FindChildTraverse("SendButtonContainer");
    while (pPanel != nullptr) {
        if (pPanel == pContainer) {
            SetHasClass("Hovered", true);
            g_pSendHoverState->m_bHovered = true;
            return true;
        }
        pPanel = pPanel->GetParent();
    }
    return true;
}

bool CSendButtonContainerPanel::OnPanelHoverEnd(const CSendPanelHandle& hPanel) {
    CSendPanel* pPanel = hPanel.Get();
    CSendPanel* pContainer = FindChildTraverse("SendButtonContainer");
    while (pPanel != nullptr) {
        if (pPanel == pContainer) {
            SetHasClass("Hovered", false);
            g_pSendHoverState->m_bHovered = false;
            return true;
        }
        pPanel = pPanel->GetParent();
    }
    return true;
}
