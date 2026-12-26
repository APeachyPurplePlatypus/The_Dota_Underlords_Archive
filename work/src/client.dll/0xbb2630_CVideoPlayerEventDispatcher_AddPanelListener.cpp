// src: RTTI (.?AVCVideoPlayerEventDispatcher@panorama@@ in client.dll);
//      client.dll:0xbb2630 (252 B, 4ch), neighbor of 0xbb1560 (~CVideoPlayerEventDispatcher) and 0xbb1d00 (SendEvent).
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama/panelptr.h"
#include "source2/tier1/utlvector.h"

class IVideoPlayer;

namespace panorama {

class CVideoPlayerEventDispatcher {
public:
    virtual ~CVideoPlayerEventDispatcher();

    // src: guess - registers a UI panel pointer into the listener vector at +0x10
    void AddPanelListener(IUIPanel* pPanel);

    IVideoPlayer* m_pVideoPlayer;                       // +0x08
    CUtlVector<CPanelPtr<IUIPanel>> m_vecListenerPanels; // +0x10
};
static_assert(offsetof(CVideoPlayerEventDispatcher, m_vecListenerPanels) == 0x10, "m_vecListenerPanels offset");

// src: guess - client.dll:0xbb2630 (252 B, 4ch)
void CVideoPlayerEventDispatcher::AddPanelListener(IUIPanel* pPanel) {
    CPanelPtr<IUIPanel> pTarget;
    pTarget = pPanel;
    m_vecListenerPanels.AddToTail(pTarget);
}

} // namespace panorama
