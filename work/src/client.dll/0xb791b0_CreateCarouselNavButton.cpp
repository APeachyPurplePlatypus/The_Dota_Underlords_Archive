// src: RTTI (.?AVCCarouselNavButton@panorama@@, vtable client.dll:0xcd39a8, sizeof 0x30).
//      CreateCarouselNavButton factory (client.dll:0xb791b0, 377 B) with inlined CCarouselNavButton ctor.
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama/button.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symCarouselNavButton; // src: client.dll:0x104cfa8
extern CPanoramaSymbol g_symPanelLoaded;       // src: client.dll:0x104c0fc
extern CPanoramaSymbol g_symPanelActivated;    // src: client.dll:0x104c120

class CCarouselNavButton : public CButton {
public:
    virtual ~CCarouselNavButton();
    CCarouselNavButton(CPanel2D* pParent, const char* pchPanelID)
        : CButton(pParent, pchPanelID) {
        if (!UIEngine()->HaveEventHandlersRegisteredForType(g_symCarouselNavButton)) {
            if (UIEngine()) {
                UIEngine()->RegisterPanelTypeEventHandler(
                    g_symPanelLoaded,
                    g_symCarouselNavButton,
                    CUtlAbstractDelegate(nullptr, reinterpret_cast<void*>(&EventOnLoad)),
                    false);
            }
            if (UIEngine()) {
                UIEngine()->RegisterPanelTypeEventHandler(
                    g_symPanelActivated,
                    g_symCarouselNavButton,
                    CUtlAbstractDelegate(nullptr, reinterpret_cast<void*>(&EventActivated)),
                    false);
            }
        }
        UpdateTarget();
    }

    void UpdateTarget();                                                           // src: client.dll:0xb79ab0
    static bool EventOnLoad(const CPanelPtr<IUIPanel>& hPanel);                    // src: client.dll:0xb795e0
    static bool EventActivated(const CPanelPtr<IUIPanel>& hPanel, EPanelEventSource_t eSource); // src: client.dll:0xb79330

    CUtlString m_strCarouselID;        // +0x20
    CPanelPtr<CPanel2D> m_hCarousel;   // +0x28
};
static_assert(sizeof(CCarouselNavButton) == 0x30, "CCarouselNavButton size");

// client.dll:0xb791b0 (377 B)
CPanel2D* CreateCarouselNavButton(const char* pchPanelID, IUIPanel* pParent) {
    return new CCarouselNavButton(
        pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr,
        pchPanelID);
}

} // namespace panorama
