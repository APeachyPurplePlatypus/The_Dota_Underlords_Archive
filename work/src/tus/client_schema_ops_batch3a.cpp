// src: schema CEffectData (0x299fb0, 356 B), TransitioningLayer_t (0x29d900, 416 B),
//      CGlowSprite (0x30ee90, 664 B), CTakeDamageInfo (0x29ec60, 844 B),
//      CGlowProperty (0x29a860, 876 B) in client.dll.

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/interfaces/iscenesystem.h"
#include "source2/networked_quantized_float.h"
#include "source2/resource_strong_handle.h"
#include "source2/schemasystem/schema_class_binding.h"

struct Vec3Float {
    float x, y, z;
    Vec3Float() {
        y = 0.0f;
        z = 0.0f;
        x = 0.0f;
    }
};

struct Vec3Raw {
    float x, y, z;
};
extern Vec3Raw vec3_origin; // src: client.dll:0x111d0b0

// src: client.dll:0x1131f98 (g_pScriptVM, slot 17 (+0x88) releases HSCRIPT instance)
class IScriptVM {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void RemoveInstance(void* hInstance); // slot 17 (+0x88)
};
extern IScriptVM* g_pScriptVM; // src: client.dll:0x1131f98

struct NetVarInt32_t {
    int32_t m_Value;
    NetVarInt32_t& operator=(const NetVarInt32_t& src) {
        if (src.m_Value != m_Value) {
            m_Value = src.m_Value;
        }
        return *this;
    }
};

struct NetVarInt32DstCmp_t {
    int32_t m_Value;
    NetVarInt32DstCmp_t& operator=(const NetVarInt32DstCmp_t& src) {
        if (m_Value != src.m_Value) {
            m_Value = src.m_Value;
        }
        return *this;
    }
};

struct NetVarFloat_t {
    float m_Value;
    NetVarFloat_t& operator=(const NetVarFloat_t& src) {
        if (src.m_Value != m_Value) {
            m_Value = src.m_Value;
        }
        return *this;
    }
};

struct NetVarBool_t {
    bool m_Value;
    NetVarBool_t& operator=(const NetVarBool_t& src) {
        if (m_Value != src.m_Value) {
            m_Value = src.m_Value;
        }
        return *this;
    }
};

struct GlowColor_t {
    GlowColor_t(uint8_t ir, uint8_t ig, uint8_t ib, uint8_t ia) : r(ir), g(ig), b(ib), a(ia) {}
    uint32_t GetRaw() const { return *reinterpret_cast<const uint32_t*>(this); }
    uint8_t r, g, b, a;
};

struct NetVarColor_t {
    uint8_t r, g, b, a;
    NetVarColor_t() {
        r = 0;
        SetG(0);
        SetB(0);
        SetA(0);
    }
    void Set(const GlowColor_t& c) {
        uint32_t* pSelf = reinterpret_cast<uint32_t*>(this);
        uint32_t raw = c.GetRaw();
        if (*pSelf != raw) {
            *pSelf = raw;
        }
    }
    void SetG(uint8_t v) {
        if (g != v) {
            g = v;
        }
    }
    void SetB(uint8_t v) {
        if (b != v) {
            b = v;
        }
    }
    void SetA(uint8_t v) {
        if (a != v) {
            a = v;
        }
    }
    NetVarColor_t& operator=(const NetVarColor_t& src) {
        uint32_t* pSelf = reinterpret_cast<uint32_t*>(this);
        uint32_t raw = *reinterpret_cast<const uint32_t*>(&src);
        if (*pSelf != raw) {
            *pSelf = raw;
        }
        return *this;
    }
};

// ---- 1. CEffectData (0x299fb0, 356 B, sizeof 0x70) ----
struct SchemaHandleInit_t {
    uint32_t m_Index;
    SchemaHandleInit_t() : m_Index(0xffffffffu) {}
};

class CEffectDataBase {
public:
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, int32_t nPathIndex);
};

