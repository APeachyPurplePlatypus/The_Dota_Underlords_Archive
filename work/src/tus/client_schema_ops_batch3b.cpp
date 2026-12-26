// src: schema C_BaseFlex::Emphasized_Phoneme (0x2fe580, 368 B),
//      CTimeOfDayDynamicValues (0x27dec0, 420 B),
//      CTimeOfDayDynamicKeys (0x27dcf0, 460 B),
//      SosEditItemInfo_t (0x5bb680, 480 B),
//      CBaseAnimatingEasings_t (0x2f9850, 564 B),
//      CAnimationLayer (0x2f8700, 824 B) in client.dll.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/networked_quantized_float.h"
#include "source2/schemasystem/schema_class_binding.h"

// Minimal CUtlString matching client.dll helpers (0xbf6490 Set, 0xbf6610 IsEqual, 0xaf4d00 Purge, 0xbf7c40 SetDirect)
struct SchemaUtlString_t {
    char* m_pString;
    SchemaUtlString_t() : m_pString(nullptr) {}
    ~SchemaUtlString_t() {
        if (m_pString) {
            Purge();
        }
    }
    void Purge();                                         // src: client.dll:0xaf4d00
    void Set(const char* pValue);                         // src: client.dll:0xbf7c40
    bool IsEqual(const SchemaUtlString_t& other) const;   // src: client.dll:0xbf6610
    SchemaUtlString_t& operator=(const SchemaUtlString_t& src); // src: client.dll:0xbf6490
};
static_assert(sizeof(SchemaUtlString_t) == 8, "SchemaUtlString_t size");

// src: client.dll:0x111afb8 (shared default chain entity pointer)
extern void* g_pDefaultChainEntity;

// ---- 1. C_BaseFlex::Emphasized_Phoneme (0x2fe580, 368 B, sizeof 0x20) ----
namespace C_BaseFlex {
struct Emphasized_Phoneme {
    Emphasized_Phoneme() {
        m_sClassName.m_pString = nullptr;
        m_flUnknown08 = 0;
        m_flUnknown10 = 0;
        m_flAmount = 0.0f;
        m_bRequired = false;
        m_bBasechecked = false;
        m_bValid = false;
    }

    SchemaUtlString_t m_sClassName; // +0x00
    uint64_t m_flUnknown08;         // +0x08 guess: opaque field zeroed in ctor
    uint64_t m_flUnknown10;         // +0x10 guess: opaque field zeroed in ctor
    float m_flAmount;               // +0x18
    bool m_bRequired;               // +0x1c
    bool m_bBasechecked;            // +0x1d
    bool m_bValid;                  // +0x1e
};
static_assert(offsetof(Emphasized_Phoneme, m_flAmount) == 0x18, "Emphasized_Phoneme::m_flAmount");
static_assert(offsetof(Emphasized_Phoneme, m_bValid) == 0x1e, "Emphasized_Phoneme::m_bValid");
static_assert(sizeof(Emphasized_Phoneme) == 0x20, "Emphasized_Phoneme size");
} // namespace C_BaseFlex

// ---- 2. SosEditItemInfo_t (0x5bb680, 480 B, sizeof 0x30) ----
struct SosEditItemInfo_t {
    SosEditItemInfo_t() {
        m_pUserData = nullptr;
    }
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);

    int32_t itemType;               // +0x00
    SchemaUtlString_t itemName;     // +0x08
    SchemaUtlString_t itemTypeName; // +0x10
    void* m_pUserData;              // +0x18 guess: zeroed after itemKVString
    SchemaUtlString_t itemKVString; // +0x20
    int32_t itemPos[2];             // +0x28
};
static_assert(offsetof(SosEditItemInfo_t, itemKVString) == 0x20, "SosEditItemInfo_t::itemKVString");
static_assert(sizeof(SosEditItemInfo_t) == 0x30, "SosEditItemInfo_t size");

inline void SosEditItemInfo_t::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<SosEditItemInfo_t>::s_Fields[0].m_pSchemaType =
        pScope->FindType_DeclaredEnum("SosEditItemType_t");
}

// ---- 3. CTimeOfDayDynamicKeys (0x27dcf0, 460 B, sizeof 0x88) ----
struct TimeOfDayKeyID_t {
    uint64_t m_nID;
    TimeOfDayKeyID_t() : m_nID(0) {}
};

class CTimeOfDayDynamicKeys {
public:
    CTimeOfDayDynamicKeys() {
        Init();
    }
    void Init(); // src: client.dll:0x27b140
    CTimeOfDayDynamicKeys& operator=(const CTimeOfDayDynamicKeys& src) {
        memcpy(m_FloatIDs, src.m_FloatIDs, 0x80);
        return *this;
    }

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0
    virtual void v01();                                   // slot 1
    virtual void v02();                                   // slot 2
    virtual ~CTimeOfDayDynamicKeys();                     // slot 3 (+0x18)

