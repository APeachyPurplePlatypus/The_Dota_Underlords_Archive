#pragma once
// src: RTTI (.?AVCStylePropertyClip@panorama@@ in client.dll; layout from CStylePropertyClip::GetValueAsString,
//      client.dll:0xb4a970: rect flag +0x10, four lengths +0x14..+0x34, radial flag +0x34, centre +0x38/+0x40,
//      angles +0x48/+0x4c).
// More panorama style properties with their string method, on top of w162_panorama_border.h (tier1 CFmtStr1024
// buffer, frozen CStyleProperty base).

#include "w162_panorama_border.h"
#include "../../../include/source2/panorama/panorama_types.h"

namespace panorama {

// Appends a float style value (name unknown).
extern void FUN_00b324e0(CFmtStr1024* pOut, float flValue); // src: client.dll:0xb324e0

class CStylePropertyClip : public CStyleProperty {
public:
    bool m_bRect;               // +0x10 guess: rect( ) clip set
    CStyleLength m_RectLeft;    // +0x14 guess: printed last in rect( top, right, bottom, left )
    CStyleLength m_RectTop;     // +0x1c
    CStyleLength m_RectRight;   // +0x24
    CStyleLength m_RectBottom;  // +0x2c
    bool m_bRadial;             // +0x34 guess: radial( ) clip set
    CStyleLength m_CenterX;     // +0x38
    CStyleLength m_CenterY;     // +0x40
    float m_flStartAngle;       // +0x48
    float m_flSweepAngle;       // +0x4c

    void GetValueAsString(CFmtStr1024* pOut) const; // vtable slot 7, src: client.dll:0xb4a970
};
static_assert(offsetof(CStylePropertyClip, m_RectLeft) == 0x14, "CStylePropertyClip::m_RectLeft");
static_assert(offsetof(CStylePropertyClip, m_bRadial) == 0x34, "CStylePropertyClip::m_bRadial");
static_assert(offsetof(CStylePropertyClip, m_flSweepAngle) == 0x4c, "CStylePropertyClip::m_flSweepAngle");

} // namespace panorama

// src: RTTI (.?AVCStylePropertyBackgroundImage@panorama@@); one background-image layer, layout as asserted in the
//      frozen work/include/source2/panorama_style_bgimage.h (declared here only up to the last member the string
//      method reads; do not include together with that header).
namespace panorama {

struct CBackgroundImagePosition {
    uint8_t m_ePosXOrigin; // +0x00
    CStyleLength m_PosX;   // +0x04
    uint8_t m_ePosYOrigin; // +0x0c
    CStyleLength m_PosY;   // +0x10
};
static_assert(sizeof(CBackgroundImagePosition) == 0x18, "CBackgroundImagePosition size");

struct CBackgroundImageRepeat {
    uint8_t m_eX; // +0x00
    uint8_t m_eY; // +0x01
};

struct CBackgroundImageLayer {
    const char* m_pszUrl;                // +0x00
    int32_t m_nLoadState;                // +0x08 (0 unset, 1 none, else url)
    CBackgroundImagePosition m_Position; // +0x0c..+0x24
    bool m_bSizeCoverOrContain;          // +0x24
    CStyleLength m_Width;                // +0x28
    CStyleLength m_Height;               // +0x30
    CBackgroundImageRepeat m_Repeat;     // +0x38

    void GetValueAsString(CFmtStr1024* pOut) const; // src: client.dll:0xb541a0
};
static_assert(offsetof(CBackgroundImageLayer, m_Position) == 0x0c, "CBackgroundImageLayer::m_Position");
static_assert(offsetof(CBackgroundImageLayer, m_Width) == 0x28, "CBackgroundImageLayer::m_Width");
static_assert(offsetof(CBackgroundImageLayer, m_Repeat) == 0x38, "CBackgroundImageLayer::m_Repeat");

// Background helpers (names unknown).
extern void FUN_00b339e0(CFmtStr1024* pOut, const char* pszUrl);                                 // src: client.dll:0xb339e0
extern void FUN_00b54430(const CBackgroundImagePosition* pPosition, CFmtStr1024* pOut);          // src: client.dll:0xb54430
extern const char* FUN_00b3d350(uint8_t eRepeat);                                                // src: client.dll:0xb3d350

} // namespace panorama

