// src: RTTI .?AVCPanel2D@panorama@@ (vtable client.dll 0xcbd900 stored by both bodies)
// The three CPanel2D constructors of the public SDK panel2d.h:
//   CPanel2D(CPanel2D* parent, const char* pchPanelID)                     client.dll:0xaf5d30 (60 B)
//   CPanel2D(IUIWindow* parent, const char* pchPanelID)                    client.dll:0xaf5db0 (58 B)
//   CPanel2D(CPanel2D* parent, const char* pchPanelID, uint32 ePanelFlags) client.dll:0xaf5d70 (57 B)
// All hand over to CPanel2D::InitPanel (0xafa260, str "CPanel2D::Initialize").
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"

#include "include/panorama_dispatch_event.h"
#include "source2/panorama/iuiwindow.h"

namespace panorama {

CPanel2D::CPanel2D(CPanel2D* pParent, const char* pchPanelID)
{
    InitPanel(nullptr, pParent, const_cast<char*>(pchPanelID), 0);
}

CPanel2D::CPanel2D(IUIWindow* pParent, const char* pchPanelID)
{
    InitPanel(pParent, nullptr, const_cast<char*>(pchPanelID), 0);
}

CPanel2D::CPanel2D(CPanel2D* pParent, const char* pchPanelID, uint32_t ePanelFlags)
{
    InitPanel(nullptr, pParent, const_cast<char*>(pchPanelID), ePanelFlags);
}

// src: event names "AppendChildrenFromLayoutFileAsync" (client.dll:0x104c114), "LoadAsyncComplete" (0x104c19c); panel type
//      "Panel2DAppendChildHelper" (0x104b98c); RTTI .?AVCPanel2DAppendChildHelper@panorama@@; str "temp".
//      guess: the method names.
extern CPanoramaSymbol g_Event_LoadAsyncComplete;         // src: client.dll:0x104c19c
extern CPanoramaSymbol g_symPanelType_AppendChildHelper;  // src: client.dll:0x104b98c

struct AppendChildrenFromLayoutFileAsync {
    static CPanoramaSymbol s_symEvent; // src: client.dll:0x104c114
    static CUIEventType s_EventType;   // src: client.dll:0x104c114
    static IUIEvent* MakeEvent(IUIPanelClient* pTarget, const char* pchFile) {
        return new CUIPanelEvent1<const char*>(s_EventType, pTarget ? pTarget->UIPanel() : nullptr, pchFile);
    }
};

// Loads a layout file on the side and then moves the loaded children to the real parent.
class CPanel2DAppendChildHelper : public CPanel2D {
public:
    CPanel2DAppendChildHelper(CPanel2D* pParent) : CPanel2D(pParent, "temp") {
        m_pTargetPanel.SetClient(pParent);
        if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symPanelType_AppendChildHelper)) {
            if (UIEngine())
                UIEngine()->RegisterPanelTypeEventHandler(g_Event_LoadAsyncComplete, g_symPanelType_AppendChildHelper,
                                                          UtlMakeDelegate(static_cast<CPanel2DAppendChildHelper*>(nullptr), &CPanel2DAppendChildHelper::EventLoadAsyncComplete), false);
        }
    }

    bool EventLoadAsyncComplete(const CPanelPtr<IUIPanel>& pPanel, bool bSuccess); // src: client.dll:0xaf7850

    CPanelPtr<CPanel2D> m_pTargetPanel; // +0x20
};
static_assert(sizeof(CPanel2DAppendChildHelper) == 0x28, "CPanel2DAppendChildHelper size");

// client.dll:0xaf6c00
bool CPanel2D::EventAppendChildrenFromLayoutFileAsync(const CPanelPtr<IUIPanel>& pPanel, const char* pchFile) {
    if (m_pPanel->GetParentWindow()->Unk_29()) {
        DispatchEventAsync(0.0f, AppendChildrenFromLayoutFileAsync(), this, pchFile);
    } else {
        CPanel2DAppendChildHelper* pHelper = new CPanel2DAppendChildHelper(this);
        pHelper->m_pPanel->SetVisible(false);
        pHelper->UIPanel()->Unk_306(true);
        pHelper->m_pPanel->LoadLayoutAsync(pchFile, false, true);
    }
    return true;
}

// client.dll:0xaf7850
bool CPanel2DAppendChildHelper::EventLoadAsyncComplete(const CPanelPtr<IUIPanel>& pPanel, bool bSuccess) {
    CPanel2D* pTarget = m_pTargetPanel.Get();
    if (bSuccess && pTarget) {
        while (GetChildCount() > 0)
            GetChild(0)->SetParent(pTarget->UIPanel());
    }
    DeleteAsync(0.0f);
    return true;
}

} // namespace panorama