    TimeOfDayKeyID_t m_FloatIDs[8];  // +0x08
    TimeOfDayKeyID_t m_VectorIDs[8]; // +0x48
};
static_assert(offsetof(CTimeOfDayDynamicKeys, m_VectorIDs) == 0x48, "CTimeOfDayDynamicKeys::m_VectorIDs");
static_assert(sizeof(CTimeOfDayDynamicKeys) == 0x88, "CTimeOfDayDynamicKeys size");

// ---- 4. CTimeOfDayDynamicValues (0x27dec0, 420 B, sizeof 0x118) ----
struct TimeOfDayVec3_t {
    float x, y, z;
};
struct TimeOfDayVecArray_t {
    TimeOfDayVecArray_t& operator=(const TimeOfDayVecArray_t& src); // src: client.dll:0x27e070
    TimeOfDayVec3_t m_Data[16];
};

struct CNetworkVarChainerInit {
    CNetworkVarChainerInit() : m_pEntity(nullptr) {
        if (g_pDefaultChainEntity) {
            m_pEntity = g_pDefaultChainEntity;
        }
        m_PathIndex = 0xffffu;
    }
    void* m_pEntity;
    uint16_t m_PathIndex;
};

class CTimeOfDayDynamicValues {
public:
    CTimeOfDayDynamicValues() : m_pChainEntity(nullptr) {
        if (g_pDefaultChainEntity) {
            m_pChainEntity = g_pDefaultChainEntity;
        }
        m_PathIndex = 0xffffu;
        m_bUsed = false;
        Init();
    }
    void Init(); // src: client.dll:0x27b980
    CTimeOfDayDynamicValues& operator=(const CTimeOfDayDynamicValues& src) {
        if (src.m_pChainEntity != m_pChainEntity) {
            m_pChainEntity = src.m_pChainEntity;
        }
        m_PathIndex = src.m_PathIndex;
        if (m_bUsed != src.m_bUsed) {
            m_bUsed = src.m_bUsed;
        }
        memcpy(m_Floats, src.m_Floats, sizeof(m_Floats));
        m_Vectors = src.m_Vectors;
        return *this;
    }

    virtual ~CTimeOfDayDynamicValues(); // slot 0

    void* m_pChainEntity;          // +0x08
    uint16_t m_PathIndex;          // +0x10
    bool m_bUsed;                  // +0x12
    float m_Floats[16];            // +0x14
    TimeOfDayVecArray_t m_Vectors; // +0x54
    uint32_t m_Tail114;            // +0x114
};
static_assert(offsetof(CTimeOfDayDynamicValues, m_Floats) == 0x14, "CTimeOfDayDynamicValues::m_Floats");
static_assert(offsetof(CTimeOfDayDynamicValues, m_Vectors) == 0x54, "CTimeOfDayDynamicValues::m_Vectors");
static_assert(sizeof(CTimeOfDayDynamicValues) == 0x118, "CTimeOfDayDynamicValues size");

// ---- 5. CBaseAnimatingEasings_t (0x2f9850, 564 B, sizeof 0x38) ----
struct EasingCurveBase_t {
    float m_flCurveParams[6];
    void Init(float flParam); // src: client.dll:0xae41b0
};

class CBaseAnimatingEasingFloatBase_t {
public:
    CBaseAnimatingEasingFloatBase_t() {
        SchemaUtlString_t tmp;
        tmp.Set(nullptr);
        char* pNew = tmp.m_pString;
        if (m_sName.m_pString) {
            m_sName.Purge();
        }
        m_sName.m_pString = pNew;
        tmp.m_pString = nullptr;
        m_Curve.Init(5.0f);
    }
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    SchemaUtlString_t m_sName; // +0x08
    EasingCurveBase_t m_Curve; // +0x10
};

class CBaseAnimatingEasingFloat_t : public CBaseAnimatingEasingFloatBase_t {
public:
    CBaseAnimatingEasingFloat_t() : m_flScale(1.0f) {}
    CBaseAnimatingEasingFloat_t& operator=(const CBaseAnimatingEasingFloat_t& src) {
        if (!m_sName.IsEqual(src.m_sName)) {
            m_sName = src.m_sName;
        }
        memcpy(&m_Curve, &src.m_Curve, sizeof(m_Curve));
        if (src.m_flScale != m_flScale) {
            m_flScale = src.m_flScale;
        }
        return *this;
    }

    float m_flScale; // +0x28
};
static_assert(sizeof(CBaseAnimatingEasingFloat_t) == 0x30, "CBaseAnimatingEasingFloat_t size");

