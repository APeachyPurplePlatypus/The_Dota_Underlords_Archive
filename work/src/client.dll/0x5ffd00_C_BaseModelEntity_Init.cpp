// src: RTTI (.?AVC_BaseModelEntity@@ / .?AVC_DevtestHierarchy@@ in client.dll:0x5ffd00);
//      schema C_BaseModelEntity, CCollisionProperty, VPhysicsCollisionAttribute_t in work/schemas/client.dll.json.
// client.dll:0x5ffd00 (354 B): C_BaseModelEntity::Init (guess: name - calls base entity init 0x7c5040, resets CCollisionProperty, sets view offset to vec3_origin, resets CClientAlphaProperty)

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"

extern void BaseEntity_Init(C_BaseEntity* pEntity); // src: client.dll:0x7c5040 guess: name

struct CClientAlphaPropertyState : public IClientAlphaProperty {
    C_BaseEntity* m_pParent;     // +0x08
    uint16_t m_nDistFadeStart;   // +0x10
    uint8_t m_nAlphaMode : 3;    // +0x12 bits 0..2
    uint8_t m_nAlphaFlagsHi : 5; // +0x12 bits 3..7
    uint8_t m_nAlphaModulation;  // +0x13
    uint16_t m_nDistFadeEnd;     // +0x14
    uint16_t m_nReserved16;      // +0x16
    float m_flFadeScale;         // +0x18
    float m_flRenderFXStartTime; // +0x1c
};
static_assert(offsetof(CClientAlphaPropertyState, m_nDistFadeStart) == 0x10, "m_nDistFadeStart");
static_assert(offsetof(CClientAlphaPropertyState, m_nAlphaModulation) == 0x13, "m_nAlphaModulation");
static_assert(offsetof(CClientAlphaPropertyState, m_nDistFadeEnd) == 0x14, "m_nDistFadeEnd");
static_assert(offsetof(CClientAlphaPropertyState, m_flFadeScale) == 0x18, "m_flFadeScale");

template <typename T>
static inline void AssignIfChanged(T& dst, T val) {
    if (dst != val) {
        dst = val;
    }
}

void C_BaseModelEntity_Init(C_BaseModelEntity* pEntity) {
    BaseEntity_Init(pEntity);

    CCollisionProperty& col = pEntity->m_Collision;
    col.m_pOuter = pEntity;
    col.m_vecMins = Vector(0.0f, 0.0f, 0.0f);
    col.m_vecMaxs = Vector(0.0f, 0.0f, 0.0f);
    col.m_flRadius = 0.0f;
    AssignIfChanged(col.m_triggerBloat, static_cast<uint8_t>(0));
    AssignIfChanged(col.m_usSolidFlags, static_cast<uint8_t>(0));
    AssignIfChanged(col.m_nSolidType, static_cast<int8_t>(0));
    col.m_Partition = 0xffff;
    AssignIfChanged(col.m_CollisionGroup, static_cast<uint8_t>(4));
    AssignIfChanged(col.m_nSurroundType, static_cast<uint8_t>(0));
    col.m_vecSurroundingMins = vec3_origin;
    col.m_vecSurroundingMaxs = vec3_origin;
    col.m_vecSpecifiedSurroundingMins = Vector(0.0f, 0.0f, 0.0f);
    col.m_vecSpecifiedSurroundingMaxs = Vector(0.0f, 0.0f, 0.0f);
    AssignIfChanged(col.m_bHitboxEnabled, false);
    col.m_collisionAttribute.m_nInteractsAs.m_Value |= 0x20000;
    col.m_collisionAttribute.m_nCollisionGroup.m_Value = 4;

    pEntity->SetViewOffset(vec3_origin);

    CClientAlphaPropertyState* pAlpha = static_cast<CClientAlphaPropertyState*>(pEntity->m_pClientAlphaProperty);
    pAlpha->m_nAlphaMode = 0;
    pAlpha->m_nDistFadeStart = 0;
    pAlpha->m_nDistFadeEnd = 0;
    pAlpha->m_nAlphaModulation = 0xff;
    pAlpha->m_flFadeScale = 0.0f;
    pAlpha->m_flRenderFXStartTime = 0.0f;
}
