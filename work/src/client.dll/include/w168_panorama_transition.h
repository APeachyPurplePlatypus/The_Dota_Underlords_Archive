#pragma once
// src: RTTI (.?AVCStylePropertyTransitionProperties@panorama@@, vtable client.dll:0xcc4748, slot 7 client.dll:0xb3eaa0);
//      layout from GetValueAsString: CUtlVector of 0x40-byte entries at +0x10 (property symbol, duration, delay,
//      timing function, four bezier points; P1/P2 printed like the animation entries of w162_panorama_style_strings.h).

#include <float.h>

#include "w162_panorama_style_strings.h"

namespace panorama {

// Style symbol -> property name (name unknown; leaf function, 0xff = invalid, else a 0x108-byte name table entry).
extern const char* FUN_00bae410(const CStyleSymbol& sym); // src: client.dll:0xbae410

static const double k_flUnsetSeconds = FLT_MIN; // guess: name (client.dll:0xcce7b8)

struct TransitionProperties_t { // guess: element name unknown (no RTTI); fields from the transition-* style keys
    CStyleSymbol m_symProperty;    // +0x00 transition-property
    double m_flDuration;           // +0x08 transition-duration
    double m_flDelay;              // +0x10 transition-delay
    uint8_t m_eTimingFunction;     // +0x18 transition-timing-function (6 = cubic-bezier)
    CubicBezierCurve_t m_curve;    // +0x1c cubic-bezier control points (P1, P2 printed)
};
static_assert(offsetof(TransitionProperties_t, m_flDelay) == 0x10, "TransitionProperties_t::m_flDelay");
static_assert(offsetof(TransitionProperties_t, m_curve) == 0x1c, "TransitionProperties_t::m_curve");
static_assert(sizeof(TransitionProperties_t) == 0x40, "TransitionProperties_t size");

class CStylePropertyTransitionProperties : public CStyleProperty {
public:
    CUtlVector<TransitionProperties_t> m_vecTransitions; // +0x10..+0x28

    bool m_bImmediate; // +0x28 str "!immediate" (client.dll:0xb3e3a7)

    void MergeInto(CStyleProperty* pTarget) const;  // vtable slot 1, src: client.dll:0xb3df60; name as for the other style properties
    bool BSetFromString(CStyleSymbol symParsedName, const char* pchString) override; // slot 6, src: client.dll:0xb3e300
    void GetValueAsString(CFmtStr1024* pOut) const; // vtable slot 7, src: client.dll:0xb3eaa0
    void AddEntry(); // src: client.dll:0xb4e740 guess: name; a copy of the last entry, or the defaults
    bool BParseTimingFunctions(StyleTimingFunctionParser_t pfnParse, const char* pchText); // src: client.dll:0xb4eec0 guess: name
    template <class T>
    bool BParseMemberList(T TransitionProperties_t::*pMember, StyleValueParser_t<T> pfnParse, const char* pchText); // guess: name
};
static_assert(offsetof(CStylePropertyTransitionProperties, m_vecTransitions) == 0x10,
              "CStylePropertyTransitionProperties::m_vecTransitions");

// Inline: MergeInto contains it (client.dll:0xb3e050), the parsers call the copy client.dll:0xb4e740.
inline void CStylePropertyTransitionProperties::AddEntry() {
    int i = m_vecTransitions.AddToTail();
    TransitionProperties_t& transition = m_vecTransitions[i];
    if (i == 0) {
        transition.m_eTimingFunction = k_EAnimationTimingFunctionUnset;
        GetTimingFunctionControlPoints(k_EAnimationTimingFunctionUnset, transition.m_curve.m_vecPoints);
        transition.m_flDuration = k_flUnsetSeconds;
        transition.m_flDelay = k_flUnsetSeconds;
    } else {
        transition.m_eTimingFunction = m_vecTransitions[i - 1].m_eTimingFunction;
        const Vector2D* pPoints = m_vecTransitions[i - 1].m_curve.m_vecPoints;
        for (int j = 0; j < 4; j++)
            transition.m_curve.m_vecPoints[j] = pPoints[j];
        transition.m_flDuration = m_vecTransitions[i - 1].m_flDuration;
        transition.m_flDelay = m_vecTransitions[i - 1].m_flDelay;
    }
}

} // namespace panorama
