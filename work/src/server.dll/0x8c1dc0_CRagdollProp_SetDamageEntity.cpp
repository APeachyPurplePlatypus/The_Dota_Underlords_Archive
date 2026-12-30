// src: RTTI (.?AVCRagdollProp@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_entities.h);
//      public Source SDK 2013 game/server/physics_prop_ragdoll.cpp CRagdollProp::SetDamageEntity;
//      server.dll:0x8c1dc0 (447 B, chained).

#include "source2/server_entities.h"
#include "source2/server_entity_attributes.h"
#include "source2/entity_handle_set.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_takedamage)

static const uint8_t kDamageEventsOnly = 1;

// server.dll:0x8c1dc0 (447 B)
void CRagdollProp_SetDamageEntity(CRagdollProp* pSelf, CBaseEntity* pEntity) {
    SetHandleFromEntity(pSelf->m_hDamageEntity, pEntity);
    if (pEntity != nullptr) {
        uint8_t nTakeDamage = pEntity->m_takedamage;
        SetNetworkVar<CBaseEntity_NetworkVar_m_takedamage>(pSelf->m_takedamage, nTakeDamage);
        SetEntityAttribute(pSelf->m_pEntity, g_takeDamageAttribute, nTakeDamage);
    } else {
        SetNetworkVar<CBaseEntity_NetworkVar_m_takedamage>(pSelf->m_takedamage, kDamageEventsOnly);
        SetEntityAttribute(pSelf->m_pEntity, g_takeDamageAttribute, kDamageEventsOnly);
    }
}