class CEffectData : public CEffectDataBase {
public:
    CEffectData() {
        m_vAngles.x = 0.0f;
        m_vAngles.y = 0.0f;
        m_vAngles.z = 0.0f;
        m_hEntity = 0xffffffffu;
        m_hOtherEntity = 0xffffffffu;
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

    Vec3Float m_vOrigin;       // +0x08
    Vec3Float m_vStart;        // +0x14
    Vec3Float m_vNormal;       // +0x20
    Vec3Raw m_vAngles;         // +0x2c
    uint32_t m_hEntity;        // +0x38
    uint32_t m_hOtherEntity;   // +0x3c
    float m_flScale;           // +0x40
    float m_flMagnitude;       // +0x44
    float m_flRadius;          // +0x48
    int32_t m_nSurfaceProp;    // +0x4c
    uint64_t m_nEffectIndex;   // +0x50
    uint32_t m_nDamageType;    // +0x58
    uint16_t m_nMaterial;      // +0x5c
    uint16_t m_nHitBox;        // +0x5e
    uint8_t m_nColor;          // +0x60
    uint8_t m_fFlags;          // +0x61
    int8_t m_nAttachmentIndex; // +0x62
    int32_t m_nAttachmentName; // +0x64
    uint16_t m_iEffectName;    // +0x68
    uint8_t m_nExplosionType;  // +0x6a
};
static_assert(offsetof(CEffectData, m_nAttachmentName) == 0x64, "CEffectData::m_nAttachmentName");
static_assert(offsetof(CEffectData, m_nExplosionType) == 0x6a, "CEffectData::m_nExplosionType");
static_assert(sizeof(CEffectData) == 0x70, "CEffectData size");

// ---- 2. TransitioningLayer_t (0x29d900, 416 B, sizeof 0x60) ----
struct NetQuantizedWeight_t {
    float m_flValue;       // +0x00
    const char* m_pszName; // +0x08
    uint16_t m_nEncoder;   // +0x10
    bool m_bRegistered;    // +0x12

    NetQuantizedWeight_t& operator=(const NetQuantizedWeight_t& src) {
        if (m_flValue != src.m_flValue) {
            const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(m_nEncoder);
            float v = src.m_flValue;
            if (v > pRange->m_flHigh) {
                v = pRange->m_flHigh;
            } else if (v < pRange->m_flLow) {
                v = pRange->m_flLow;
            }
            m_flValue = v;
        }
        return *this;
    }
};
static_assert(sizeof(NetQuantizedWeight_t) == 0x18, "NetQuantizedWeight_t size");

struct CNetworkedSequenceOperation {
    CNetworkedSequenceOperation(); // src: client.dll:0x762880
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    NetVarInt32_t m_hSequence;                // +0x08
    NetVarFloat_t m_flPrevCycle;              // +0x0c
    NetVarFloat_t m_flCycle;                  // +0x10
    NetQuantizedWeight_t m_flWeight;          // +0x18
    bool m_bSequenceChangeNetworked;          // +0x30
    bool m_bDiscontinuity;                    // +0x31
    float m_flPrevCycleFromDiscontinuity;     // +0x34
    float m_flPrevCycleForAnimEventDetection; // +0x38
};
static_assert(offsetof(CNetworkedSequenceOperation, m_flWeight) == 0x18, "CNetworkedSequenceOperation::m_flWeight");
static_assert(sizeof(CNetworkedSequenceOperation) == 0x40, "CNetworkedSequenceOperation size");

struct TransitioningLayer_t {
    TransitioningLayer_t() {}
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    CNetworkedSequenceOperation m_op; // +0x08
    float m_flStartAnimTime;          // +0x48
    float m_flStartWeight;            // +0x4c
    float m_flAnimTime;               // +0x50
    int32_t m_nOrder;                 // +0x54
    float m_flPlaybackRate;           // +0x58
    float m_flFadeOutDuration;        // +0x5c
};
static_assert(offsetof(TransitioningLayer_t, m_flStartAnimTime) == 0x48, "TransitioningLayer_t::m_flStartAnimTime");
static_assert(sizeof(TransitioningLayer_t) == 0x60, "TransitioningLayer_t size");

// ---- 3. CGlowSprite (0x30ee90, 664 B, sizeof 0x20) ----
struct StrongMaterialRef_t {
    ResourceHandle_t m_pBinding;
    StrongMaterialRef_t() : m_pBinding(nullptr) {}
    void Release() {
        if (m_pBinding && g_pResourceHandleUtils) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                    m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
            }
            --m_pBinding->m_nRefCount;
            if (g_pResourceHandleUtils && m_pBinding->m_nRefCount == 0) {
                g_pResourceHandleUtils->DeleteResource(m_pBinding);
            }
            m_pBinding = nullptr;
        }
    }
    void CopyFrom(const StrongMaterialRef_t& src) {
        if (m_pBinding) {
            if (g_pResourceHandleUtils) {
                if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                    g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                        m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
                }
                --m_pBinding->m_nRefCount;
                if (g_pResourceHandleUtils && m_pBinding->m_nRefCount == 0) {
                    g_pResourceHandleUtils->DeleteResource(m_pBinding);
                }
                m_pBinding = nullptr;
            }
        }
        m_pBinding = src.m_pBinding;
        if (m_pBinding) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(
                    m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
            }
            _InterlockedIncrement(&m_pBinding->m_nRefCount.m_value);
        }
    }
    ~StrongMaterialRef_t() { Release(); }
    StrongMaterialRef_t& operator=(const StrongMaterialRef_t& src) {
        CopyFrom(src);
        return *this;
    }
};