// src: RTTI (.?AVCStylePropertyImageShadow@panorama@@); layout from GetValueAsString (client.dll:0xb49c80) and the
//      parser (client.dll:0xb49b20, sets +0x10). Text form: offset-x offset-y blur strength colour.
namespace panorama {

// Appends a plain float style value (name unknown).
extern void FUN_00b32f70(CFmtStr1024* pOut, float flValue); // src: client.dll:0xb32f70

class CStylePropertyImageShadow : public CStyleProperty {
public:
    bool m_bSet;                  // +0x10 guess: set by the parser
    CStyleLength m_HorizOffset;   // +0x14
    CStyleLength m_VertOffset;    // +0x1c
    CStyleLength m_BlurRadius;    // +0x24
    float m_flStrength;           // +0x2c
    CStyleColor m_Color;          // +0x30

    void GetValueAsString(CFmtStr1024* pOut) const; // vtable slot 7, src: client.dll:0xb49c80
};
static_assert(offsetof(CStylePropertyImageShadow, m_HorizOffset) == 0x14, "CStylePropertyImageShadow::m_HorizOffset");
static_assert(offsetof(CStylePropertyImageShadow, m_flStrength) == 0x2c, "CStylePropertyImageShadow::m_flStrength");
static_assert(offsetof(CStylePropertyImageShadow, m_Color) == 0x30, "CStylePropertyImageShadow::m_Color");

} // namespace panorama

// src: RTTI (.?AVCStylePropertyPosition@panorama@@, .?AVCStylePropertyContextMenuPosition@panorama@@,
//      .?AVCStylePropertyExitSound@panorama@@); layouts as in the frozen panorama_style_props_p19.h /
//      panorama_style_p16.h (not included here).
#include "../../../include/source2/tier1/utlvector.h"
#include "../../../include/source2/tier1/utlstring.h"

namespace panorama {

class CStylePropertyPosition : public CStyleProperty {
public:
    CStyleLength m_X; // +0x10
    CStyleLength m_Y; // +0x18
    CStyleLength m_Z; // +0x20

    void GetValueAsString(CFmtStr1024* pOut) const; // vtable slot 7, src: client.dll:0xb462a0
};
static_assert(offsetof(CStylePropertyPosition, m_Z) == 0x20, "CStylePropertyPosition::m_Z");

// Context menu position keyword lookup (name unknown).
extern const char* FUN_00b3d380(uint8_t ePosition); // src: client.dll:0xb3d380

class CStylePropertyContextMenuPosition : public CStyleProperty {
public:
    uint8_t m_ePosition[4]; // +0x10..+0x14 guess: one keyword per entry, space separated

    void GetValueAsString(CFmtStr1024* pOut) const; // vtable slot 7, src: client.dll:0xb48660
};
static_assert(offsetof(CStylePropertyContextMenuPosition, m_ePosition) == 0x10, "CStylePropertyContextMenuPosition::m_ePosition");

class CStylePropertyExitSound : public CStyleProperty {
public:
    CUtlVector<CUtlString> m_vecSounds; // +0x10..+0x28

    void GetValueAsString(CFmtStr1024* pOut) const; // vtable slot 7, src: client.dll:0xb4a0d0
};
static_assert(offsetof(CStylePropertyExitSound, m_vecSounds) == 0x10, "CStylePropertyExitSound::m_vecSounds");

} // namespace panorama

// src: RTTI (.?AVCStylePropertyAnimationProperties@panorama@@); layout from GetValueAsString (client.dll:0xb45620)
//      and the per-entry comparison (client.dll:0xb45ca0: 0x48-byte entries, name, duration, timing function,
//      four bezier points, iteration count, direction, delay).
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

