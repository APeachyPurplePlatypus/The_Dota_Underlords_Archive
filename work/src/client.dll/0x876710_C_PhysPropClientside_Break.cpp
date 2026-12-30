// src: RTTI (.?AVC_PhysPropClientside@@ in client.dll, primary vtable slot 271 -> 0x876710);
//      public Source SDK 2013 game/client/c_physpropclientside.cpp C_PhysPropClientside::Break;
//      schema (work/schemas/client.dll.json C_PhysPropClientside, sizeof 0xa28);
//      callees: 0x286840 (CAttributeDictList::SetAttribute), 0x261ef0 (CollisionRulesChanged),
//               0xadafe0 (QuaternionAngles), 0x7cace0 (CalcAbsoluteVelocity), 0x259a60 (UpdateWorldSpace),
//               0xad5770 (AngleMatrix), 0x5daf20 (PropBreakableCreateAll), 0x706210 (UTIL_Remove),
//               0xaf4d00 (CUtlString::Purge).
#define CLIENT_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/client_props.h"
#include "source2/client_collision_attribute_change.h"
#include "source2/client_entity_model.h"
#include "source2/collision_property_inlines.h"
#include "source2/mathlib_vecmat.h"
#include "source2/props_breakable_system.h"
#include "source2/server_entity_attributes.h"

enum {
    DAMAGE_NO = 0,               // public Source SDK const.h
    COLLISION_GROUP_DEFAULT = 4, // client_collision_attribute_change.h / server_phys_box.h
    COLLISION_GROUP_DEBRIS = 7,  // guess: Source 2 debris collision group (replaced from DEFAULT on break)
};

// src: public Source SDK 2013 game/shared/props_shared.h breakablepropparams_t (sizeof 0xa0,
//      verified against CPropsBreakableSystem::Add client.dll:0x5dac50 and C_PhysPropClientside::Break 0x876710).
struct breakablepropparams_t {
    breakablepropparams_t(const Vector& vecOrigin, const QAngle& angAngles, const Vector& vecVelocity,
                          const Vector& vecAngularVelocity, float flScale = 1.0f) {
        AngleMatrix(angAngles, vecOrigin, m_matTransform);
        angles = angAngles;
        m_flScale = flScale;
        velocity = vecVelocity;
        angularVelocity = vecAngularVelocity;
        impactEnergyScale = 0.0f;
        defBurstScale = 0.0f;
        m_flBurstScaleExtra = 0.0f;
        defCollisionGroup = COLLISION_GROUP_DEFAULT;
        m_bUnk65 = false;
        m_nSkin = 0;
        m_vecDamagePosition = vec3_origin;
        m_vecImpactPosition = vec3_origin;
        m_bHasOverrideColor = false;
        m_vecOverrideColor = vec3_origin;
    }

    matrix3x4_t m_matTransform;      // +0x00 guess: name
    QAngle angles;                   // +0x30 public SDK name
    Vector velocity;                 // +0x3c public SDK name
    Vector angularVelocity;          // +0x48 public SDK name
    float m_flScale;                 // +0x54 guess: name
    float impactEnergyScale;         // +0x58 public SDK name
    float defBurstScale;             // +0x5c public SDK name
    float m_flBurstScaleExtra;       // +0x60 guess: name
    uint8_t defCollisionGroup;       // +0x64 public SDK name
    bool m_bUnk65;                   // +0x65 guess: name
    int32_t m_nSkin;                 // +0x68 guess: name
    Vector m_vecDamagePosition;      // +0x6c guess: name
    Vector m_vecImpactPosition;      // +0x78 guess: name
    CUtlString m_sMaterialGroupName; // +0x88 guess: name
    bool m_bHasOverrideColor;        // +0x90 guess: name
    Vector m_vecOverrideColor;       // +0x94 guess: name
};
static_assert(offsetof(breakablepropparams_t, m_sMaterialGroupName) == 0x88, "breakablepropparams_t::m_sMaterialGroupName");
static_assert(sizeof(breakablepropparams_t) == 0xa0, "breakablepropparams_t size");

// src: public Source SDK 2013 public/mathlib/vector.h QAngleToAngularImpulse
static inline void QAngleToAngularImpulse(const Vector& angles, Vector& impulse) {
    impulse.x = angles.z;
    impulse.y = angles.x;
    impulse.z = angles.y;
}

static inline QAngle QuaternionToAngles(const Quaternion& q) {
    QAngle ang;
    QuaternionAngles(q, ang);
    return ang;
}

// client.dll:0x876710 (1220 B)
void C_PhysPropClientside::Break() {
    if (m_takedamage != DAMAGE_NO) {
        m_takedamage = DAMAGE_NO;
    }
    SetEntityAttribute(m_pEntity, g_takeDamageAttribute, DAMAGE_NO);

    IPhysicsBody* pPhysics = VPhysicsGetObject(this);
    IPhysAggregateInstance* pAggregate = VPhysicsGetAggregate(this);

    float flScale = 1.0f;
    CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);

    Vector velocity;
    Vector angVelocity;
    Vector origin;
    QAngle angles;

    if (pPhysics) {
        velocity = pPhysics->GetLinearVelocity();
        angVelocity = pPhysics->GetAngularVelocity();
        origin = pPhysics->GetPosition();
        angles = QuaternionToAngles(pPhysics->GetOrientation());
        if (pAggregate) {
            flScale = pAggregate->GetScale();
        }
    } else {
        velocity = GetAbsVelocity();
        QAngleToAngularImpulse(m_vecAngVelocity, angVelocity);
        origin = m_pGameSceneNode->GetAbsOrigin();
        angles = m_pGameSceneNode->GetAbsAngles();
        flScale = m_pGameSceneNode->GetAbsScale();
    }

    breakablepropparams_t params(origin, angles, velocity, angVelocity, flScale);
    params.impactEnergyScale = m_impactEnergyScale;

    if (GetCollisionProp()) {
        params.defCollisionGroup = GetCollisionProp()->m_CollisionGroup;
        if (params.defCollisionGroup == COLLISION_GROUP_DEFAULT) {
            params.defCollisionGroup = COLLISION_GROUP_DEBRIS;
        }
    } else {
        params.defCollisionGroup = COLLISION_GROUP_DEBRIS;
    }
    params.defBurstScale = 100.0f;

    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    int nMotionType = pSkeleton->m_modelState.m_nIdealMotionType;

    CWeakHandle<InfoForResourceTypeCModel> hModel = GetEntityModel(this);

    PropBreakableCreateAll(hModel, reinterpret_cast<IPhysAggregateInstance*>(pPhysics), params,
                           reinterpret_cast<CBaseEntity*>(this), nMotionType);
    UTIL_Remove(this);
}
