// src: RTTI (.?AVCAnimationLayer@@, .?AVCNetworkedSequenceOperation@@);
//      schema (work/schemas/server.dll.json: CNetworkedSequenceOperation sizeof 0x40, CAnimationLayer sizeof 0xb0);
//      imp:vstdlib.dll!GetQuantizedFloatEncoderByIndex; server.dll:0x6ed720 (671 B).
// Canonical recipe: game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src).
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entities.h"
#include "source2/networked_quantized_float.h"

template <class Type, class Changer>
class CNetworkVarSeq {
public:
    const Type& operator=(const Type val) {
        if (val != m_Value) {
            Changer::NetworkStateChanged(this);
            m_Value = val;
        }
        return m_Value;
    }
    const Type& Get() const { return m_Value; }
    operator const Type&() const { return m_Value; }

protected:
    Type m_Value;
};

#define SEQ_NETVAR(type, name)                                                                               \
    class NetworkVar_##name;                                                                                 \
    friend class NetworkVar_##name;                                                                          \
    class NetworkVar_##name {                                                                                \
    public:                                                                                                  \
        static inline int GetOffset() { return (int)offsetof(ThisClass, name); }                             \
        static inline void NetworkStateChanged(void* ptr, int nArrayIndex = -1,                              \
                                               ChangeAccessorFieldPathIndex_t nPathIndex = ChangeAccessorFieldPathIndex_t()) { \
            ((ThisClass*)(((char*)ptr) - GetOffset()))->NetworkStateChanged(GetOffset(), nArrayIndex, nPathIndex); \
        }                                                                                                    \
    };                                                                                                       \
    CNetworkVarSeq<type, NetworkVar_##name> name

struct CNetworkedSequenceOperation {
    typedef CNetworkedSequenceOperation ThisClass;

    virtual CSchemaClassBinding* Schema_DynamicBinding();
    virtual void SeqOpSlot1();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nPathIdx); // slot 2 (+0x10)

    SEQ_NETVAR(int32_t, m_hSequence);               // +0x08
    SEQ_NETVAR(float, m_flPrevCycle);               // +0x0c
    SEQ_NETVAR(float, m_flCycle);                   // +0x10
    uint32_t m_nCycleFlags;                         // +0x14
    CNetworkedQuantizedFloat m_flWeight;            // +0x18..+0x30
    bool m_bSequenceChangeNetworked;                // +0x30
    bool m_bDiscontinuity;                          // +0x31
    uint16_t m_nDiscontinuityFlags;                 // +0x32
    float m_flPrevCycleFromDiscontinuity;           // +0x34
    float m_flPrevCycleForAnimEventDetection;       // +0x38
    uint32_t m_nEventDetectFlags;                   // +0x3c

    void SetWeight(float flWeight) {
        if (flWeight != m_flWeight.m_flValue) {
            NetworkStateChanged(offsetof(CNetworkedSequenceOperation, m_flWeight), -1, ChangeAccessorFieldPathIndex_t());
            const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(m_flWeight.m_nEncoder);
            float flClamped = pRange->m_flHigh;
            if (flWeight <= flClamped) {
                flClamped = flWeight;
                if (flClamped < pRange->m_flLow) {
                    flClamped = pRange->m_flLow;
                }
            }
            m_flWeight.m_flValue = flClamped;
        }
    }
};
static_assert(offsetof(CNetworkedSequenceOperation, m_hSequence) == 0x08, "m_hSequence");
static_assert(offsetof(CNetworkedSequenceOperation, m_flPrevCycle) == 0x0c, "m_flPrevCycle");
static_assert(offsetof(CNetworkedSequenceOperation, m_flCycle) == 0x10, "m_flCycle");
static_assert(offsetof(CNetworkedSequenceOperation, m_flWeight) == 0x18, "m_flWeight");
static_assert(sizeof(CNetworkedSequenceOperation) == 0x40, "CNetworkedSequenceOperation size");

struct CSequenceOpLocal {
    int32_t m_hSequence;
    float m_flPrevCycle;
    float m_flCycle;
    float m_flWeight;

    CSequenceOpLocal(const CNetworkedSequenceOperation& op)
        : m_hSequence(op.m_hSequence.Get())
        , m_flPrevCycle(op.m_flPrevCycle.Get())
        , m_flCycle(op.m_flCycle.Get())
        , m_flWeight(op.m_flWeight.m_flValue) {}
};

class CAnimationLayer {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    void NotifyChainEntity(uint32_t nOffset) {
        if (m_pChainEntity && !(m_pChainEntity->m_pEntity->m_flags & 0x400)) {
            ChangeAccessorFieldPathIndex_t pathIndex = m_PathIndex;
            if (static_cast<int16_t>(pathIndex.m_Value) != -1) {
                m_pChainEntity->NetworkStateChanged(nOffset, -1, pathIndex);
            }
        }
    }

