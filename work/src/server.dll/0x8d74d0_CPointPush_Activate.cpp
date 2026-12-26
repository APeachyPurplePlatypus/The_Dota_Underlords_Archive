// src: RTTI .?AVCPointPush@@ slot 9; Source SDK game/server/point_push... CPointPush::Activate (think started, filter looked up).
#include "include/CPointPush.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_filter_multiple.h"
#include "source2/server_think_context.h"

void BaseEntityActivate(CBaseEntity* pSelf, int nActivateType); // src: server.dll:0x7d06f0

// server.dll:0x8d74d0 (357 B)
void CPointPush::Activate(int nActivateType) {
    if (m_bEnabled) {
        EntitySetThink(this, &CPointPush_PushThink, 0.0f, ThinkContextHash_t(), nullptr);
        EntitySetNextThink(this, (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 0.05f, ThinkContextHash_t());
    }
    if (m_iszFilterName.m_pString) {
        CBaseFilter* pFilter = dynamic_cast<CBaseFilter*>(FindEntityByName(nullptr, m_iszFilterName, this));
        SetHandlePartsFromEntity(m_hFilter, pFilter);
    }
    BaseEntityActivate(this, nActivateType);
}
