// src: RTTI .?AVCEnvExplosion@@ (vtable server.dll:0xf21150 slot 9), schema CEnvExplosion (m_iszEntityIgnoreName, m_hEntityIgnore);
//      Source SDK explode.cpp CEnvExplosion
#include "source2/server_ornament_prop.h" // COrnamentEntityByNameIter
#include "source2/entity_handle_set.h"
#include "source2/server_env_explosion.h"

void BaseEntityActivate(CBaseEntity* pSelf, int32_t nActivateType); // src: server.dll:0x7d06f0
void UpdateCollisionBounds(CCollisionProperty* pCollision);         // src: guess - collision property refresh, server.dll:0x806810

void CEnvExplosion::Activate(int32_t nActivateType) {
    BaseEntityActivate(this, nActivateType);
    UpdateCollisionBounds(&m_Collision);

    if (nActivateType == 0 && m_iszEntityIgnoreName) {
        COrnamentEntityByNameIter entityByName(nullptr, m_iszEntityIgnoreName, nullptr, nullptr, nullptr, nullptr, 0);
        SetHandleFromEntity(m_hEntityIgnore, entityByName.Next());
    }
}
