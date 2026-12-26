#pragma once
// src: RTTI (.?AVCStyleProperty@panorama@@ and the .?AVCStyleProperty*@panorama@@ classes below, client.dll)
// Local declarations of panorama style property classes for their comparison / merge / default methods,
// which the frozen shared headers do not declare. Base class CStyleProperty is read from the frozen
// panorama_style_border.h. Do not include together with panorama_style_props_p19.h /
// panorama_style_props2_p20.h / tier1_containers.h / mathlib_types.h (same classes, fewer members).
//
// vtable slots used (CStyleProperty, from the client.dll vftables):
//   slot 1  (+0x08) MergeInto(CStyleProperty* pTarget) const  - copy unset values into pTarget
//   slot 9  (+0x48) SetDefaultValue()                        - fill unset values with defaults
//   slot 7  (+0x38) GetValueAsString(CStyleBufferString* pOut) const
//   slot 15 (+0x78) BEquals(const CStyleProperty* pOther) const
// They are declared non-virtual here: the base class only declares slots 0..8.

#include <stddef.h>
#include <stdint.h>
#include <float.h>

#include "../../../include/source2/panorama_style_border.h"

// src: tier1 utlstring.h (CUtlString is a single char* in Source 2); out-of-line members in tier1 utlstring.cpp
class CUtlString {
public:
    const char* Get() const { return m_pString ? m_pString : ""; }
    bool IsEmpty() const { return !m_pString || !m_pString[0]; }
    CUtlString& operator=(const CUtlString& src); // src: client.dll:0xbf6490
    bool operator==(const CUtlString& src) const; // src: client.dll:0xbf6610

    char* m_pString; // +0x00
};
static_assert(sizeof(CUtlString) == 0x08, "CUtlString size");

// src: mathlib vector.h (user-provided constructor: a function-local static Vector is guarded)
class Vector {
public:
    Vector() {}
    Vector(float X, float Y, float Z) { x = X; y = Y; z = Z; }

    float x, y, z;
};
static_assert(sizeof(Vector) == 0x0c, "Vector size");

namespace panorama {

// Unset marker of float style values (FLT_MIN, client.dll .rdata 0xece95c)
#define STYLE_FLOAT_UNSET FLT_MIN

// Font enum value -> CSS keyword lookups (linear table searches; names unknown)
extern const char* FUN_b3d3f0(int nFontStyle);   // src: client.dll:0xb3d3f0 (3-entry table)
extern const char* FUN_b3d420(int nFontWeight);  // src: client.dll:0xb3d420 (8-entry table)
extern const char* FUN_b3d3c0(int nFontVariant); // src: client.dll:0xb3d3c0 (4-entry table)

// ---------------------------------------------------------------------------
// CStylePropertyFont (font-family, font-size, font-style, font-weight)
// ---------------------------------------------------------------------------
class CStylePropertyFont : public CStyleProperty {
public:
    void MergeInto(CStyleProperty* pTarget) const;        // slot 1, src: client.dll:0xb4b850
    void GetValueAsString(CStyleBufferString* pOut) const; // slot 7, src: client.dll:0xb4bfc0
    bool BEquals(const CStyleProperty* pOther) const;     // slot 15, src: client.dll:0xb4c100

    CUtlString m_strFontFamily; // +0x10
    float m_flFontSize;         // +0x18
    int8_t m_eFontStyle;        // +0x1c
    int8_t m_eFontWeight;       // +0x1d
    int8_t m_eFontVariant;      // +0x1e
};
static_assert(offsetof(CStylePropertyFont, m_strFontFamily) == 0x10, "CStylePropertyFont::m_strFontFamily");
static_assert(offsetof(CStylePropertyFont, m_flFontSize) == 0x18, "CStylePropertyFont::m_flFontSize");
static_assert(offsetof(CStylePropertyFont, m_eFontVariant) == 0x1e, "CStylePropertyFont::m_eFontVariant");
static_assert(sizeof(CStylePropertyFont) == 0x20, "CStylePropertyFont size");

// Appends a float formatted through a 32-byte scratch buffer (name unknown)
extern void FUN_b33270(CStyleBufferString* pOut, float flValue); // src: client.dll:0xb33270

// ---------------------------------------------------------------------------
// CStylePropertyUIScale (ui-scale x/y/z, percent / 100)
// ---------------------------------------------------------------------------
class CStylePropertyUIScale : public CStyleProperty {
public:
    static Vector GetDefaultScale() {
        static Vector s_vecDefaultScale(1.0f, 1.0f, 1.0f);
        return s_vecDefaultScale;
    }
    void GetValueAsString(CStyleBufferString* pOut) const; // slot 7, src: client.dll:0xb4b0b0
    void SetDefaultValue(); // slot 9, src: client.dll:0xb4b1c0

    Vector m_vecScale; // +0x10
};
static_assert(offsetof(CStylePropertyUIScale, m_vecScale) == 0x10, "CStylePropertyUIScale::m_vecScale");
static_assert(sizeof(CStylePropertyUIScale) == 0x20, "CStylePropertyUIScale size");

// ---------------------------------------------------------------------------
// CStylePropertyBlurBase (blur / background-blur: "gaussian( h, v, passes )")
// ---------------------------------------------------------------------------
extern void AppendStyleFloat(CStyleBufferString* pOut, float flVal); // src: client.dll:0xb32f70

class CStylePropertyBlurBase : public CStyleProperty {
public:
    void GetValueAsString(CStyleBufferString* pOut) const; // slot 7, src: client.dll:0xb48b90

    float m_flHorizontal; // +0x10
    float m_flVertical;   // +0x14
    float m_flPasses;     // +0x18
};
static_assert(offsetof(CStylePropertyBlurBase, m_flPasses) == 0x18, "CStylePropertyBlurBase::m_flPasses");
static_assert(sizeof(CStylePropertyBlurBase) == 0x20, "CStylePropertyBlurBase size");

} // namespace panorama
