#pragma once
// src: schema CSequenceTransitioner2 (0x1d8), TransitioningLayer_t (0x60), CNetworkedSequenceOperation (0x40), member names of
//      the schema; vtables server.dll:0xe2e448, 0xefa4f8 (slot 2 of the operation is the change notification);
//      memberwise copy assignments server.dll:0x3e53a0, 0x3e5220.
// The typed form of these classes with networked members (server_animating_controller.h has them with plain members: not
// together in one source). A source that includes this header defines GAME_DLL first (networkvar.h).
#include "networkvar.h"
#include "networked_quantized_float.h"

class CSchemaClassBinding;
class CBaseAnimatingController;

// guess: name. A quantized float member that reports a change before it stores the value.
template <class Changer>
struct CNetworkedQuantizedFloatMember : public CNetworkedQuantizedFloat {
    CNetworkedQuantizedFloatMember& operator=(const CNetworkedQuantizedFloatMember& src) {
        if (m_flValue != src.m_flValue) {
            Changer::NetworkStateChanged(this);
            const CQuantizedFloatRange* pRange = GetQuantizedFloatEncoderByIndex(m_nEncoder);
            m_flValue = Clamp(src.m_flValue, pRange->m_flLow, pRange->m_flHigh);
        }
        return *this;
    }
};

// guess: a sequence handle type (the integer compare of m_hSequence has its operands the other way round than the floats)
struct HSequence {
    HSequence(int32_t nValue = -1) : m_nValue(nValue) {}
    int32_t m_nValue;
};
inline bool operator!=(const HSequence& a, const HSequence& b) { return b.m_nValue != a.m_nValue; }

struct CNetworkedSequenceOperation {
    typedef CNetworkedSequenceOperation ThisClass;
    CNetworkedSequenceOperation(); // src: server.dll:0x783800
    virtual CSchemaClassBinding* Schema_DynamicBinding();                                                              // slot 0
    virtual void Unk_1();                                                                                              // slot 1
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex); // slot 2

    CNetworkVar(HSequence, m_hSequence); // +0x08
    CNetworkVar(float, m_flPrevCycle); // +0x0c
    CNetworkVar(float, m_flCycle);     // +0x10
    class NetworkVar_m_flWeight {
    public:
        static void NetworkStateChanged(void* pVar) {
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, m_flWeight), ChangeAccessorFieldPathIndex_t());
        }
    };
    CNetworkedQuantizedFloatMember<NetworkVar_m_flWeight> m_flWeight; // +0x18
    bool m_bSequenceChangeNetworked;                                  // +0x30
    bool m_bDiscontinuity;                                            // +0x31
    float m_flPrevCycleFromDiscontinuity;                             // +0x34
    float m_flPrevCycleForAnimEventDetection;                         // +0x38
};
static_assert(sizeof(CNetworkedSequenceOperation) == 0x40, "CNetworkedSequenceOperation size");

struct TransitioningLayer_t {
    virtual CSchemaClassBinding* Schema_DynamicBinding();
    TransitioningLayer_t& operator=(const TransitioningLayer_t& src);

    CNetworkedSequenceOperation m_op; // +0x08
    float m_flStartAnimTime;          // +0x48
    float m_flStartWeight;            // +0x4c
    float m_flAnimTime;               // +0x50
    int32_t m_nOrder;                 // +0x54
    float m_flPlaybackRate;           // +0x58
    float m_flFadeOutDuration;        // +0x5c
};
static_assert(sizeof(TransitioningLayer_t) == 0x60, "TransitioningLayer_t size");

class CSequenceTransitioner2 {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding();
    CSequenceTransitioner2& operator=(const CSequenceTransitioner2& src);

    CNetworkedSequenceOperation m_currentOp;       // +0x08
    float m_flCurrentPlaybackRate;                 // +0x48
    float m_flCurrentAnimTime;                     // +0x4c
    TransitioningLayer_t m_transitioningLayers[4]; // +0x50
    CBaseAnimatingController* m_pOwner;            // +0x1d0
};
static_assert(sizeof(CSequenceTransitioner2) == 0x1d8, "CSequenceTransitioner2 size");
