// src: RTTI (.?AVCAnimationLayer@@, .?AVCNetworkedSequenceOperation@@);
//      schema (work/schemas/server.dll.json: CNetworkedSequenceOperation sizeof 0x40, CAnimationLayer sizeof 0xb0);
//      imp:vstdlib.dll!GetQuantizedFloatEncoderByIndex; server.dll:0x6ed5b0 (354 B)
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"
#include "source2/networked_quantized_float.h"

class CBaseAnimatingOverlay;

// Minimal server entity virtual interface (slots match work/include/source2/server_entities.h)
class CBaseEntity : public CEntityInstance {
public:
    virtual void EntSlot2(); virtual void EntSlot3(); virtual void EntSlot4(); virtual void EntSlot5();
    virtual void EntSlot6(); virtual void EntSlot7(); virtual void EntSlot8(); virtual void EntSlot9();
    virtual void EntSlot10(); virtual void EntSlot11(); virtual void EntSlot12(); virtual void EntSlot13();
    virtual void EntSlot14(); virtual void EntSlot15(); virtual void EntSlot16(); virtual void EntSlot17();
    virtual void EntSlot18(); virtual void EntSlot19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 20 (+0xa0)
    virtual void EntSlot21(); virtual void EntSlot22(); virtual void EntSlot23(); virtual void EntSlot24();
    virtual void EntSlot25(); virtual void EntSlot26(); virtual void EntSlot27(); virtual void EntSlot28();
    virtual void EntSlot29(); virtual void EntSlot30(); virtual void EntSlot31(); virtual void EntSlot32();
    virtual void EntSlot33(); virtual void EntSlot34(); virtual void EntSlot35(); virtual void EntSlot36();
    virtual void EntSlot37(); virtual void EntSlot38(); virtual void EntSlot39(); virtual void EntSlot40();
    virtual void EntSlot41(); virtual void EntSlot42(); virtual void EntSlot43(); virtual void EntSlot44();
    virtual CBaseAnimatingOverlay* GetBaseAnimatingOverlay(); // src: guess - slot 45 (+0x168)
};

