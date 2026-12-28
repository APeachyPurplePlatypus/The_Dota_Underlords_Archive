#pragma once
// The entry of the panorama style "transition" with its timing function.
// src: CStylePropertyTransitionProperties::GetValueAsString (client.dll:0xb3eaa0), CStylePropertyAnimationProperties (0xb45620,
//      0xb45ca0), CBaseScrollBar::UpdateTransition (0xbab590). Moved from w162_panorama_style_strings.h and
//      w168_panorama_transition.h in work/src/client.dll/include. Include it after the headers that use the global Vector2D.
#include <stddef.h>
#include <stdint.h>
#include "../panorama_style_border.h"

namespace panorama {

struct Vector2D {
    Vector2D() {}
    Vector2D(float fX, float fY) : x(fX), y(fY) {}
    // src: public SDK mathlib/vector2d.h; client.dll:0xb4e910 copies the control points of an entry float by float
    Vector2D(const Vector2D& other) {
        x = other.x;
        y = other.y;
    }
    // src: the members are copied one by one (client.dll:0xb4e6ab, 0xb4e896), as in the public SDK mathlib/vector2d.h
    Vector2D& operator=(const Vector2D& other) {
        x = other.x;
        y = other.y;
        return *this;
    }

    float x, y;
};

// The four control points of a timing function. A class of its own: client.dll:0xb35160 collects them in a CUtlVector with
// elements of 0x20 bytes. guess: names
struct CubicBezierCurve_t {
    CubicBezierCurve_t() {}
    // src: the copy of an entry copies the points one by one (client.dll:0xb4e910); the assignment is the implicit one (0xb4ed0e)
    CubicBezierCurve_t(const CubicBezierCurve_t& other) {
        for (int i = 0; i < 4; i++)
            m_vecPoints[i] = other.m_vecPoints[i];
    }

    Vector2D m_vecPoints[4];
};
static_assert(sizeof(CubicBezierCurve_t) == 0x20, "CubicBezierCurve_t size");

// Timing functions with their curves (client.dll:0xb4e5f8..0xb4e63b). guess: names, after the style keywords of client.dll:0xb3d320
enum EAnimationTimingFunction : uint8_t {
    k_EAnimationTimingFunctionNone = 0,
    k_EAnimationTimingFunctionEase = 1,
    k_EAnimationTimingFunctionEaseIn = 2,
    k_EAnimationTimingFunctionEaseOut = 3,
    k_EAnimationTimingFunctionEaseInOut = 4,
    k_EAnimationTimingFunctionLinear = 5,
    k_EAnimationTimingFunctionCubicBezier = 6,
    k_EAnimationTimingFunctionUnset = 7,
};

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

} // namespace panorama