// The four control points of a timing function; the points of a cubic-bezier( ) are given by the style itself. guess: name
inline void GetTimingFunctionControlPoints(uint8_t eTimingFunction, Vector2D* pPoints) {
    switch (eTimingFunction) {
    case k_EAnimationTimingFunctionEase:
        pPoints[0] = Vector2D(0.0f, 0.0f);
        pPoints[1] = Vector2D(0.25f, 0.1f);
        pPoints[2] = Vector2D(0.25f, 1.0f);
        pPoints[3] = Vector2D(1.0f, 1.0f);
        break;
    case k_EAnimationTimingFunctionEaseIn:
        pPoints[0] = Vector2D(0.0f, 0.0f);
        pPoints[1] = Vector2D(0.42f, 0.0f);
        pPoints[2] = Vector2D(1.0f, 1.0f);
        pPoints[3] = Vector2D(1.0f, 1.0f);
        break;
    case k_EAnimationTimingFunctionEaseOut:
        pPoints[0] = Vector2D(0.0f, 0.0f);
        pPoints[1] = Vector2D(0.0f, 0.0f);
        pPoints[2] = Vector2D(0.58f, 1.0f);
        pPoints[3] = Vector2D(1.0f, 1.0f);
        break;
    case k_EAnimationTimingFunctionEaseInOut:
        pPoints[0] = Vector2D(0.0f, 0.0f);
        pPoints[1] = Vector2D(0.42f, 0.0f);
        pPoints[2] = Vector2D(0.58f, 1.0f);
        pPoints[3] = Vector2D(1.0f, 1.0f);
        break;
    case k_EAnimationTimingFunctionCubicBezier:
        break;
    default:
        pPoints[0] = Vector2D(0.0f, 0.0f);
        pPoints[1] = Vector2D(0.25f, 0.25f);
        pPoints[2] = Vector2D(0.75f, 0.75f);
        pPoints[3] = Vector2D(1.0f, 1.0f);
        break;
    }
}

struct AnimationProperties_t { // guess: element name unknown (no RTTI); fields from the animation-* style keys
    AnimationProperties_t() { m_symName.m_nId = 0xffff; } // src: client.dll:0xb4e5b7 (a new entry)

    CPanoramaSymbol m_symName;     // +0x00 animation-name
    double m_flDuration;           // +0x08 animation-duration
    uint8_t m_eTimingFunction;     // +0x10 animation-timing-function (6 = cubic-bezier)
    CubicBezierCurve_t m_curve;    // +0x14 cubic-bezier control points (P1, P2 printed)
    float m_flIterationCount;      // +0x34 animation-iteration-count (FLT_MAX = infinite)
    uint8_t m_eDirection;          // +0x38 animation-direction
    double m_flDelay;              // +0x40 animation-delay
};
static_assert(offsetof(AnimationProperties_t, m_curve) == 0x14, "AnimationProperties_t::m_curve");
static_assert(offsetof(AnimationProperties_t, m_flIterationCount) == 0x34, "AnimationProperties_t::m_flIterationCount");
static_assert(offsetof(AnimationProperties_t, m_flDelay) == 0x40, "AnimationProperties_t::m_flDelay");
static_assert(sizeof(AnimationProperties_t) == 0x48, "AnimationProperties_t size");

// Time value and timing-function keyword helpers (names unknown).
extern void FUN_00b33330(CFmtStr1024* pOut, float flSeconds);  // src: client.dll:0xb33330
extern const char* FUN_00b3d320(int eTimingFunction);          // src: client.dll:0xb3d320 (keyword table lookup on an int)

// Reads one value and moves the text pointer behind it; guess: name
template <class T>
using StyleValueParser_t = bool (*)(T* pValue, const char* pchText, const char** ppchEnd);

// Reads a timing function and its four control points. guess: name
typedef bool (*StyleTimingFunctionParser_t)(uint8_t* peTimingFunction, CubicBezierCurve_t* pCurve, const char* pchText, const char** ppchEnd);

class CStylePropertyAnimationProperties : public CStyleProperty {
public:
    CUtlVector<AnimationProperties_t> m_vecAnimations; // +0x10..+0x28
    bool m_bNone;                                      // +0x28 guess: "none" set explicitly

    void MergeInto(CStyleProperty* pTarget) const;  // vtable slot 1, src: client.dll:0xb44d60; name as for the other style properties
    bool BSetFromString(CStyleSymbol symParsedName, const char* pchString) override; // slot 6, src: client.dll:0xb44f30
    void GetValueAsString(CFmtStr1024* pOut) const; // vtable slot 7, src: client.dll:0xb45620
    bool BParseTimingFunctions(StyleTimingFunctionParser_t pfnParse, const char* pchText); // src: client.dll:0xb4ec60 guess: name
    void AddEntry(); // src: client.dll:0xb4e4d0 guess: name; a copy of the last entry, or the defaults
    template <class T>
    bool BParseMemberList(T AnimationProperties_t::*pMember, StyleValueParser_t<T> pfnParse, const char* pchText); // guess: name
};
static_assert(offsetof(CStylePropertyAnimationProperties, m_bNone) == 0x28, "CStylePropertyAnimationProperties::m_bNone");

} // namespace panorama
