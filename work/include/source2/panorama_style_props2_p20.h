#pragma once
// src: RTTI (.?AVCStylePropertyBoxShadow@panorama@@, .?AVCStylePropertyTextShadow@panorama@@,
//            .?AVCStylePropertyFont@panorama@@ in client.dll);
//      verified against client.dll:0xb48f60, 0xb498d0 (Merge [exact-refs]),
//      0xb4fff0..0xb5291b (Create, Clone, EnsureTransitionCapacity).
// Standalone Source 2 Panorama CSS style property factory, clone, merge & transition vector declarations
// (reads frozen panorama_style_p16.h, panorama_style_border.h, panorama_style_props_p19.h, and
//  panorama_style_p18.h 100% read-only; zero frozen-header edits, zero opaque filler, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"
#include "source2/panorama_style_p18.h"

namespace panorama {

// Style property symbols (src: client.dll .data 0x1122115..0x1122ba2)
extern CStyleSymbol g_SymTextShadow;            // src: client.dll:0x1122583
extern CStyleSymbol g_SymFont;                  // src: client.dll:0x1122582
extern CStyleSymbol g_SymHeight;                // src: client.dll:0x1122ba2
extern CStyleSymbol g_SymWidth;                 // src: client.dll:0x11221ac
extern CStyleSymbol g_SymTransformOrigin;       // src: client.dll:0x1122115

// Fixed-size memory pool for CStylePropertyWidth (src: client.dll:0x1122cd0, 0xc06d10)
extern CClassMemoryPool<CStylePropertyWidth> g_WidthPropertyPool;

// Copy-constructor helpers for frozen CStylePropertyTransform3D (src: client.dll:0xb4e0c0, 0xb52570)
extern CStyleProperty* CreateStylePropertyTransform3D(); // src: client.dll:0xb52570
extern CStyleProperty* CopyConstructTransform3D(CStyleProperty* pDst, const CStylePropertyTransform3D* pSrc); // src: client.dll:0xb4e0c0

// ---------------------------------------------------------------------------
// 1. CStylePropertyBoxShadow (client.dll:0xb48f60 Merge [exact-refs])
// ---------------------------------------------------------------------------
class CStylePropertyBoxShadow : public CStyleProperty {
public:
    void Merge(CStylePropertyBoxShadow* pTarget) const;       // src: client.dll:0xb48f60 (118 B, exact-refs)

    bool m_bInset;                 // +0x10
    bool m_bFill;                  // +0x11
    bool m_bSet;                   // +0x12
    CStyleLength m_HorizOffset;    // +0x14
    CStyleLength m_VertOffset;     // +0x1c
    CStyleLength m_BlurRadius;     // +0x24
    CStyleLength m_SpreadDistance; // +0x2c
    CStyleColor m_Color;           // +0x34
};
static_assert(offsetof(CStylePropertyBoxShadow, m_HorizOffset) == 0x14, "CStylePropertyBoxShadow::m_HorizOffset");
static_assert(offsetof(CStylePropertyBoxShadow, m_SpreadDistance) == 0x2c, "CStylePropertyBoxShadow::m_SpreadDistance");
static_assert(offsetof(CStylePropertyBoxShadow, m_Color) == 0x34, "CStylePropertyBoxShadow::m_Color");
static_assert(sizeof(CStylePropertyBoxShadow) == 0x38, "CStylePropertyBoxShadow size");

// ---------------------------------------------------------------------------
// 2. CStylePropertyTextShadow (client.dll:0xb52380 Create, 0xb498d0 Merge [exact-refs])
// ---------------------------------------------------------------------------
class CStylePropertyTextShadow : public CStyleProperty {
public:
    CStylePropertyTextShadow() : CStyleProperty(MakeStylePropertyBase(g_SymTextShadow)) {
        CStyleColor defaultColor = { 0x21u, 0x21u, 0x21u, 0x50u };
        m_Color = defaultColor;
        m_bSet = false;
        m_HorizOffset.m_flValue = 0.0f;
        m_HorizOffset.m_eUnits = 1u;
        m_VertOffset.m_flValue = 0.0f;
        m_VertOffset.m_eUnits = 1u;
        m_BlurRadius.m_flValue = 0.0f;
        m_BlurRadius.m_eUnits = 1u;
        m_flStrength = 1.0f;
    }

    static CStyleProperty* Create();                           // src: client.dll:0xb52380 (111 B)
    void Merge(CStylePropertyTextShadow* pTarget) const;       // src: client.dll:0xb498d0 (102 B, exact-refs)

