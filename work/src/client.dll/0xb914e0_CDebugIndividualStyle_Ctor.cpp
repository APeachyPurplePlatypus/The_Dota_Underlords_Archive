// src: RTTI (.?AVCDebugIndividualStyle@panorama@@ in client.dll)
//      str "file://{resources}/layout/debugindividualstyle.xml", "StyleLink", "StyleBlock"
// Reconstructed panorama::CDebugIndividualStyle::CDebugIndividualStyle (client.dll:0xb914e0, 286 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symDebugStyleUnhandled; // src: client.dll:0x104c354
extern CPanoramaSymbol g_symDebugStyleEvent;     // src: client.dll:0x104d1ac

// Note: CPanoramaSymbol() in panorama_types.h is defaulted, whereas the real Source 2
// CPanoramaSymbol default ctor initializes m_nId to k_nInvalidSymbol (0xffff).
struct CDefaultInvalidSymbol : CPanoramaSymbol {
    CDefaultInvalidSymbol() { m_nId = 0xffff; }
};
static_assert(sizeof(CDefaultInvalidSymbol) == sizeof(CPanoramaSymbol), "symbol size");

class CDebugIndividualStyle : public CPanel2D {
public:
    CDebugIndividualStyle(CPanel2D* pParent, const char* pchPanelID);
    ~CDebugIndividualStyle() override;

    bool OnUnhandledEvent(void* pEvent); // src: guess - client.dll:0xb95f30
    bool OnPanelEvent(void* pEvent);     // src: guess - client.dll:0xb967a0

    CDefaultInvalidSymbol m_symStyleName; // +0x20
    int32_t m_nField24;                   // +0x24
    CPanel2D* m_pStyleLink;               // +0x28
    CPanel2D* m_pStyleBlock;              // +0x30
};

// client.dll:0xb914e0 (286 B)
CDebugIndividualStyle::CDebugIndividualStyle(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID),
      m_nField24(0) {
    m_pPanel->BLoadLayout("file://{resources}/layout/debugindividualstyle.xml", false, false);
    m_pStyleLink = FindChildInLayoutFile("StyleLink");
    m_pStyleBlock = FindChildInLayoutFile("StyleBlock");

    if (UIEngine()) {
        UIEngine()->RegisterForUnhandledEvent(
            g_symDebugStyleUnhandled, UtlMakeDelegate(this, &CDebugIndividualStyle::OnUnhandledEvent));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symDebugStyleEvent, this, UtlMakeDelegate(this, &CDebugIndividualStyle::OnPanelEvent));
    }
}

} // namespace panorama
