// src: str "DACAvatarImageLoaded" (event type client.dll:0x10a8a68, registered at 0xb040 with the event maker 0x113240);
//      RTTI .?AVCDAC_UI_AvatarImage@@.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_dac_avatarimage.h"
#include "../../include/source2/panorama_event.h"

struct DACAvatarImageLoaded {
    static panorama::CPanoramaSymbol s_symEvent;                             // src: client.dll:0x10a8a68
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget); // src: client.dll:0x113240
};

// client.dll:0x114060
bool CDAC_UI_AvatarImage::OnImageLoaded(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel) {
    if (!m_pImage || pPanel.Get() != m_pImage->UIPanel())
        return false;
    m_pPanel->InvalidateSizeAndPosition();
    if (m_bLoaded && panorama::UIEngine()->AnyHandlerRegisteredForEvent(DACAvatarImageLoaded::s_symEvent))
        panorama::UIEngine()->DispatchEventAsync(0.0f, DACAvatarImageLoaded::MakeEvent(this));
    return true;
}
