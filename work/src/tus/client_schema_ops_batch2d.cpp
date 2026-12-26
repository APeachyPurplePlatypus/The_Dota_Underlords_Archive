// src: schema CEffectData (0x299fb0, 356 B), interactions_data_t (0x846930, 476 B),
//      GCConsumedIDs_t (0x107780, 552 B), C_EconItemAttribute (0x9344e0, 296 B),
//      CTakeDamageInfo (0x29ec60, 844 B) in client.dll.
// Total: 5 client.dll value-class schema ops (2,524 B).

#include <stddef.h>
#include <stdint.h>
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/interactions_data.h"

// ---- Shared helpers / externs ----
struct Vec3Float {
    float x, y, z;
    Vec3Float() {
        y = 0.0f;
        z = 0.0f;
        x = 0.0f;
    }
    Vec3Float(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
};
struct Vec3Raw {
    float x, y, z;
};
extern const Vec3Raw vec3_origin; // src: client.dll:0x111d0b0

struct SchemaHandleRef_t {
    uint32_t m_Index;
    SchemaHandleRef_t() : m_Index(0xffffffffu) {}
};

// src: client.dll:0x111afb8 (global econ item system/manager stored by C_EconItemAttribute ctor)
extern void* g_pEconItemSystem;

// src: client.dll:0x1131f98 (g_pScriptVM, slot 17 (+0x88) releases HSCRIPT instance)
class IScriptVM {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void RemoveInstance(void* hInstance); // slot 17 (+0x88)
};
extern IScriptVM* g_pScriptVM; // src: client.dll:0x1131f98

// ---- 1. CEffectData (0x299fb0, 356 B, sizeof 0x70) ----
class CEffectData {
public:
    CEffectData() {
        m_vOrigin = Vec3Float();
        m_vStart = Vec3Float();
        m_vNormal = Vec3Float();
        m_vAngles = Vec3Float();
        m_hEntity.m_Index = 0xffffffffu;
        m_hOtherEntity.m_Index = 0xffffffffu;
        m_flScale = 1.0f;
        m_flMagnitude = 0.0f;
        m_flRadius = 0.0f;
        m_nSurfaceProp = 0;
        m_nEffectIndex = 0;
        m_nDamageType = 0;
        m_nMaterial = 0;
        m_nHitBox = 0;
        m_nColor = 0;
        m_fFlags = 0;
        m_nAttachmentIndex = 0;
        m_nAttachmentName = 0;
        m_iEffectName = 0;
        m_nExplosionType = 0;
    }
    CEffectData& operator=(const CEffectData& src); // src: client.dll:0x29a120
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, int32_t nPathIndex);

    Vec3Float m_vOrigin;              // +0x08
    Vec3Float m_vStart;               // +0x14
    Vec3Float m_vNormal;              // +0x20
    Vec3Float m_vAngles;              // +0x2c
    SchemaHandleRef_t m_hEntity;      // +0x38
    SchemaHandleRef_t m_hOtherEntity; // +0x3c
    float m_flScale;                  // +0x40
    float m_flMagnitude;              // +0x44
    float m_flRadius;                 // +0x48
    int32_t m_nSurfaceProp;           // +0x4c
    uint64_t m_nEffectIndex;          // +0x50
    uint32_t m_nDamageType;           // +0x58
    uint16_t m_nMaterial;             // +0x5c
    uint16_t m_nHitBox;               // +0x5e
    uint8_t m_nColor;                 // +0x60
    uint8_t m_fFlags;                 // +0x61
    int8_t m_nAttachmentIndex;        // +0x62
    int32_t m_nAttachmentName;        // +0x64
    uint16_t m_iEffectName;           // +0x68
    uint8_t m_nExplosionType;         // +0x6a
};
static_assert(offsetof(CEffectData, m_nAttachmentName) == 0x64, "CEffectData::m_nAttachmentName");
static_assert(offsetof(CEffectData, m_nExplosionType) == 0x6a, "CEffectData::m_nExplosionType");
static_assert(sizeof(CEffectData) == 0x70, "CEffectData size");

