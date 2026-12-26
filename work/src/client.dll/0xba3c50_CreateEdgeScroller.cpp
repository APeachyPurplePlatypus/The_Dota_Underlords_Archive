// src: RTTI (.?AVCEdgeScroller@panorama@@ in client.dll), str "EdgeScroller"
// Reconstructed panorama::CreateEdgeScroller (client.dll:0xba3c50, 448 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symEdgeScrollA;         // src: client.dll:0x104d260
extern CPanoramaSymbol g_symEdgeScrollB;         // src: client.dll:0x104d264
extern CPanoramaSymbol g_symEdgeScrollC;         // src: client.dll:0x104d268
extern CPanoramaSymbol g_symEdgeScrollD;         // src: client.dll:0x104d26c
extern CPanoramaSymbol g_symEdgeScrollUnhandled; // src: client.dll:0x104c130

class CEdgeScroller : public CPanel2D {
public:
    CEdgeScroller(CPanel2D* pParent, const char* pchPanelID)
        : CPanel2D(pParent, pchPanelID),
          m_hPanel() {
        m_bEnabled = true;
        if (IUIEngine* pEngine = UIEngine()) {
            pEngine->RegisterEventHandler(
                g_symEdgeScrollA, this, UtlMakeDelegate(this, &CEdgeScroller::OnEventA));
        }
        if (IUIEngine* pEngine = UIEngine()) {
            pEngine->RegisterEventHandler(
                g_symEdgeScrollB, this, UtlMakeDelegate(this, &CEdgeScroller::OnEventB));
        }
        if (IUIEngine* pEngine = UIEngine()) {
            pEngine->RegisterEventHandler(
                g_symEdgeScrollC, this, UtlMakeDelegate(this, &CEdgeScroller::OnEventC));
        }
        if (IUIEngine* pEngine = UIEngine()) {
            pEngine->RegisterEventHandler(
                g_symEdgeScrollD, this, UtlMakeDelegate(this, &CEdgeScroller::OnEventD));
        }
        if (IUIEngine* pEngine = UIEngine()) {
            pEngine->RegisterEventHandler(
                g_symEdgeScrollUnhandled, this, UtlMakeDelegate(this, &CEdgeScroller::OnEventE));
        }
        m_pPanel->AddClass("EdgeScroller");
    }

    ~CEdgeScroller() override {}

    bool OnEventA(void* pEvent); // src: guess - client.dll:0xba3fd0
    bool OnEventB(void* pEvent); // src: guess - client.dll:0xba4190
    bool OnEventC(void* pEvent); // src: guess - client.dll:0xba4350
    bool OnEventD(void* pEvent); // src: guess - client.dll:0xba3e10
    bool OnEventE(void* pEvent); // src: guess - client.dll:0xba4510

    bool m_bEnabled;            // +0x20
    CPanelPtr<CPanel2D> m_hPanel; // +0x24
};
static_assert(sizeof(CEdgeScroller) == 0x30, "CEdgeScroller size");

// src: guess - factory function for panorama::CEdgeScroller
CEdgeScroller* CreateEdgeScroller(const char* pchPanelID, IUIPanel* pParent) {
    return new CEdgeScroller(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}

} // namespace panorama