class CBaseAnimatingOverlay : public CBaseEntity {
public:
    virtual void OverlaySlot46(); virtual void OverlaySlot47(); virtual void OverlaySlot48(); virtual void OverlaySlot49();
    virtual void OverlaySlot50(); virtual void OverlaySlot51(); virtual void OverlaySlot52(); virtual void OverlaySlot53();
    virtual void OverlaySlot54(); virtual void OverlaySlot55(); virtual void OverlaySlot56(); virtual void OverlaySlot57();
    virtual void OverlaySlot58(); virtual void OverlaySlot59(); virtual void OverlaySlot60(); virtual void OverlaySlot61();
    virtual void OverlaySlot62(); virtual void OverlaySlot63(); virtual void OverlaySlot64(); virtual void OverlaySlot65();
    virtual void OverlaySlot66(); virtual void OverlaySlot67(); virtual void OverlaySlot68(); virtual void OverlaySlot69();
    virtual void OverlaySlot70(); virtual void OverlaySlot71(); virtual void OverlaySlot72(); virtual void OverlaySlot73();
    virtual void OverlaySlot74(); virtual void OverlaySlot75(); virtual void OverlaySlot76(); virtual void OverlaySlot77();
    virtual void OverlaySlot78(); virtual void OverlaySlot79(); virtual void OverlaySlot80(); virtual void OverlaySlot81();
    virtual void OverlaySlot82(); virtual void OverlaySlot83(); virtual void OverlaySlot84(); virtual void OverlaySlot85();
    virtual void OverlaySlot86(); virtual void OverlaySlot87(); virtual void OverlaySlot88(); virtual void OverlaySlot89();
    virtual void OverlaySlot90(); virtual void OverlaySlot91(); virtual void OverlaySlot92(); virtual void OverlaySlot93();
    virtual void OverlaySlot94(); virtual void OverlaySlot95(); virtual void OverlaySlot96(); virtual void OverlaySlot97();
    virtual void OverlaySlot98(); virtual void OverlaySlot99(); virtual void OverlaySlot100(); virtual void OverlaySlot101();
    virtual void OverlaySlot102(); virtual void OverlaySlot103(); virtual void OverlaySlot104(); virtual void OverlaySlot105();
    virtual void OverlaySlot106(); virtual void OverlaySlot107(); virtual void OverlaySlot108(); virtual void OverlaySlot109();
    virtual void OverlaySlot110(); virtual void OverlaySlot111(); virtual void OverlaySlot112(); virtual void OverlaySlot113();
    virtual void OverlaySlot114(); virtual void OverlaySlot115(); virtual void OverlaySlot116(); virtual void OverlaySlot117();
    virtual void OverlaySlot118(); virtual void OverlaySlot119(); virtual void OverlaySlot120(); virtual void OverlaySlot121();
    virtual void OverlaySlot122(); virtual void OverlaySlot123(); virtual void OverlaySlot124(); virtual void OverlaySlot125();
    virtual void OverlaySlot126(); virtual void OverlaySlot127(); virtual void OverlaySlot128(); virtual void OverlaySlot129();
    virtual void OverlaySlot130(); virtual void OverlaySlot131(); virtual void OverlaySlot132(); virtual void OverlaySlot133();
    virtual void OverlaySlot134(); virtual void OverlaySlot135(); virtual void OverlaySlot136(); virtual void OverlaySlot137();
    virtual void OverlaySlot138(); virtual void OverlaySlot139(); virtual void OverlaySlot140(); virtual void OverlaySlot141();
    virtual void OverlaySlot142(); virtual void OverlaySlot143(); virtual void OverlaySlot144(); virtual void OverlaySlot145();
    virtual void OverlaySlot146(); virtual void OverlaySlot147(); virtual void OverlaySlot148(); virtual void OverlaySlot149();
    virtual void OverlaySlot150(); virtual void OverlaySlot151(); virtual void OverlaySlot152(); virtual void OverlaySlot153();
    virtual void OverlaySlot154(); virtual void OverlaySlot155(); virtual void OverlaySlot156(); virtual void OverlaySlot157();
    virtual void OverlaySlot158(); virtual void OverlaySlot159(); virtual void OverlaySlot160(); virtual void OverlaySlot161();
    virtual void OverlaySlot162(); virtual void OverlaySlot163(); virtual void OverlaySlot164(); virtual void OverlaySlot165();
    virtual void OverlaySlot166(); virtual void OverlaySlot167(); virtual void OverlaySlot168(); virtual void OverlaySlot169();
    virtual void OverlaySlot170(); virtual void OverlaySlot171(); virtual void OverlaySlot172(); virtual void OverlaySlot173();
    virtual void OverlaySlot174(); virtual void OverlaySlot175(); virtual void OverlaySlot176(); virtual void OverlaySlot177();
    virtual void OverlaySlot178(); virtual void OverlaySlot179(); virtual void OverlaySlot180(); virtual void OverlaySlot181();
    virtual void OverlaySlot182(); virtual void OverlaySlot183(); virtual void OverlaySlot184(); virtual void OverlaySlot185();
    virtual void OverlaySlot186(); virtual void OverlaySlot187(); virtual void OverlaySlot188(); virtual void OverlaySlot189();
    virtual void OverlaySlot190(); virtual void OverlaySlot191(); virtual void OverlaySlot192(); virtual void OverlaySlot193();
    virtual void OverlaySlot194(); virtual void OverlaySlot195(); virtual void OverlaySlot196(); virtual void OverlaySlot197();
    virtual void OverlaySlot198(); virtual void OverlaySlot199(); virtual void OverlaySlot200(); virtual void OverlaySlot201();
    virtual void OverlaySlot202(); virtual void OverlaySlot203(); virtual void OverlaySlot204(); virtual void OverlaySlot205();
    virtual void OverlaySlot206(); virtual void OverlaySlot207(); virtual void OverlaySlot208(); virtual void OverlaySlot209();
    virtual void OverlaySlot210(); virtual void OverlaySlot211(); virtual void OverlaySlot212(); virtual void OverlaySlot213();
    virtual void OverlaySlot214(); virtual void OverlaySlot215(); virtual void OverlaySlot216(); virtual void OverlaySlot217();
    virtual void OverlaySlot218(); virtual void OverlaySlot219(); virtual void OverlaySlot220(); virtual void OverlaySlot221();
    virtual void OverlaySlot222(); virtual void OverlaySlot223(); virtual void OverlaySlot224(); virtual void OverlaySlot225();
    virtual void OverlaySlot226(); virtual void OverlaySlot227(); virtual void OverlaySlot228(); virtual void OverlaySlot229();
    virtual void OverlaySlot230(); virtual void OverlaySlot231(); virtual void OverlaySlot232(); virtual void OverlaySlot233();
    virtual void OverlaySlot234(); virtual void OverlaySlot235(); virtual void OverlaySlot236(); virtual void OverlaySlot237();
    virtual void OverlaySlot238(); virtual void OverlaySlot239(); virtual void OverlaySlot240(); virtual void OverlaySlot241();
    virtual void OverlaySlot242(); virtual void OverlaySlot243(); virtual void OverlaySlot244(); virtual void OverlaySlot245();
    virtual void OverlaySlot246(); virtual void OverlaySlot247(); virtual void OverlaySlot248(); virtual void OverlaySlot249();
    virtual void OverlaySlot250(); virtual void OverlaySlot251(); virtual void OverlaySlot252(); virtual void OverlaySlot253();
    virtual void OverlaySlot254(); virtual void OverlaySlot255(); virtual void OverlaySlot256(); virtual void OverlaySlot257();
    virtual void OverlaySlot258(); virtual void OverlaySlot259();
    virtual void OnAnimationLayerRemoved(int32_t nOrder); // src: guess - slot 260 (+0x820)
};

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
            float flClamped = (flWeight > pRange->m_flHigh) ? pRange->m_flHigh
                            : ((pRange->m_flLow > flWeight) ? pRange->m_flLow : flWeight);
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

    // src: guess - CAnimationLayer::SetWeight (server.dll:0x6ed5b0)
    void SetWeight(float flWeight, int32_t nFlags);
};
static_assert(offsetof(CAnimationLayer, m_op) == 0x18, "CAnimationLayer::m_op");
static_assert(offsetof(CAnimationLayer, m_nOrder) == 0x58, "CAnimationLayer::m_nOrder");
static_assert(offsetof(CAnimationLayer, m_nFlags) == 0x80, "CAnimationLayer::m_nFlags");
static_assert(offsetof(CAnimationLayer, m_pOwner) == 0xa8, "CAnimationLayer::m_pOwner");
static_assert(sizeof(CAnimationLayer) == 0xb0, "CAnimationLayer size");