    void SetOrderField(int32_t nOrder) {
        if (m_nOrder != nOrder) {
            NotifyChainEntity(offsetof(CAnimationLayer, m_nOrder));
            m_nOrder = nOrder;
        }
    }

    void SetLoopingField(bool bLooping) {
        if (m_bLooping != bLooping) {
            NotifyChainEntity(offsetof(CAnimationLayer, m_bLooping));
            m_bLooping = bLooping;
        }
    }

    void SetPlaybackRate(float flRate) {
        if (flRate != m_flPlaybackRate.m_flValue) {
            NotifyChainEntity(offsetof(CAnimationLayer, m_flPlaybackRate));
            const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(m_flPlaybackRate.m_nEncoder);
            float flClamped = (flRate > pRange->m_flHigh) ? pRange->m_flHigh
                            : ((flRate < pRange->m_flLow) ? pRange->m_flLow : flRate);
            m_flPlaybackRate.m_flValue = flClamped;
        }
    }

    CBaseEntity* m_pChainEntity;                     // +0x08
    ChangeAccessorFieldPathIndex_t m_PathIndex;      // +0x10
    CNetworkedSequenceOperation m_op;                // +0x18..+0x58
    int32_t m_nOrder;                                // +0x58
    CNetworkedQuantizedFloat m_flPlaybackRate;       // +0x60..+0x78
    bool m_bLooping;                                 // +0x78
    int32_t m_nNewSequenceParity;                    // +0x7c
    int32_t m_nFlags;                                // +0x80
    bool m_bSequenceFinished;                        // +0x84
    float m_flKillRate;                              // +0x88
    float m_flKillDelay;                             // +0x8c
    float m_flLayerAnimtime;                         // +0x90
    float m_flLayerFadeOuttime;                      // +0x94
    int32_t m_nActivity;                             // +0x98
    int32_t m_nPriority;                             // +0x9c
    float m_flLastEventCycle;                        // +0xa0
    float m_flLastAccess;                            // +0xa4
    CSkeletonAnimationController* m_pOwner;          // +0xa8

    // src: guess - CAnimationLayer::CopyFrom (server.dll:0x6ed720, 671 B)
    void CopyFrom(const CAnimationLayer& other);
};
static_assert(offsetof(CAnimationLayer, m_op) == 0x18, "CAnimationLayer::m_op");
static_assert(offsetof(CAnimationLayer, m_nOrder) == 0x58, "CAnimationLayer::m_nOrder");
static_assert(offsetof(CAnimationLayer, m_flPlaybackRate) == 0x60, "CAnimationLayer::m_flPlaybackRate");
static_assert(offsetof(CAnimationLayer, m_bLooping) == 0x78, "CAnimationLayer::m_bLooping");
static_assert(offsetof(CAnimationLayer, m_nFlags) == 0x80, "CAnimationLayer::m_nFlags");
static_assert(offsetof(CAnimationLayer, m_pOwner) == 0xa8, "CAnimationLayer::m_pOwner");
static_assert(sizeof(CAnimationLayer) == 0xb0, "CAnimationLayer size");

// server.dll:0x6ed720 (671 B)
void CAnimationLayer::CopyFrom(const CAnimationLayer& other) {
    CSequenceOpLocal op(m_op);

    int32_t hSeq = other.m_op.m_hSequence.Get();
    if (hSeq != op.m_hSequence) {
        op.m_hSequence = hSeq;
    }
    op.m_flPrevCycle = 0.0f;
    op.m_flCycle = 0.0f;

    float flCycle = other.m_op.m_flCycle.Get();
    if (flCycle != op.m_flCycle) {
        op.m_flCycle = flCycle;
    }
    float flPrevCycle = other.m_op.m_flPrevCycle.Get();
    if (flPrevCycle != op.m_flPrevCycle) {
        op.m_flPrevCycle = flPrevCycle;
    }
    float flWeight = other.m_op.m_flWeight.m_flValue;
    if (op.m_flWeight != flWeight) {
        op.m_flWeight = flWeight;
    }

    SetOrderField(other.m_nOrder);
    m_nFlags = other.m_nFlags;
    m_bSequenceFinished = other.m_bSequenceFinished;
    SetLoopingField(other.m_bLooping);
    SetPlaybackRate(other.m_flPlaybackRate.m_flValue);

    m_flKillRate = other.m_flKillRate;
    m_flKillDelay = other.m_flKillDelay;
    m_flLayerAnimtime = other.m_flLayerAnimtime;
    m_flLayerFadeOuttime = other.m_flLayerFadeOuttime;
    m_nActivity = other.m_nActivity;
    m_nPriority = other.m_nPriority;
    m_flLastEventCycle = other.m_flLastEventCycle;
    m_flLastAccess = other.m_flLastAccess;

    m_op.m_flPrevCycle = op.m_flPrevCycle;
    m_op.m_flCycle = op.m_flCycle;
    m_op.m_hSequence = op.m_hSequence;
    float flW = op.m_flWeight;
    m_op.SetWeight(flW);
}
