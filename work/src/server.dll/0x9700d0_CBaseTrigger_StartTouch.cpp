// src: RTTI .?AVCBaseTrigger@@ slot 117; public Source SDK game/server/triggers.cpp CBaseTrigger::StartTouch.
#include "source2/server_trigger.h"
#include "source2/server_entity_handle_list.h"

// server.dll:0x9700d0 (654 B)
void CBaseTrigger::StartTouch(CBaseEntity* pOther) {
    if (PassesTriggerFilters(pOther)) {
        CHandle<CBaseEntity> hOther(HandleFromEntity(reinterpret_cast<const CEntityInstance*>(pOther)));

        bool bAdded = false;
        if (m_hTouchingEntities.Find(hOther) == m_hTouchingEntities.InvalidIndex()) {
            m_hTouchingEntities.AddToTail(hOther);
            bAdded = true;
        }

        m_OnStartTouch.FireOutput(pOther, this);

        if (bAdded && m_hTouchingEntities.Count() == 1) {
            // First entity to touch us that passes our filters
            TriggerSlot225(pOther);
        }
    }
}