struct CGlowSprite {
    float m_vColor[3];               // +0x00
    float m_flHorzSize;              // +0x0c
    float m_flVertSize;              // +0x10
    StrongMaterialRef_t m_hMaterial; // +0x18
};
static_assert(offsetof(CGlowSprite, m_hMaterial) == 0x18, "CGlowSprite::m_hMaterial");
static_assert(sizeof(CGlowSprite) == 0x20, "CGlowSprite size");

// ---- 4. CTakeDamageInfo (0x29ec60, 844 B, sizeof 0x98) ----
class CTakeDamageInfo {
public:
    CTakeDamageInfo()
        : m_nDamageTaken(0)
        , m_hInflictor(0xffffffffu)
        , m_hAttacker(0xffffffffu)
        , m_hWeapon(0xffffffffu)
        , m_flDamage(0.0f)
        , m_flMaxDamage(0.0f)
        , m_iDamageCustom(0)
        , m_flBaseDamage(3.402823466e+38f)
        , m_bitsDamageType(0) {
        m_vecDamageForce.x = vec3_origin.x;
        m_vecDamageForce.y = vec3_origin.y;
        m_vecDamageForce.z = vec3_origin.z;
        m_vecDamagePosition.x = vec3_origin.x;
        m_vecDamagePosition.y = vec3_origin.y;
        m_vecDamagePosition.z = vec3_origin.z;
        m_vecReportedPosition.x = vec3_origin.x;
        m_vecReportedPosition.y = vec3_origin.y;
        m_vecReportedPosition.z = vec3_origin.z;
        m_vecDamageDirection.y = 0.0f;
        m_vecDamageDirection.z = 0.0f;
        m_vecDamageDirection.x = 0.0f;
        m_flRadius = 0.0f;
        m_flOriginalDamage = 0.0f;
        m_RadiusTail = 0;
        m_flStabilityDamage = 0.0f;
        m_bitsDotaDamageType = 0;
        m_hScriptInstance = nullptr;
        m_iAmmoType = -1;
        m_bCanBeBlocked = false;
        m_bCanHeadshot = true;
        m_flCombatLogCreditFactor = 1.0f;
        m_nDACGlobalMeterEntity = 0;
        m_bAllowFriendlyFire = true;
    }
    CTakeDamageInfo& operator=(const CTakeDamageInfo& src) {
        if (this != &src) {
            memcpy(this, &src, 0x90);
            void* pCleared = nullptr;
            m_hScriptInstance = pCleared;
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

    Vec3Raw m_vecDamageForce;          // +0x08
    Vec3Raw m_vecDamagePosition;       // +0x14
    Vec3Raw m_vecReportedPosition;     // +0x20
    Vec3Raw m_vecDamageDirection;      // +0x2c
    uint32_t m_hInflictor;             // +0x38
    uint32_t m_hAttacker;              // +0x3c
    uint32_t m_hWeapon;                // +0x40
    float m_flDamage;                  // +0x44
    float m_flMaxDamage;               // +0x48
    float m_flBaseDamage;              // +0x4c
    uint32_t m_bitsDamageType;         // +0x50
    int32_t m_iDamageCustom;           // +0x54
    int32_t m_iAmmoType;               // +0x58
    float m_flRadius;                  // +0x5c
    uint64_t m_RadiusTail;             // +0x60
    float m_flOriginalDamage;          // +0x68
    int32_t m_nDamageTaken;           // +0x6c
    int32_t m_iRecord;                // +0x70
    float m_flStabilityDamage;        // +0x74
    uint32_t m_bitsDotaDamageType;    // +0x78
    uint32_t m_nDotaDamageCategory;   // +0x7c
    float m_flCombatLogCreditFactor;  // +0x80
    int32_t m_nDACGlobalMeterEntity;  // +0x84
    bool m_bAllowFriendlyFire;        // +0x88
    bool m_bCanBeBlocked;             // +0x89
    bool m_bCanHeadshot;              // +0x8a
    void* m_hScriptInstance;          // +0x90
};
static_assert(offsetof(CTakeDamageInfo, m_hScriptInstance) == 0x90, "CTakeDamageInfo::m_hScriptInstance");
static_assert(sizeof(CTakeDamageInfo) == 0x98, "CTakeDamageInfo size");

// ---- 5. CGlowProperty (0x29a860, 876 B, sizeof 0x48) ----
class CGlowProperty;
struct GlowObjectManager_t {
    void* m_pHead0;             // +0x00 guess: opaque CGlowObjectManager prefix
    void* m_pHead1;             // +0x08 guess: opaque CGlowObjectManager prefix
    void* m_pHead2;             // +0x10 guess: opaque CGlowObjectManager prefix
    int32_t m_Count;            // +0x18
    uint32_t m_Align1C;         // +0x1c
    CGlowProperty** m_pEntries; // +0x20

    int Find(CGlowProperty* pProp) const {
        for (int i = 0; i < m_Count; ++i) {
            if (m_pEntries[i] == pProp) {
                return i;
            }
        }
        return -1;
    }
    void FastRemove(int i) {
        if (i != m_Count - 1) {
            m_pEntries[i] = m_pEntries[m_Count - 1];
        }
        --m_Count;
    }
    void RemoveGlowProperty(CGlowProperty* pProp) {
        int i = Find(pProp);
        if (i != -1) {
            FastRemove(i);
        }
    }
};
extern GlowObjectManager_t* g_GlowObjectManager; // src: client.dll:0x11422e0

class CGlowProperty {
public:
    CGlowProperty()
        : m_pHandleA(nullptr)
        , m_pHandleB(nullptr)
        , m_iGlowType{0}
        , m_nGlowRange{0}
        , m_nGlowRangeMin{0}
        , m_glowColorOverride()
        , m_bFlashing{false} {
        m_pOwner = nullptr;
        m_iGlowTeam = -1;
        m_glowColorOverride.Set(GlowColor_t(0, 0, 0, 255));
        m_bGlowing = false;
    }
    ~CGlowProperty() {
        if (m_bGlowing) {
            g_GlowObjectManager->RemoveGlowProperty(this);
            m_bGlowing = false;
        }
        CSceneObject* pB = m_pHandleB;
        m_pHandleB = nullptr;
        if (pB) {
            g_pSceneSystem->DeleteSceneObject(pB);
        }
        CSceneObject* pA = m_pHandleA;
        m_pHandleA = nullptr;
        if (pA) {
            g_pSceneSystem->DeleteSceneObject(pA);
        }
    }
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    float m_fGlowColor[3];               // +0x08
    int32_t m_iGlowTeam;                 // +0x14
    void* m_pOwner;                      // +0x18
    CSceneObject* m_pHandleA;            // +0x20
    CSceneObject* m_pHandleB;            // +0x28
    NetVarInt32DstCmp_t m_iGlowType;     // +0x30
    NetVarInt32DstCmp_t m_nGlowRange;    // +0x34
    NetVarInt32DstCmp_t m_nGlowRangeMin; // +0x38
    NetVarColor_t m_glowColorOverride;   // +0x3c
    NetVarBool_t m_bFlashing;            // +0x40
    bool m_bGlowing;                     // +0x41
};
static_assert(offsetof(CGlowProperty, m_glowColorOverride) == 0x3c, "CGlowProperty::m_glowColorOverride");
static_assert(offsetof(CGlowProperty, m_bGlowing) == 0x41, "CGlowProperty::m_bGlowing");
static_assert(sizeof(CGlowProperty) == 0x48, "CGlowProperty size");

// ---- Explicit template instantiations ----
template void* SchemaClassBindingOps<CEffectData>(int, void*, const void*);
template void* SchemaVirtualValueClassOps<TransitioningLayer_t>(int, void*, const void*);
template void* SchemaClassBindingDeleteOps<CGlowSprite>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOps<CTakeDamageInfo>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOps<CGlowProperty>(int, void*, const void*);