// ---- 2. interactions_data_t (0x846930, 476 B, sizeof 0x70) ----
inline void interactions_data_t::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<interactions_data_t>::s_Fields[0].m_pSchemaType =
        pScope->FindType_DeclaredEnum("interactions_t");
}

// ---- 3. GCConsumedIDs_t (0x107780, 552 B, sizeof 0x18) ----
struct ConsumedIdMemory_t {
    uint32_t* m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    ConsumedIdMemory_t() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
    void Purge() {
        if ((m_nGrowSize & 0xC0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
    ~ConsumedIdMemory_t() { Purge(); }
};
struct ConsumedIdVector_t {
    int32_t m_Size;
    ConsumedIdMemory_t m_Memory;
    ConsumedIdVector_t() : m_Size(0), m_Memory() {}
    void GrowVector(int32_t nGrowBy, int32_t nNum); // src: client.dll:0x0c0440 (CUtlVector::AddMultipleToTail(idx, nDelta))
    void SetCount(int32_t nCount) {
        int32_t nOld = m_Size;
        int32_t nDelta = nCount - nOld;
        if (nDelta > 0) {
            GrowVector(nOld, nDelta);
        } else if (nDelta < 0) {
            m_Size = nCount;
        }
    }
    ConsumedIdVector_t& operator=(const ConsumedIdVector_t& src) {
        if (&src != this) {
            int32_t nCount = src.m_Size;
            SetCount(nCount);
            for (int32_t i = 0; i < nCount; ++i) {
                m_Memory.m_pMemory[i] = src.m_Memory.m_pMemory[i];
            }
        }
        return *this;
    }
    ~ConsumedIdVector_t() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(ConsumedIdVector_t) == 0x18, "ConsumedIdVector_t size");

struct GCConsumedIDs_t {
    ConsumedIdVector_t m_vecIDs;
};
static_assert(sizeof(GCConsumedIDs_t) == 0x18, "GCConsumedIDs_t size");

// ---- 4. C_EconItemAttribute (0x9344e0, 296 B, sizeof 0x18) ----
struct NetVarU16_t {
    uint16_t m_Value;
    NetVarU16_t& operator=(const NetVarU16_t& src) {
        if (m_Value != src.m_Value) {
            m_Value = src.m_Value;
        }
        return *this;
    }
};
struct NetVarFloat_t {
    float m_Value;
    NetVarFloat_t& operator=(const NetVarFloat_t& src) {
        if (m_Value != src.m_Value) {
            m_Value = src.m_Value;
        }
        return *this;
    }
};

class C_EconItemAttribute {
public:
    C_EconItemAttribute() {
        m_pOwner = nullptr;
        if (g_pEconItemSystem) {
            m_pOwner = g_pEconItemSystem;
        }
        m_flValue.m_Value = 0.0f;
        m_Align10 = 0xffffu;
        m_iAttributeDefinitionIndex.m_Value = 0xffffu;
    }
    ~C_EconItemAttribute() {}
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    void* m_pOwner; // +0x08
    uint16_t m_Align10; // +0x10
    NetVarU16_t m_iAttributeDefinitionIndex; // +0x12
    NetVarFloat_t m_flValue; // +0x14
};
static_assert(offsetof(C_EconItemAttribute, m_iAttributeDefinitionIndex) == 0x12, "C_EconItemAttribute::m_iAttributeDefinitionIndex");
static_assert(offsetof(C_EconItemAttribute, m_flValue) == 0x14, "C_EconItemAttribute::m_flValue");
static_assert(sizeof(C_EconItemAttribute) == 0x18, "C_EconItemAttribute size");

// ---- 5. CTakeDamageInfo (0x29ec60, 844 B, sizeof 0x98) ----
class CTakeDamageInfo {
public:
    CTakeDamageInfo() {
        m_nDamageTaken = 0;
        m_hInflictor = 0xffffffffu;
        m_hAttacker = 0xffffffffu;
        m_hWeapon = 0xffffffffu;
        m_flDamage = 0.0f;
        m_flMaxDamage = 0.0f;
        m_iDamageCustom = 0;
        m_flBaseDamage = 3.402823466e+38f;
        m_bitsDamageType = 0;
        m_vecDamageForce = vec3_origin;
        m_vecDamagePosition = vec3_origin;
        m_vecReportedPosition = vec3_origin;
        m_vecDamageDirection.x = 0.0f;
        m_vecDamageDirection.y = 0.0f;
        m_vecDamageDirection.z = 0.0f;
        m_hScriptInstance = nullptr;
        m_flRadius = 0.0f;
        m_flOriginalDamage = 0.0f;
        m_flRadiusTail0 = 0.0f;
        m_flRadiusTail1 = 0.0f;
        m_flStabilityDamage = 0.0f;
        m_bitsDotaDamageType = 0;
        m_iAmmoType = -1;
        m_bCanBeBlocked = false;
        m_bCanHeadshot = true;
        m_flCombatLogCreditFactor = 1.0f;
        m_nDACGlobalMeterEntity = 0;
        m_bAllowFriendlyFire = true;
    }
    CTakeDamageInfo& operator=(const CTakeDamageInfo& src) {
        if (this != &src) {
            uint8_t* pDst = reinterpret_cast<uint8_t*>(this);
            const uint8_t* pSrc = reinterpret_cast<const uint8_t*>(&src);
            for (size_t i = 0; i < 0x90; ++i) {
                pDst[i] = pSrc[i];
            }
            m_hScriptInstance = nullptr;
        }
        return *this;
    }
    ~CTakeDamageInfo() {
        if (m_hScriptInstance) {
            g_pScriptVM->RemoveInstance(m_hScriptInstance);
            m_hScriptInstance = nullptr;
        }
    }
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    Vec3Raw m_vecDamageForce;         // +0x08
    Vec3Raw m_vecDamagePosition;      // +0x14
    Vec3Raw m_vecReportedPosition;    // +0x20
    Vec3Raw m_vecDamageDirection;     // +0x2c
    uint32_t m_hInflictor;            // +0x38
    uint32_t m_hAttacker;             // +0x3c
    uint32_t m_hWeapon;               // +0x40
    float m_flDamage;                 // +0x44
    float m_flMaxDamage;              // +0x48
    float m_flBaseDamage;             // +0x4c
    uint32_t m_bitsDamageType;        // +0x50
    int32_t m_iDamageCustom;          // +0x54
    int32_t m_iAmmoType;              // +0x58
    float m_flRadius;                 // +0x5c
    float m_flRadiusTail0;            // +0x60
    float m_flRadiusTail1;            // +0x64
    float m_flOriginalDamage;         // +0x68
    int32_t m_nDamageTaken;           // +0x6c
    int32_t m_iRecord;                // +0x70
    float m_flStabilityDamage;        // +0x74
    uint32_t m_bitsDotaDamageType;    // +0x78
    uint32_t m_nDotaDamageCategory;   // +0x7c
    float m_flCombatLogCreditFactor;// +0x80
    int32_t m_nDACGlobalMeterEntity;  // +0x84
    bool m_bAllowFriendlyFire;        // +0x88
    bool m_bCanBeBlocked;             // +0x89
    bool m_bCanHeadshot;              // +0x8a
    uint8_t m_Align8B[5];             // +0x8b..+0x90
    void* m_hScriptInstance;          // +0x90
};
static_assert(offsetof(CTakeDamageInfo, m_hScriptInstance) == 0x90, "CTakeDamageInfo::m_hScriptInstance");
static_assert(sizeof(CTakeDamageInfo) == 0x98, "CTakeDamageInfo size");

// ---- Explicit template instantiations ----
template void* SchemaClassBindingOps<CEffectData>(int, void*, const void*);
template void* SchemaVirtualValueClassOpsWithFieldTypes<interactions_data_t>(int, void*, const void*);
template void* SchemaClassBindingDeleteOps<GCConsumedIDs_t>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOps<C_EconItemAttribute>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOps<CTakeDamageInfo>(int, void*, const void*);