class CBaseAnimatingEasings_t {
public:
    CBaseAnimatingEasings_t() {}
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);

    CBaseAnimatingEasingFloat_t m_IKMasterBlendAmountEasing; // +0x08
};
static_assert(sizeof(CBaseAnimatingEasings_t) == 0x38, "CBaseAnimatingEasings_t size");

inline void CBaseAnimatingEasings_t::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CBaseAnimatingEasings_t>::s_Fields[0].m_pSchemaType =
        pScope->FindType_DeclaredClass("CBaseAnimatingEasingFloat_t");
}

// ---- 6. CAnimationLayer (0x2f8700, 824 B, sizeof 0xb0) ----
struct CNetworkedSequenceOperationBase {
    CNetworkedSequenceOperationBase(); // src: client.dll:0x762880
    virtual void SeqOpV0();
    int32_t m_hSequence;                     // +0x08
    float m_flPrevCycle;                     // +0x0c
    float m_flCycle;                         // +0x10
    uint32_t m_nCycleFlags;                  // +0x14
    float m_flWeightValue;                   // +0x18
    uint32_t m_nWeightScale;                 // +0x1c
    uint64_t m_nWeightMeta;                  // +0x20
    uint16_t m_nWeightEncoderIdx;            // +0x28
    uint16_t m_nWeightFlags;                 // +0x2a
    uint32_t m_nWeightExtra;                 // +0x2c
    bool m_bSequenceChangeNetworked;         // +0x30
    bool m_bDiscontinuity;                   // +0x31
    uint16_t m_nDiscontinuityFlags;          // +0x32
    float m_flPrevCycleFromDiscontinuity;    // +0x34
    float m_flPrevCycleForAnimEventDetection;// +0x38
    uint32_t m_nEventDetectFlags;            // +0x3c
};
static_assert(sizeof(CNetworkedSequenceOperationBase) == 0x40, "CNetworkedSequenceOperationBase size");

struct CAnimLayerSeqOp : public CNetworkedSequenceOperationBase {
    virtual void SeqOpV0() override;
};

class CAnimationLayer {
public:
    CAnimationLayer()
        : m_Chainer()
        , m_nOrder(0)
        , m_flPlaybackRate("m_flPlaybackRate", 8, 5, -4.0f, 12.0f) {
        m_flPlaybackRate.Set(m_flPlaybackRate.m_flValue);
        m_bLooping = false;
        m_nNewSequenceParity = 0;
        m_pOwner = nullptr;
        Init();
    }
    ~CAnimationLayer() {}
    void Init();                                          // src: client.dll:0x5dff10
    CAnimationLayer& operator=(const CAnimationLayer& src); // src: client.dll:0x29d0d0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    CNetworkVarChainerInit m_Chainer;          // +0x08
    CAnimLayerSeqOp m_op;                      // +0x18
    int32_t m_nOrder;                          // +0x58
    CNetworkedQuantizedFloat m_flPlaybackRate; // +0x60
    bool m_bLooping;                           // +0x78
    int32_t m_nNewSequenceParity;              // +0x7c
    int32_t m_nFlags;                          // +0x80
    bool m_bSequenceFinished;                  // +0x84
    float m_flKillRate;                        // +0x88
    float m_flKillDelay;                       // +0x8c
    float m_flLayerAnimtime;                   // +0x90
    float m_flLayerFadeOuttime;                // +0x94
    int32_t m_nActivity;                       // +0x98
    int32_t m_nPriority;                       // +0x9c
    float m_flLastEventCycle;                  // +0xa0
    float m_flLastAccess;                      // +0xa4
    void* m_pOwner;                            // +0xa8
};
static_assert(offsetof(CAnimationLayer, m_op) == 0x18, "CAnimationLayer::m_op");
static_assert(offsetof(CAnimationLayer, m_flPlaybackRate) == 0x60, "CAnimationLayer::m_flPlaybackRate");
static_assert(offsetof(CAnimationLayer, m_pOwner) == 0xa8, "CAnimationLayer::m_pOwner");
static_assert(sizeof(CAnimationLayer) == 0xb0, "CAnimationLayer size");

inline void CAnimationLayer::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CAnimationLayer>::s_Fields[2].m_pSchemaType =
        pScope->FindType_Atomic("CNetworkedQuantizedFloat", sizeof(CNetworkedQuantizedFloat), alignof(CNetworkedQuantizedFloat));
}

// ---- Explicit template instantiations ----
template void* SchemaClassBindingDeleteOps<C_BaseFlex::Emphasized_Phoneme>(int, void*, const void*);
template void* SchemaClassBindingDeleteOpsWithFieldTypes<SosEditItemInfo_t>(int, void*, const void*);
template void* SchemaClassBindingDeleteOps<CTimeOfDayDynamicKeys>(int, void*, const void*);
template void* SchemaClassBindingDeleteOps<CTimeOfDayDynamicValues>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CBaseAnimatingEasings_t>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CAnimationLayer>(int, void*, const void*);
