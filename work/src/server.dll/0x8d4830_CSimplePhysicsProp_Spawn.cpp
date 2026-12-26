// src: RTTI (.?AVCSimplePhysicsProp@@ in server.dll);
//      schema (work/schemas/server.dll.json: CBaseProp 0x7e0, CSimplePhysicsProp 0x7e0);
//      server.dll:0x8d4830 (217 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/server_entity_motion.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/saverestore_ops_p20.h"

extern void BaseProp_Spawn(CBaseProp* pSelf); // src: server.dll:0x708050
extern const CUtlStringToken g_kSimplePhysicsPropAttrToken; // src: server.dll:0xfb6ee0 (.rdata)

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_takedamage)

namespace {
inline void Entity_SetAttribute(CAttrDictEntityOwner* pEntity, CUtlStringToken key, uint32_t nValue) {
    CAttributeDict* pDict = pEntity->m_pAttrDict;
    if (!pDict) {
        pDict = new CAttributeDict();
        pEntity->m_pAttrDict = pDict;
    }
    pDict->m_List.SetAttribute(key.m_nHashCode & 0x07ffffffu, nValue, false);
}
} // namespace

class CSimplePhysicsProp : public CBaseProp {
public:
    void Spawn();
};
static_assert(sizeof(CSimplePhysicsProp) == 0x7e0, "CSimplePhysicsProp size");

void CSimplePhysicsProp::Spawn() {
    BaseProp_Spawn(this);
    EntitySetMoveType(this, 6, 0);
    CollisionProp_SetSolid(&m_Collision, 6);
    SetNetworkVar<CBaseEntity_NetworkVar_m_takedamage>(m_takedamage, static_cast<uint8_t>(1));
    Entity_SetAttribute(reinterpret_cast<CAttrDictEntityOwner*>(m_pEntity), g_kSimplePhysicsPropAttrToken, 1);
}
