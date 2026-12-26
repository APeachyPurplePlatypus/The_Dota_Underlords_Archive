// src: public Source SDK game/shared/collisionproperty.cpp CCollisionProperty::Init.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/networkvar.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_vecMins)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_vecMaxs)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_usSolidFlags)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_nSolidType)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_triggerBloat)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_nSurroundType)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_CollisionGroup)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_bHitboxEnabled)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_vecSpecifiedSurroundingMins)
NETWORK_VAR_CHANGER_PATH_FIRST(CCollisionProperty, m_vecSpecifiedSurroundingMaxs)


enum { PARTITION_INVALID_HANDLE = 0xffff };
enum { SOLID_NONE = 0 };
enum { COLLISION_GROUP_4 = 4 };
enum { USE_OBB_COLLISION_BOUNDS = 0 };

// src: public Source SDK networkvar.h CNetworkVectorBase::Init
template <class Changer>
inline void InitNetworkVector(Vector& var, float ix = 0, float iy = 0, float iz = 0) {
    Changer::NetworkStateChanged(&var);
    var.Init(ix, iy, iz);
}

// server.dll:0x8051c0 (522 B)
void CollisionProp_Init(CCollisionProperty* pProp, CBaseEntity* pEntity) {
    pProp->m_pOuter = pEntity;
    InitNetworkVector<CCollisionProperty_NetworkVar_m_vecMins>(pProp->m_vecMins);
    InitNetworkVector<CCollisionProperty_NetworkVar_m_vecMaxs>(pProp->m_vecMaxs);
    pProp->m_flRadius = 0.0f;
    SetNetworkVar<CCollisionProperty_NetworkVar_m_triggerBloat>(pProp->m_triggerBloat, static_cast<uint8_t>(0));
    SetNetworkVar<CCollisionProperty_NetworkVar_m_usSolidFlags>(pProp->m_usSolidFlags, static_cast<uint8_t>(0));
    SetNetworkVar<CCollisionProperty_NetworkVar_m_nSolidType>(pProp->m_nSolidType, static_cast<int8_t>(SOLID_NONE));
    pProp->m_Partition = PARTITION_INVALID_HANDLE;
    SetNetworkVar<CCollisionProperty_NetworkVar_m_CollisionGroup>(pProp->m_CollisionGroup, static_cast<uint8_t>(COLLISION_GROUP_4));
    SetNetworkVar<CCollisionProperty_NetworkVar_m_nSurroundType>(pProp->m_nSurroundType, static_cast<uint8_t>(USE_OBB_COLLISION_BOUNDS));
    pProp->m_vecSurroundingMins = vec3_origin;
    pProp->m_vecSurroundingMaxs = vec3_origin;
    InitNetworkVector<CCollisionProperty_NetworkVar_m_vecSpecifiedSurroundingMins>(pProp->m_vecSpecifiedSurroundingMins);
    InitNetworkVector<CCollisionProperty_NetworkVar_m_vecSpecifiedSurroundingMaxs>(pProp->m_vecSpecifiedSurroundingMaxs);
    SetNetworkVar<CCollisionProperty_NetworkVar_m_bHitboxEnabled>(pProp->m_bHitboxEnabled, false);

    CCollisionAttributeChange change(pProp);
    VPhysicsCollisionAttribute_t& attribute = change.Attribute();
    attribute.m_nInteractsAs.m_Value |= 0x20000;
    attribute.m_nCollisionGroup.m_Value = COLLISION_GROUP_4;
}
