// src: server.dll SchemaVirtualClassOps Wave 17 (/GL LTCG, 1 compare-chain 14.29.30148 func = 333 B):
//      0x9147d0 SchemaVirtualClassOps<CPointAngularVelocitySensor> (333 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /GL /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/schemasystem/schema_class_binding.h"

class CBaseEntity {
public:
    CBaseEntity(); // src: server.dll:0x7cfa00
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntity() {}                                 // slot 1

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CPointAngularVelocitySensor : public CBaseEntity {
public:
    int32_t m_hTargetEntity;                  // +0x440
    float m_flThreshold;                      // +0x444
    int32_t m_nLastCompareResult;             // +0x448
    int32_t m_nLastFireResult;                // +0x44c
    float m_flFireTime;                       // +0x450
    float m_flFireInterval;                   // +0x454
    uint64_t m_aSensorMid[4];                 // +0x458..+0x477
    CEntityOutputTemplate<float> m_AngularVelocity; // +0x478..+0x49f
    CEntityIOOutput m_OnGreaterThan;          // +0x4a0..+0x4c7
    CEntityIOOutput m_OnGreaterThanOrEqualTo; // +0x4c8..+0x4ef
    CEntityIOOutput m_OnLessThan;             // +0x4f0..+0x517
    CEntityIOOutput m_OnLessThanOrEqualTo;    // +0x518..+0x53f
    CEntityIOOutput m_OnEqualTo;              // +0x540..+0x567

    CPointAngularVelocitySensor()
        : m_hTargetEntity(-1)
    {
        m_flFireInterval = 0.2f;
    }
};
static_assert(sizeof(CPointAngularVelocitySensor) == 0x568, "CPointAngularVelocitySensor size");

template void* SchemaVirtualClassOps<CPointAngularVelocitySensor>(int, void*, const void*);
