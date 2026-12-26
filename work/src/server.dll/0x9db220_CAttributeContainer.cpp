#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_econ_entity.h"

// src: RTTI - CAttributeContainer slot 8, server.dll:0x9db220.
// src: guess - invalidate manager results and propagate the change to the item.
void server::CAttributeContainer::OnAttributeValuesChanged() {
    CAttributeManager::OnAttributeValuesChanged();
    m_Item.NetworkStateChanged();
    m_Item.RefreshAttributeCache();
}