    bool m_bSet;                   // +0x10
    CStyleLength m_HorizOffset;    // +0x14
    CStyleLength m_VertOffset;     // +0x1c
    CStyleLength m_BlurRadius;     // +0x24
    float m_flStrength;            // +0x2c
    CStyleColor m_Color;           // +0x30
};
static_assert(offsetof(CStylePropertyTextShadow, m_HorizOffset) == 0x14, "CStylePropertyTextShadow::m_HorizOffset");
static_assert(offsetof(CStylePropertyTextShadow, m_flStrength) == 0x2c, "CStylePropertyTextShadow::m_flStrength");
static_assert(offsetof(CStylePropertyTextShadow, m_Color) == 0x30, "CStylePropertyTextShadow::m_Color");
static_assert(sizeof(CStylePropertyTextShadow) == 0x38, "CStylePropertyTextShadow size");

// ---------------------------------------------------------------------------
// 3. CStylePropertyFont (client.dll:0xb51b90 Create)
// ---------------------------------------------------------------------------
struct CStyleFontFamilyString {
    char* m_pString; // +0x00

    CStyleFontFamilyString() : m_pString(nullptr) {}
};
static_assert(sizeof(CStyleFontFamilyString) == 0x08, "CStyleFontFamilyString size");

class CStylePropertyFont : public CStyleProperty {
public:
    CStylePropertyFont() : CStyleProperty(MakeStylePropertyBase(g_SymFont)) {
        m_flFontSize = k_flStylePropertyUnset;
        m_eFontStyle = -1;
        m_eFontWeight = -1;
        m_eFontVariant = -1;
    }

    static CStyleProperty* Create(); // src: client.dll:0xb51b90 (78 B)

    CStyleFontFamilyString m_strFontFamily; // +0x10
    float m_flFontSize;                     // +0x18
    int8_t m_eFontStyle;                    // +0x1c
    int8_t m_eFontWeight;                   // +0x1d
    int8_t m_eFontVariant;                  // +0x1e
};
static_assert(offsetof(CStylePropertyFont, m_flFontSize) == 0x18, "CStylePropertyFont::m_flFontSize");
static_assert(offsetof(CStylePropertyFont, m_eFontStyle) == 0x1c, "CStylePropertyFont::m_eFontStyle");
static_assert(sizeof(CStylePropertyFont) == 0x20, "CStylePropertyFont size");

// ---------------------------------------------------------------------------
// 4. CUtlMemory<CStyleTransitionEntry>::EnsureCapacity (client.dll:0xb528b0)
// ---------------------------------------------------------------------------
struct CStyleTransitionEntry {
    CStyleSymbol m_ePropertySym;    // +0x00
    bool m_bActive;                 // +0x01
    uint16_t m_nFlags;              // +0x02
    float m_flDuration;             // +0x04
    float m_flDelay;                // +0x08
    uint32_t m_eTimingFunction;     // +0x0c
    float m_flCubicP1X;             // +0x10
    float m_flCubicP1Y;             // +0x14
    float m_flCubicP2X;             // +0x18
    float m_flCubicP2Y;             // +0x1c
    double m_flStartTime;           // +0x20
    double m_flEndTime;             // +0x28
    void* m_pStartProperty;         // +0x30
    void* m_pEndProperty;           // +0x38
    uint64_t m_nGeneration;         // +0x40
};
static_assert(sizeof(CStyleTransitionEntry) == 0x48, "CStyleTransitionEntry size");

struct CStyleTransitionVector : public CUtlVector<CStyleTransitionEntry, CUtlMemoryFree<CStyleTransitionEntry>> {
    void EnsureTransitionCapacity(int nNum); // src: client.dll:0xb528b0 (107 B)
};
static_assert(sizeof(CStyleTransitionVector) == 0x18, "CStyleTransitionVector size");

// ---------------------------------------------------------------------------
// 5. Real-class Create / Clone factories for frozen CStyleProperty* classes
// ---------------------------------------------------------------------------
CStyleProperty* CreateStylePropertyHeight();                                                  // src: client.dll:0xb51c20 (61 B)
CStyleProperty* CloneStylePropertyHeight(const CStylePropertyHeight* pSrc);                   // src: client.dll:0xb4fff0 (104 B)
CStyleProperty* CreateStylePropertyWidth();                                                   // src: client.dll:0xb52830 (58 B)
CStyleProperty* CloneStylePropertyWidth(const CStylePropertyWidth* pSrc);                     // src: client.dll:0xb51480 (104 B)
CStyleProperty* CreateStylePropertyTransformOrigin();                                         // src: client.dll:0xb52670 (73 B)
CStyleProperty* CloneStylePropertyTransformOrigin(const CStylePropertyTransformOrigin* pSrc); // src: client.dll:0xb510c0 (131 B)
CStyleProperty* CloneStylePropertyTransform3D(const CStylePropertyTransform3D* pSrc);         // src: client.dll:0xb510a0 (30 B)

} // namespace panorama
