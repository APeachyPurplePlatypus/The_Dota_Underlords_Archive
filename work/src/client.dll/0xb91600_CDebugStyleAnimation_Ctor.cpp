// src: RTTI (.?AVCDebugStyleAnimation@panorama@@ in client.dll)
//      str "file://{resources}/layout/debugstyleanimation.xml", "AnimationName", "StyleLink", "FrameSection"
// Reconstructed panorama::CDebugStyleAnimation::CDebugStyleAnimation (client.dll:0xb91600, 394 B).
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuipanel.h"
#include "source2/panorama/debug_style_animation.h"

namespace panorama {

extern CPanoramaSymbol g_symDebugStyleUnhandled; // src: client.dll:0x104c354
extern CPanoramaSymbol g_symDebugStyleEvent;     // src: client.dll:0x104d1ac
extern CPanoramaSymbol g_symDebugAnimEvent;      // src: client.dll:0x104c120

// client.dll:0xb91600 (394 B)
CDebugStyleAnimation::CDebugStyleAnimation(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID),
      m_nAnimationLine(0) {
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
