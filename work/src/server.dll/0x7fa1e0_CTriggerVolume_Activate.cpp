// src: RTTI .?AVCTriggerVolume@@ slot 9 (Activate); schema CTriggerVolume (server.dll.json: sizeof 0x648, base CBaseModelEntity).
#include "source2/server_entities.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_filter_multiple.h"

void BaseEntityActivate(CBaseEntity* pSelf, int nActivateType);     // src: server.dll:0x7d06f0
void Server_WearableUpdateCollisionBounds(CCollisionProperty* pProp); // src: server.dll:0x806810 (name of server_econ_wearable.h)

class CTriggerVolume : public CBaseModelEntity {
public:
    void Activate(int nActivateType);

    CUtlSymbolLarge m_iFilterName; // +0x638
    CBaseHandle m_hFilter;         // +0x640
};
static_assert(offsetof(CTriggerVolume, m_hFilter) == 0x640, "CTriggerVolume::m_hFilter");
static_assert(sizeof(CTriggerVolume) == 0x648, "CTriggerVolume size");

// server.dll:0x7fa1e0 (238 B)
void CTriggerVolume::Activate(int nActivateType) {
    if (m_iFilterName.m_pString) {
        CBaseFilter* pFilter = dynamic_cast<CBaseFilter*>(FindEntityByName(nullptr, m_iFilterName, this));
        SetHandlePartsFromEntity(m_hFilter, pFilter);
    }
    BaseEntityActivate(this, nActivateType);
    Server_WearableUpdateCollisionBounds(&m_Collision);
}
