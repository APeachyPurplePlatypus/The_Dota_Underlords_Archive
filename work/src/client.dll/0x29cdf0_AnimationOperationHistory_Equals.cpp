// src: RTTI (.?AVAnimationOperationHistory_t@@ in ?$CInterpolatedVarArrayProceduralUsingOwnerLerp@VAnimationOperationHistory_t@@$03VC_BaseAnimatingController@@);
//      imp:tier0.dll!V_frexpf; disasm client.dll:0x2a2bc0 (default ctor layout, sizeof 0x1c)
// client.dll:0x29cdf0 (722 B) - AnimationOperationHistory_t::operator==
#include <math.h>
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) float V_frexpf(float x, int* exp); // src: imp:tier0.dll!V_frexpf

// forceinline: Source SDK mathlib FORCEINLINE relative float comparison, inlined 3x in client.dll:0x29cdf0
static __forceinline bool CloseEnough(float a, float b, float flTolerance = 0.001f) {
    int nExpA;
    int nExpB;
    float flMantA = V_frexpf(a, &nExpA);
    float flMantB = V_frexpf(b, &nExpB);
    if (nExpA > nExpB) {
        if (nExpA <= -18)
            return true;
        flMantB /= static_cast<float>(1ULL << (nExpA - nExpB));
    } else if (nExpA < nExpB) {
        if (nExpB <= -18)
            return true;
        flMantA /= static_cast<float>(1ULL << (nExpB - nExpA));
    } else if (nExpA == nExpB) {
        if (nExpA <= -18)
            return true;
    }
    return fabsf(flMantA - flMantB) <= flTolerance;
}

class AnimationOperationHistory_t {
public:
    bool operator==(const AnimationOperationHistory_t& rhs) const; // src: client.dll:0x29cdf0

    int32_t m_hSequence;         // +0x00 (default -1)
    float m_flCycle;             // +0x04 (default 0.0f)
    float m_flPlaybackRate;      // +0x08 (default 0.0f)
    int32_t m_nFlags;            // +0x0c (default 3)
    float m_flDuration;          // +0x10 (default 0.0f)
    int32_t m_nSequenceParity;   // +0x14 (default 0)
    uint16_t m_nOperationId;     // +0x18 (default 0)
    bool m_bActive;              // +0x1a (default false)
};
static_assert(sizeof(AnimationOperationHistory_t) == 0x1c, "AnimationOperationHistory_t size");

bool AnimationOperationHistory_t::operator==(const AnimationOperationHistory_t& rhs) const {
    return rhs.m_hSequence == m_hSequence
        && m_nOperationId == rhs.m_nOperationId
        && m_nSequenceParity == rhs.m_nSequenceParity
        && CloseEnough(m_flCycle, rhs.m_flCycle, 0.001f)
        && CloseEnough(m_flPlaybackRate, rhs.m_flPlaybackRate, 0.001f)
        && CloseEnough(m_flDuration, rhs.m_flDuration, 0.001f);
}
