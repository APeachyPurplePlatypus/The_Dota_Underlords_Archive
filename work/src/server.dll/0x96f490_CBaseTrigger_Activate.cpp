// src: RTTI .?AVCBaseTrigger@@ family slot 9 (Activate); Source SDK triggers.cpp CBaseTrigger::Activate (filter looked up by name).
#include "source2/server_trigger.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_filter_multiple.h"

void BaseEntityActivate(CBaseEntity* pSelf, int nActivateType);     // src: server.dll:0x7d06f0
void Server_WearableUpdateCollisionBounds(CCollisionProperty* pProp); // src: server.dll:0x806810 (name of server_econ_wearable.h)

// server.dll:0x96f490 (238 B)
void CBaseTrigger::Activate(int nActivateType) {
    if (m_iFilterName) {
        CBaseFilter* pFilter = dynamic_cast<CBaseFilter*>(FindEntityByName(nullptr, CUtlSymbolLarge{ reinterpret_cast<const char*>(m_iFilterName) }, this));
        SetHandlePartsFromEntity(m_hFilter, pFilter);
    }
    BaseEntityActivate(this, nActivateType);
    Server_WearableUpdateCollisionBounds(&m_Collision);
}
