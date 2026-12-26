// src: RTTI (.?AVCAnimationLayer@@, .?AVNetworkVar_m_op@CAnimationLayer@@,
//      .?AV?$CSchemaUtlVectorManipulator@V?$CUtlVector@VCAnimationLayer@@V?$CUtlMemory@VCAnimationLayer@@H@@@@VCAnimationLayer@@@@)
//      schema CAnimationLayer (sizeof 0xb0) in work/schemas/client.dll.json;
//      str "m_flPlaybackRate"; imp:vstdlib.dll!FindOrCreateQuantizedFloatEncoder,
//      imp:vstdlib.dll!GetQuantizedFloatEncoderByIndex.
// client.dll:0x302190 (405 B): CSchemaUtlVectorManipulator<CUtlVector<CAnimationLayer, CUtlMemory<CAnimationLayer, int>>, CAnimationLayer>::Swap
#include <stddef.h>
#include <stdint.h>

#include "source2/networked_quantized_float.h"

struct CNetworkedSequenceOperation {
    CNetworkedSequenceOperation(); // src: client.dll:0x762880
    virtual void Slot0();
    virtual void Slot1();
    virtual void NotifyFieldChanged(uint32_t nOffset, int32_t nIdx, uint16_t nChain);

    int32_t m_hSequence;
    float m_flPrevCycle;
    float m_flCycle;
    uint32_t m_nCycleFlags;
    uint8_t m_weight[24];
    bool m_bSequenceChangeNetworked;
    bool m_bDiscontinuity;
    uint16_t m_nDiscontinuityFlags;
    float m_flPrevCycleFromDiscontinuity;
    float m_flPrevCycleForAnimEventDetection;
    uint32_t m_nEventDetectFlags;
};
static_assert(sizeof(CNetworkedSequenceOperation) == 0x40, "CNetworkedSequenceOperation size");

class CBaseEntity;
extern CBaseEntity* g_pConstructingEntity; // src: client.dll:0x111afb8

struct CNetworkVarChain {
    CNetworkVarChain(void* pEntity)
        : m_pEntity(nullptr) {
        if (pEntity) {
            m_pEntity = pEntity;
        }
        m_PathIndex = static_cast<int16_t>(-1);
    }
    void* m_pEntity;     // +0x00
    int16_t m_PathIndex; // +0x08
};
static_assert(sizeof(CNetworkVarChain) == 0x10, "CNetworkVarChain size");

struct CAnimLayerQuantizedFloat {
    static float Clamp(float flValue, float flLow, float flHigh) {
        if (flValue > flHigh) {
            return flHigh;
        }
        return (flValue > flLow) ? flValue : flLow;
    }

    CAnimLayerQuantizedFloat(const char* pszName, int nBits, int nFlags, float flLow, float flHigh) {
        uint16_t nEnc = FindOrCreateQuantizedFloatEncoder(true, pszName, nBits, nFlags, flLow, flHigh);
        const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(nEnc);
        m_flValue = Clamp(0.0f, pRange->m_flLow, pRange->m_flHigh);
        m_pszName = nullptr;
        m_nEncoder = nEnc;
        m_bRegistered = false;
        Set(m_flValue);
    }

    void Set(const float& flValue) {
        const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(m_nEncoder);
        m_flValue = Clamp(flValue, pRange->m_flLow, pRange->m_flHigh);
    }

    float m_flValue;       // +0x00
    const char* m_pszName; // +0x08
    uint16_t m_nEncoder;   // +0x10
    bool m_bRegistered;    // +0x12
};
static_assert(sizeof(CAnimLayerQuantizedFloat) == 0x18, "CAnimLayerQuantizedFloat size");

class CAnimationLayer {
public:
    CAnimationLayer()
        : m_chain(g_pConstructingEntity)
        , m_nOrder(0)
        , m_flPlaybackRate("m_flPlaybackRate", 8, 5, -4.0f, 12.0f)
        , m_bLooping(false)
        , m_nNewSequenceParity(0)
        , m_pOwner(nullptr) {
        Reset();
    }
    CAnimationLayer& operator=(const CAnimationLayer& src); // src: client.dll:0x29d0d0
    void Reset(); // src: client.dll:0x5dff10

    virtual void* Schema_DynamicBinding();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, uint16_t nChainIdx);

    CNetworkVarChain m_chain;                  // +0x08
    class NetworkVar_m_op : public CNetworkedSequenceOperation {
    public:
        void NotifyFieldChanged(uint32_t, int32_t, uint16_t) override;
    };
    NetworkVar_m_op m_op;                      // +0x18
    int32_t m_nOrder;                          // +0x58
    CAnimLayerQuantizedFloat m_flPlaybackRate; // +0x60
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
static_assert(sizeof(CAnimationLayer) == 0xb0, "CAnimationLayer size");

template <typename T, typename I>
class CUtlMemory {};

template <typename T, typename A = CUtlMemory<T, int>>
class CUtlVector {
public:
    int32_t m_Size;
    T* m_pMemory;
};

template <typename VecT, typename ElemT>
class CSchemaUtlVectorManipulator {
public:
    virtual void Swap(void* pVec, int i, int j) {
        VecT* v = static_cast<VecT*>(pVec);
        ElemT tmp;
        tmp = v->m_pMemory[i];
        v->m_pMemory[i] = v->m_pMemory[j];
        v->m_pMemory[j] = tmp;
    }
};

// src: client.dll:0x302190 (405 B)
template class CSchemaUtlVectorManipulator<CUtlVector<CAnimationLayer, CUtlMemory<CAnimationLayer, int>>, CAnimationLayer>;
