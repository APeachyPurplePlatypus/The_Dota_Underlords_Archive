// src: guess - remove class from panel handle if valid (client.dll:0x160e80)
#include <stdint.h>

struct IUIPanelActionRaw {
    class CPanelActionClient* GetClientPtr() {
        typedef CPanelActionClient* (*FnClientPtr)(IUIPanelActionRaw*);
        void** vt = *reinterpret_cast<void***>(this);
        return reinterpret_cast<FnClientPtr>(vt[0x38 / 8])(this);
    }

    void RemoveClass(const char* pszClass) {
        typedef void (*FnRemoveClass)(IUIPanelActionRaw*, const char*);
        void** vt = *reinterpret_cast<void***>(this);
        reinterpret_cast<FnRemoveClass>(vt[0x460 / 8])(this, pszClass);
    }
};

class CPanelActionClient {
public:
    void* m_pVTable;
    IUIPanelActionRaw* m_pUIPanel; // +0x08
};

struct CActionPanelHandle {
    int32_t m_nIndex;
    int32_t m_nSerial;

    bool IsValid() const;
    CPanelActionClient* Get() const;
};

static CActionPanelHandle s_InvalidActionHandle = { 0, -1 };

struct IUIEngineAction {
    IUIPanelActionRaw* GetPanel(const CActionPanelHandle& h) {
        typedef IUIPanelActionRaw* (*FnGetPanel)(IUIEngineAction*, const CActionPanelHandle&);
        void** vt = *reinterpret_cast<void***>(this);
        return reinterpret_cast<FnGetPanel>(vt[0x118 / 8])(this, h);
    }
};

extern IUIEngineAction* g_pUIEngineAction;

inline bool CActionPanelHandle::IsValid() const {
    return m_nIndex != s_InvalidActionHandle.m_nIndex || m_nSerial != s_InvalidActionHandle.m_nSerial;
}

inline CPanelActionClient* CActionPanelHandle::Get() const {
    if (!IsValid() || g_pUIEngineAction == nullptr)
        return nullptr;
    IUIPanelActionRaw* pRaw = g_pUIEngineAction->GetPanel(*this);
    if (pRaw != nullptr) {
        return pRaw->GetClientPtr();
    }
    *const_cast<CActionPanelHandle*>(this) = s_InvalidActionHandle;
    return nullptr;
}

class CPanelRemoveClassHandler {
public:
    bool OnRemoveClass(const char* pszClass, const CActionPanelHandle& hPanel);
};

bool CPanelRemoveClassHandler::OnRemoveClass(const char* pszClass, const CActionPanelHandle& hPanel) {
    if (hPanel.Get() != nullptr) {
        hPanel.Get()->m_pUIPanel->RemoveClass(pszClass);
    }
    return true;
}
