// src: RTTI .?AVCPointEntityFinder@@ slot 9; Source SDK Activate pattern (filter looked up by name, cast to CBaseFilter).
#include "source2/server_point_entity_finder.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_filter_multiple.h"

void BaseEntityActivate(CBaseEntity* pSelf, int nActivateType); // src: server.dll:0x7d06f0

// server.dll:0x8fd990 (226 B)
void CPointEntityFinder::Activate(int nActivateType) {
    if (m_iFilterName.m_pString) {
        CBaseFilter* pFilter = dynamic_cast<CBaseFilter*>(FindEntityByName(nullptr, m_iFilterName, this));
        SetHandlePartsFromEntity(m_hFilter, pFilter);
    }
    BaseEntityActivate(this, nActivateType);
}
