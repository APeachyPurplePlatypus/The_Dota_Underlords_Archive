// src: RTTI .?AVCTriggerHurt@@ slot 119; Source SDK game/server/triggers.cpp CTriggerHurt::EndTouch.
#include "source2/server_entity_handle_lookup.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_trigger_hurt.h"

void Server_BaseTriggerEndTouch(CBaseTrigger* pSelf, CBaseEntity* pOther);              // src: server.dll:0x970360
bool Server_TriggerHurtEntity(CTriggerHurt* pSelf, CBaseEntity* pOther, float flDamage); // src: server.dll:0x971a70 (Source SDK CTriggerHurt::HurtEntity)

// src: public Source SDK utlvector.h Find; two handles are equal when they refer to the same entity.
inline int FindEntity(const CUtlVector<CHandle<CBaseEntity>>& entities, const CBaseHandle& hEntity) {
    for (int i = 0; i < entities.Count(); ++i) {
        if (EntityInstanceFromHandle(g_pEntityList, entities.Element(i)) == EntityInstanceFromHandle(g_pEntityList, hEntity))
            return i;
    }
    return -1;
}

// server.dll:0x972270 (360 B)
void CTriggerHurt::EndTouch(CBaseEntity* pOther) {
    if (PassesTriggerFilters(pOther)) {
        CBaseHandle hOther;
        SetHandlePartsFromEntity(hOther, reinterpret_cast<const CEntityInstance*>(pOther));

        // if this guy has never taken damage, hurt him now
        if (FindEntity(m_hurtEntities, hOther) < 0)
            Server_TriggerHurtEntity(this, pOther, m_flDamage * 0.5f);
    }
    Server_BaseTriggerEndTouch(this, pOther);
}
