// src: RTTI (.?AVCRagdoll@@, .?AVIRagdoll@@), schema CRagdoll (sizeof 0x80, rva 0x115f5d0),
//      ragdoll_t (sizeof 0x38); server.dll:0x3de280 (588 B, 5 chunks)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <float.h>
#include "source2/mathlib_types.h"
#include "source2/game_vector_element_types.h"
#include "source2/tier1_containers.h"
#include "source2/schemasystem/schema_class_binding.h"

template <> CUtlVector<ragdollelement_t>& CUtlVector<ragdollelement_t>::operator=(const CUtlVector<ragdollelement_t>& other); // src: server.dll:0x3de8c0
template <> int CUtlVector<int32_t>::InsertMultipleBefore(int elem, int num); // src: server.dll:0x0c3150

struct ragdoll_t {
    ~ragdoll_t(); // src: server.dll:0x3de7f0

    CUtlVector<ragdollelement_t> list; // +0x00
    CUtlVector<int32_t> boneIndex;     // +0x18
    bool allowStretch;                 // +0x30
    bool unused;                       // +0x31
};
static_assert(sizeof(ragdoll_t) == 0x38, "ragdoll_t size");

class IRagdoll {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00)
    virtual ~IRagdoll();                                  // slot 1 (+0x08)
};

class CRagdoll : public IRagdoll {
public:
    CRagdoll() {
        m_vecLastOrigin.x = 0.0f;
        m_vecLastOrigin.y = 0.0f;
        m_vecLastOrigin.z = 0.0f;
        m_flLastOriginChangeTime = -1.0f;
        m_flAwakeTime = -1.0f;
        m_lastUpdate = -FLT_MAX;
    }

    ~CRagdoll() override;

    ragdoll_t m_ragdoll;            // +0x08
    Vector m_mins;                  // +0x40
    Vector m_maxs;                  // +0x4c
    Vector m_origin;                // +0x58
    float m_lastUpdate;             // +0x64
    bool m_allAsleep;               // +0x68
    Vector m_vecLastOrigin;         // +0x6c
    float m_flLastOriginChangeTime; // +0x78
    float m_flAwakeTime;            // +0x7c
};
static_assert(offsetof(CRagdoll, m_ragdoll) == 0x08, "CRagdoll::m_ragdoll");
static_assert(offsetof(CRagdoll, m_lastUpdate) == 0x64, "CRagdoll::m_lastUpdate");
static_assert(offsetof(CRagdoll, m_vecLastOrigin) == 0x6c, "CRagdoll::m_vecLastOrigin");
static_assert(sizeof(CRagdoll) == 0x80, "CRagdoll size");

template void* SchemaVirtualValueClassDeleteOps<CRagdoll>(int, void*, const void*);
