// FUN_00af8ae0; src: panorama.lib CPanel2D panel-event handler registered by CPanel2D::InitPanel (client.dll:0xafa260);
// forwards to IUIPanel slot 162 TriggerClass. Area panorama.
#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

// client.dll:0xaf8ae0
bool CPanel2D::EventTriggerClass(const CPanelPtr<IUIPanel>& pPanel, const char* pchClass)
{
    if (pPanel.Get() == UIPanel()) {
        m_pPanel->TriggerClass(pchClass);
        return true;
    }
    return false;
}

} // namespace panorama
