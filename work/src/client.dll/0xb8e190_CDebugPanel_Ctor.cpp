// src: RTTI (.?AVCDebugPanel@panorama@@ in client.dll), str "file://{resources}/layout/debugpanel.xml"
// Reconstructed panorama::CDebugPanel::CDebugPanel (client.dll:0xb8e190, 523 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include <stdint.h>

namespace panorama {

struct DebugEventType_t {
    uint16_t m_unType;
};

struct DebugEventDelegate_t {
    void* m_pObj;
    void* m_pFunc;
};

extern DebugEventType_t g_Event_DebugA; // src: client.dll:0x104d170
extern DebugEventType_t g_Event_DebugB; // src: client.dll:0x104d174
extern DebugEventType_t g_Event_DebugC; // src: client.dll:0x104d190

class IUIPanelDebug;

class IUIPanelRefDebug {
public:
    virtual void r0(); virtual void r1(); virtual void r2(); virtual void r3();
    virtual void r4(); virtual void r5(); virtual void r6();
    virtual void* GetClient(); // slot 7 (+0x38)
};

class IUIPanelDebug {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual bool BLoadLayout(const char* pszFileName, bool bOverrideExisting, bool bPartialLayout); // slot 12 (+0x60)
    virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void SetVisible(bool bVisible); // slot 29 (+0xe8)
    virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46();
    virtual IUIPanelRefDebug* FindChildInLayoutFile(const char* pszID); // slot 47 (+0x178)
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53();
    virtual int32_t GetChildCount(); // slot 54 (+0x1b0)
    virtual IUIPanelRefDebug* GetChild(int32_t nIndex); // slot 55 (+0x1b8)
};

class CPanel2D {
public:
    CPanel2D(); // src: client.dll:0xaf5d30
    virtual ~CPanel2D();
    IUIPanelDebug* m_pPanel; // +0x08
    void* m_pField10;        // +0x10
    void* m_pField18;        // +0x18

    template <typename T>
    T* FindChild(const char* pszID) {
        IUIPanelRefDebug* pRef = m_pPanel->FindChildInLayoutFile(pszID);
        return pRef ? reinterpret_cast<T*>(pRef->GetClient()) : nullptr;
    }
};

class IUIEngineDebug {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void RegisterEventHandler(const DebugEventType_t& type, CPanel2D* pPanel, const DebugEventDelegate_t& del); // slot 40 (+0x140)
};

extern IUIEngineDebug* g_pUIEngine; // src: client.dll:0x1121670

class CDebugPanel : public CPanel2D {
public:
    CDebugPanel();
    ~CDebugPanel() override {}

    bool OnEventA(void* pEvent); // src: guess - client.dll:0xb911d0
    bool OnEventB(void* pEvent); // src: guess - client.dll:0xb91130
    bool OnEventC(void* pEvent); // src: guess - client.dll:0xb910f0

    CPanel2D* m_pPages;        // +0x20
    CPanel2D* m_pStyle;        // +0x28
    CPanel2D* m_pComputed;     // +0x30
    CPanel2D* m_pStyleInvalid; // +0x38
};

// client.dll:0xb8e190 (523 B)
CDebugPanel::CDebugPanel() : CPanel2D() {
    m_pPanel->BLoadLayout("file://{resources}/layout/debugpanel.xml", false, false);

    m_pPages = FindChild<CPanel2D>("DebugPanelPages");
    m_pStyle = FindChild<CPanel2D>("DebugPanelStyle");
    m_pComputed = FindChild<CPanel2D>("DebugPanelComputed");
    m_pStyleInvalid = FindChild<CPanel2D>("DebugPanelStyleInvalid");

    if (g_pUIEngine) {
        DebugEventDelegate_t del;
        del.m_pObj = this;
        bool (CDebugPanel::*pfn)(void*) = &CDebugPanel::OnEventA;
        del.m_pFunc = *reinterpret_cast<void**>(&pfn);
        DebugEventType_t type = g_Event_DebugA;
        g_pUIEngine->RegisterEventHandler(type, this, del);
    }
    if (g_pUIEngine) {
        DebugEventDelegate_t del;
        del.m_pObj = this;
        bool (CDebugPanel::*pfn)(void*) = &CDebugPanel::OnEventB;
        del.m_pFunc = *reinterpret_cast<void**>(&pfn);
        DebugEventType_t type = g_Event_DebugB;
        g_pUIEngine->RegisterEventHandler(type, this, del);
    }
    if (g_pUIEngine) {
        DebugEventDelegate_t del;
        del.m_pObj = this;
        bool (CDebugPanel::*pfn)(void*) = &CDebugPanel::OnEventC;
        del.m_pFunc = *reinterpret_cast<void**>(&pfn);
        DebugEventType_t type = g_Event_DebugC;
        g_pUIEngine->RegisterEventHandler(type, this, del);
    }

    for (int32_t i = 0; i < m_pPages->m_pPanel->GetChildCount(); ++i) {
        IUIPanelRefDebug* pRef = m_pPages->m_pPanel->GetChild(i);
        CPanel2D* pChild = pRef ? reinterpret_cast<CPanel2D*>(pRef->GetClient()) : nullptr;
        pChild->m_pPanel->SetVisible(false);
    }

    m_pStyle->m_pPanel->SetVisible(true);
}

} // namespace panorama
