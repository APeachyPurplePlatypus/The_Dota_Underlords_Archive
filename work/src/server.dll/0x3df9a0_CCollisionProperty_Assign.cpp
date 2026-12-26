// src: RTTI (.?AVCCollisionProperty@@), schema CCollisionProperty (sizeof 0xa8), public Source SDK collisionproperty.h
// server.dll:0x3df9a0 (831 B) - CCollisionProperty::operator=

#include <stddef.h>
#include <stdint.h>
#define GAME_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib/vector.h"
#include "source2/networkvar.h"

struct CSchemaClassBinding;

struct VPhysicsCollisionAttribute_t {
    typedef VPhysicsCollisionAttribute_t ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00)
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1 (+0x08)

    VPhysicsCollisionAttribute_t& operator=(const VPhysicsCollisionAttribute_t& src); // src: server.dll:0x3dfcf0

    CNetworkVar(int64_t, m_nInteractsAs);
    CNetworkVar(int64_t, m_nInteractsWith);
    CNetworkVar(int64_t, m_nInteractsExclude);
    CNetworkVar(int32_t, m_nEntityId);
    CNetworkVar(int16_t, m_nHierarchyId);
    CNetworkVar(int8_t, m_nCollisionGroup);
    CNetworkVar(int8_t, m_nCollisionFunctionMask);
};
static_assert(sizeof(VPhysicsCollisionAttribute_t) == 0x28, "VPhysicsCollisionAttribute_t size");

struct CCollisionProperty {
    typedef CCollisionProperty ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00)
    virtual void OnClientNetworkUpdate();                 // slot 1 (+0x08) guess: name; client.dll:0x832720, empty stub on server
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 2 (+0x10)

    void* m_pOuter;                                         // +0x08
    VPhysicsCollisionAttribute_t m_collisionAttribute;      // +0x10
    CNetworkVar(Vector, m_vecMins);                         // +0x38
    CNetworkVar(Vector, m_vecMaxs);                         // +0x44
    uint16_t m_Partition;                                   // +0x50
    CNetworkVar(uint8_t, m_usSolidFlags);                   // +0x52
    CNetworkVar(int8_t, m_nSolidType);                      // +0x53
    CNetworkVar(uint8_t, m_triggerBloat);                   // +0x54
    CNetworkVar(uint8_t, m_nSurroundType);                  // +0x55
    CNetworkVar(uint8_t, m_CollisionGroup);                 // +0x56
    CNetworkVar(bool, m_bHitboxEnabled);                    // +0x57
    float m_flRadius;                                       // +0x58
    CNetworkVar(Vector, m_vecSpecifiedSurroundingMins);     // +0x5c
    CNetworkVar(Vector, m_vecSpecifiedSurroundingMaxs);     // +0x68
    Vector m_vecSurroundingMaxs;                            // +0x74
    Vector m_vecSurroundingMins;                            // +0x80
    CNetworkVar(Vector, m_vCapsuleCenter1);                 // +0x8c
    CNetworkVar(Vector, m_vCapsuleCenter2);                 // +0x98
    CNetworkVar(float, m_flCapsuleRadius);                  // +0xa4

    CCollisionProperty& operator=(const CCollisionProperty& src);
};
static_assert(sizeof(CCollisionProperty) == 0xa8, "CCollisionProperty size");

CCollisionProperty& CCollisionProperty::operator=(const CCollisionProperty& src) = default;
