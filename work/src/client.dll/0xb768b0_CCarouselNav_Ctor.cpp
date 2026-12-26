// src: RTTI (.?AVCCarouselNav@panorama@@ in client.dll), str "file://{resources}/layout/carousel_nav.xml"
// Reconstructed panorama::CCarouselNav::CCarouselNav (client.dll:0xb768b0, 546 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symCarouselNav;    // src: client.dll:0x104cf9c
extern CPanoramaSymbol g_symCarouselEventB; // src: client.dll:0x104cfa0
extern CPanoramaSymbol g_symCarouselEventC; // src: client.dll:0x104cfa4
extern CPanoramaSymbol g_symCarouselEventD; // src: client.dll:0x104c0fc

bool OnCarouselEventB(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xb779b0
bool OnCarouselEventC(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xb775e0
bool OnCarouselEventD(const CPanelPtr<IUIPanel>& pPanel); // src: guess - client.dll:0xb778e0

class CCarouselNav : public CPanel2D {
public:
    CCarouselNav(CPanel2D* pParent, const char* pchPanelID);
    ~CCarouselNav() override;

    void UpdatePips(); // src: guess - client.dll:0xb785a0

    void* m_pField20;                // +0x20
    CPanelHandle m_hCarousel;        // +0x28
    int32_t m_nMaxPips;              // +0x30
    int32_t m_nStep;                 // +0x34
    bool m_bField38;                 // +0x38
    int32_t m_nSelectedIndex;        // +0x3c
    int32_t m_nPendingIndex;         // +0x40
    bool m_bField44;                 // +0x44
    CPanel2D* m_pItemPips;           // +0x48
    CPanel2D* m_pPreviousItemButton; // +0x50
    CPanel2D* m_pNextItemButton;     // +0x58
};

// client.dll:0xb768b0 (546 B)
CCarouselNav::CCarouselNav(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID),
      m_pField20(nullptr),
      m_hCarousel(),
      m_nMaxPips(10),
      m_nStep(1),
      m_bField38(false),
      m_nSelectedIndex(0),
      m_nPendingIndex(-1),
      m_bField44(false) {
    m_pPanel->BLoadLayout("file://{resources}/layout/carousel_nav.xml", false, false);

    m_pItemPips = FindChildInLayoutFile("ItemPips");
    m_pPreviousItemButton = FindChildInLayoutFile("PreviousItemButton");
    m_pNextItemButton = FindChildInLayoutFile("NextItemButton");

    if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symCarouselNav)) {
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symCarouselEventB, g_symCarouselNav, UtlMakeDelegate(&OnCarouselEventB), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symCarouselEventC, g_symCarouselNav, UtlMakeDelegate(&OnCarouselEventC), false);
        }
        if (UIEngine()) {
            UIEngine()->RegisterPanelTypeEventHandler(
                g_symCarouselEventD, g_symCarouselNav, UtlMakeDelegate(&OnCarouselEventD), false);
        }
    }

    UpdatePips();
}

} // namespace panorama
