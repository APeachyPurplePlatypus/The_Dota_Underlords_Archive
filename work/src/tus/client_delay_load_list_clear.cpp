// src: client.dll panorama::CDelayLoadList (see the header). Area panorama.
#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>

#include "source2/panorama/delay_load_list.h"

namespace panorama {

// client.dll:0xb63930
void CDelayLoadList::Unk_05() {
    m_nRequestID++;
    memset(&m_LastRange, 0, sizeof(m_LastRange));
    m_pPanel->RemoveAndDeleteChildren();
    SetRepaint(0);
}

// client.dll:0xb626f0. The handler of the second panel event of the constructor: the same steps as slot 5.
bool CDelayLoadList::OnReload(const CPanelPtr<IUIPanel>& pPanel) {
    m_nRequestID++;
    memset(&m_LastRange, 0, sizeof(m_LastRange));
    m_pPanel->RemoveAndDeleteChildren();
    SetRepaint(0);
    return true;
}

} // namespace panorama
