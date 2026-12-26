// src: RTTI (.?AVCDebugStyleAnimation@panorama@@ in client.dll)
//      str "file://{resources}/layout/debugstyleanimation.xml", "AnimationName", "StyleLink", "FrameSection"
// Reconstructed panorama::CDebugStyleAnimation::CDebugStyleAnimation (client.dll:0xb91600, 394 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

extern CPanoramaSymbol g_symDebugStyleUnhandled; // src: client.dll:0x104c354
extern CPanoramaSymbol g_symDebugStyleEvent;     // src: client.dll:0x104d1ac
extern CPanoramaSymbol g_symDebugAnimEvent;      // src: client.dll:0x104c120

// Note: CPanoramaSymbol() in panorama_types.h is defaulted, whereas the real Source 2
// CPanoramaSymbol default ctor initializes m_nId to k_nInvalidSymbol (0xffff).
struct CDefaultInvalidSymbol : CPanoramaSymbol {
    CDefaultInvalidSymbol() { m_nId = 0xffff; }
};

class CDebugStyleAnimation : public CPanel2D {
public:
    CDebugStyleAnimation(CPanel2D* pParent, const char* pchPanelID);
    ~CDebugStyleAnimation() override;

    bool OnUnhandledEvent(void* pEvent); // src: guess - client.dll:0xb95f50
    bool OnPanelEvent(void* pEvent);     // src: guess - client.dll:0xb967b0
    bool OnAnimationEvent(void* pEvent); // src: guess - client.dll:0xb95f70

    CDefaultInvalidSymbol m_symA; // +0x20
    CDefaultInvalidSymbol m_symB; // +0x22
    int32_t m_nField24;           // +0x24
    int32_t m_nField28;           // +0x28
    CPanel2D* m_pStyleLink;       // +0x30
    CPanel2D* m_pAnimationName;   // +0x38
    CPanel2D* m_pFrameSection;    // +0x40
};
static_assert(sizeof(CDebugStyleAnimation) == 0x48, "CDebugStyleAnimation size");

// client.dll:0xb91600 (394 B)
CDebugStyleAnimation::CDebugStyleAnimation(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID),
      m_nField28(0) {
    m_pPanel->BLoadLayout("file://{resources}/layout/debugstyleanimation.xml", false, false);
    m_pAnimationName = FindChildInLayoutFile("AnimationName");
    m_pStyleLink = FindChildInLayoutFile("StyleLink");
    m_pFrameSection = FindChildInLayoutFile("FrameSection");

    if (UIEngine()) {
        UIEngine()->RegisterForUnhandledEvent(
            g_symDebugStyleUnhandled, UtlMakeDelegate(this, &CDebugStyleAnimation::OnUnhandledEvent));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symDebugStyleEvent, this, UtlMakeDelegate(this, &CDebugStyleAnimation::OnPanelEvent));
    }
    if (UIEngine()) {
        UIEngine()->RegisterEventHandler(
            g_symDebugAnimEvent, this, UtlMakeDelegate(this, &CDebugStyleAnimation::OnAnimationEvent));
    }
}

} // namespace panorama