void CAnimationLayer::SetWeight(float flWeight, int32_t nFlags) {
    if (!nFlags && m_pOwner && m_pOwner->m_pSkeletonInstance) {
        float flOldWeight = m_op.m_flWeight.m_flValue;
        if (flOldWeight != flWeight && m_nOrder != 15) {
            if (flOldWeight == 0.0f || flWeight == 0.0f) {
                m_pOwner->m_pSkeletonInstance->InvalidateRecursive(0x50);
                if (m_pOwner && m_pOwner->m_pSkeletonInstance && m_pOwner->m_pSkeletonInstance->m_pOwner) {
                    CBaseEntity* pEnt = static_cast<CBaseEntity*>(m_pOwner->m_pSkeletonInstance->m_pOwner);
                    CBaseAnimatingOverlay* pOverlay = pEnt->GetBaseAnimatingOverlay();
                    if (pOverlay) {
                        pOverlay->OnAnimationLayerRemoved(m_nOrder);
                    }
                }
            } else {
                m_pOwner->m_pSkeletonInstance->InvalidateRecursive(0x10);
            }
        }
    }

    CSequenceOpLocal op(m_op);
    if (op.m_flWeight != flWeight) {
        op.m_flWeight = flWeight;
    }
    m_op.m_flPrevCycle = op.m_flPrevCycle;
    m_op.m_flCycle = op.m_flCycle;
    m_op.m_hSequence = op.m_hSequence;
    m_op.SetWeight(op.m_flWeight);
}
