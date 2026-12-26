// src: schema CBaseAnimatingEasings_t (0x2f9850, 564 B),
//      CAnimationLayer (0x2f8700, 824 B) in client.dll.

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/networked_quantized_float.h"
#include "source2/schemasystem/schema_class_binding.h"

struct SchemaUtlString_t {
    char* m_pString;
    SchemaUtlString_t() : m_pString(nullptr) {}
    explicit SchemaUtlString_t(const char* pValue) : m_pString(nullptr) {
        Set(pValue);
    }
    ~SchemaUtlString_t() {
        if (m_pString) {
            Purge();
        }
    }
    SchemaUtlString_t& operator=(SchemaUtlString_t&& src) {
        char* pNew = src.m_pString;
        if (m_pString) {
            Purge();
        }
        m_pString = pNew;
        src.m_pString = nullptr;
        return *this;
    }
    void Purge();                                              // src: client.dll:0xaf4d00
    void Set(const char* pValue);                              // src: client.dll:0xbf7c40
    bool IsEqual(const SchemaUtlString_t& other) const;        // src: client.dll:0xbf6610
    SchemaUtlString_t& operator=(const SchemaUtlString_t& src); // src: client.dll:0xbf6490
};
static_assert(sizeof(SchemaUtlString_t) == 8, "SchemaUtlString_t size");

// src: client.dll:0x111afb8 (shared default chain entity pointer)
extern void* g_pDefaultChainEntity;

// ---- 1. CBaseAnimatingEasings_t (0x2f9850, 564 B, sizeof 0x38) ----
struct EasingCurveBase_t {
    float m_flCurveParams[6];
    void Init(float flParam); // src: client.dll:0xae41b0
};

struct CBaseAnimatingEasingFloat_t {
    CBaseAnimatingEasingFloat_t() : m_sName() {
        m_sName = SchemaUtlString_t(nullptr);
        m_Curve.Init(5.0f);
    }
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    SchemaUtlString_t m_sName; // +0x08
    EasingCurveBase_t m_Curve; // +0x10
};

struct CBaseAnimatingEasings_t {
    class NetworkVar_m_IKMasterBlendAmountEasing : public CBaseAnimatingEasingFloat_t {
    public:
        NetworkVar_m_IKMasterBlendAmountEasing() : m_flScale(1.0f) {}
        NetworkVar_m_IKMasterBlendAmountEasing& operator=(const NetworkVar_m_IKMasterBlendAmountEasing& src) {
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
    static_assert(sizeof(NetworkVar_m_IKMasterBlendAmountEasing) == 0x30, "NetworkVar_m_IKMasterBlendAmountEasing size");

    CBaseAnimatingEasings_t() {}
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);

    NetworkVar_m_IKMasterBlendAmountEasing m_IKMasterBlendAmountEasing; // +0x08
};
static_assert(sizeof(CBaseAnimatingEasings_t) == 0x38, "CBaseAnimatingEasings_t size");

inline void CBaseAnimatingEasings_t::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CBaseAnimatingEasings_t>::s_Fields[0].m_pSchemaType =
        pScope->FindType_DeclaredClass("CBaseAnimatingEasingFloat_t");
}

// ---- 2. CAnimationLayer (0x2f8700, 824 B, sizeof 0xb0) ----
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

struct AnimLayerQuantFloat_t {
    AnimLayerQuantFloat_t(const char* pszName, int nBits, int nFlags, float flLow, float flHigh)
        : m_flValue(0.0f), m_pszName(nullptr), m_nEncoder(0xffff), m_bRegistered(false) {
        m_nEncoder = FindOrCreateQuantizedFloatEncoder(true, pszName, nBits, nFlags, flLow, flHigh);
        const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(m_nEncoder);
        m_flValue = CNetworkedQuantizedFloat::Clamp(m_flValue, pRange->m_flLow, pRange->m_flHigh);
    }
    void Set(const float& flValue) {
        const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(m_nEncoder);
        if (flValue > pRange->m_flHigh) {
            m_flValue = pRange->m_flHigh;
        } else {
            m_flValue = (flValue > pRange->m_flLow) ? flValue : pRange->m_flLow;
        }
    }
    float m_flValue;       // +0x00
    const char* m_pszName; // +0x08
    uint16_t m_nEncoder;   // +0x10
    bool m_bRegistered;    // +0x12
};
static_assert(sizeof(AnimLayerQuantFloat_t) == 0x18, "AnimLayerQuantFloat_t size");

class CAnimationLayer {
public:
    CAnimationLayer()
        : m_pChainEntity(nullptr)
        , m_PathIndex(-1)
        , m_op()
        , m_nOrder(0)
        , m_flPlaybackRate("m_flPlaybackRate", 8, 5, -4.0f, 12.0f) {
        if (g_pDefaultChainEntity) {
            m_pChainEntity = g_pDefaultChainEntity;
        }
        m_flPlaybackRate.Set(m_flPlaybackRate.m_flValue);
        m_bLooping = false;
        m_nNewSequenceParity = 0;
        m_pOwner = nullptr;
        Init();
    }
    ~CAnimationLayer() {}
    void Init();                                            // src: client.dll:0x5dff10
    CAnimationLayer& operator=(const CAnimationLayer& src); // src: client.dll:0x29d0d0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    void* m_pChainEntity;                      // +0x08
    int16_t m_PathIndex;                       // +0x10
    CAnimLayerSeqOp m_op;                      // +0x18
    int32_t m_nOrder;                          // +0x58
    AnimLayerQuantFloat_t m_flPlaybackRate;    // +0x60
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

template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CBaseAnimatingEasings_t>(int, void*, const void*);
template void* SchemaVirtualValueClassDeleteOpsWithFieldTypes<CAnimationLayer>(int, void*, const void*);
