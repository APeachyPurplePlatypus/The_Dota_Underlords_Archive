#pragma once
// src: RTTI (.?AVCStyleProperty*@panorama@@ across 18 frozen Panorama style property classes in client.dll);
//      imp:tier0.dll!_V_strnicmp_fast, tier0.dll!V_stricmp_fast;
//      str "nowrap", "normal", "alpha-only", "visible", "collapse", ", ", " ";
//      verified against client.dll:0xb436f0..0xb4cbd0 (SetDefaultValue, BParseProperty, Merge, BEquals, GetValueAsString).
// Standalone Source 2 Panorama CSS style property operations header
// (reads frozen panorama_style_border.h, panorama_style_props_p19.h, panorama_style_p16.h,
//  panorama_style_p18.h, and panorama_style_opacitymask.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_border.h"
#include "source2/panorama_style_props_p19.h"
#include "source2/panorama_style_p18.h"
#include "source2/panorama_style_opacitymask.h"

extern "C" {
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: imp:tier0.dll!_V_strnicmp_fast
}

namespace panorama {

// Style property parse / format / copy helpers (src: client.dll:0xb32f70..0xb4eaf0, 0xbf6610)
extern void AppendStyleFloat(CStyleBufferString* pOut, float flVal);                                                    // src: client.dll:0xb32f70
extern uint8_t BParseStyleBlur(float* pPasses, float* pHoriz, float* pVert, const char* pszText, const char** ppEnd);      // src: client.dll:0xb38990
extern bool BParseStyleLengthPair(CStyleLength* pX, CStyleLength* pY, const char* pszText, const char** ppEnd, float flDefault); // src: client.dll:0xb395e0
extern bool BParseStyleLengthWithDefault(CStyleLength* pOut, const char* pszText, const char** ppEnd, float flDefault); // src: client.dll:0xb39b00
extern int8_t ParseTextDecorationEnum(const char* pszText);                                                             // src: client.dll:0xb3cdd0
extern int8_t ParseTextDecorationStyleEnum(const char* pszText);                                                        // src: client.dll:0xb3ce40
extern int8_t ParseTextTransformEnum(const char* pszText);                                                              // src: client.dll:0xb3ceb0
extern void CopyFillBrushCollection(CStyleColorBrush* pDst, const CStyleColorBrush* pSrc);                              // src: client.dll:0xb4e2b0
extern bool BStyleStringEquals(const CStyleUtlString* pA, const CStyleUtlString* pB);                                   // src: client.dll:0xbf6610

// ---------------------------------------------------------------------------
// Derived operation helpers on frozen CStyleProperty* classes (zero ODR dupes)
// ---------------------------------------------------------------------------

class CStylePropertyTextureSampleModeOps : public CStylePropertyTextureSampleMode {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb436f0 (29 B, exact-refs)
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb47f10 (127 B)
};

class CStylePropertyWhiteSpaceOps : public CStylePropertyWhiteSpace {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb43710 (127 B)
};

class CStylePropertyLineHeightOps : public CStylePropertyLineHeight {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb43900 (29 B, exact-refs)
};

class CStylePropertyHeightOps : public CStylePropertyHeight {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb43ba0 (39 B, exact-refs)
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb44020 (53 B)
};

class CStylePropertyWidthOps : public CStylePropertyWidth {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb43d50 (53 B)
};

class CStylePropertyMinHeightOps : public CStylePropertyMinHeight {
public:
    void Merge(CStylePropertyMinHeightOps* pTarget) const;               // src: client.dll:0xb44100 (74 B, exact-refs)
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb44150 (56 B)
};

class CStylePropertyVisibleOps : public CStylePropertyVisible {
public:
    virtual void v13(); // slots 0 to 12 are in CStyleProperty
    virtual void v14();
    virtual bool BEquals(const CStyleProperty* pOther) const;            // slot 15 (+0x78)

    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb44670 (107 B, exact-refs)
    bool BIsVisibleOrDiffers(const CStyleProperty* pOther) const;        // src: client.dll:0xb44780 (38 B, exact-refs)
};

class CStylePropertyPerspectiveOps : public CStylePropertyPerspective {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb479f0 (32 B, exact-refs)
};

class CStylePropertyContrastOps : public CStylePropertyContrast {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb47ed0 (32 B, exact-refs)
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb48090 (31 B)
};

class CStylePropertyBrightnessOps : public CStylePropertyBrightness {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb48070 (32 B, exact-refs)
};

class CStylePropertyScale2DCenteredOps : public CStylePropertyScale2DCentered {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb482c0 (39 B, exact-refs)
    void GetValueAsString(CStyleBufferString* pOut) const;               // src: client.dll:0xb48510 (135 B)
};

class CStylePropertyBackgroundBlurOps : public CStylePropertyBackgroundBlur {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb48ac0 (38 B, exact-refs)
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb48b50 (49 B)
};

class CStylePropertyContextMenuArrowPositionOps : public CStylePropertyContextMenuArrowPosition {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb48e10 (46 B)
    void GetValueAsString(CStyleBufferString* pOut) const;               // src: client.dll:0xb48e40 (129 B)
};

class CStylePropertyExitSoundOps : public CStylePropertyExitSound {
public:
    bool BEquals(const CStylePropertyExitSoundOps* pOther) const;        // src: client.dll:0xb4a190 (122 B)
};

class CStylePropertyTextLetterSpacingOps : public CStylePropertyTextLetterSpacing {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb4b3d0 (29 B, exact-refs)
};

class CStylePropertyOverflowOps : public CStylePropertyOverflow {
public:
    void FormatAxisValue(CStyleBufferString* pOut, const uint8_t* pAxis) const; // src: client.dll:0xb4eaf0

    void SetDefaultValue();                                              // src: client.dll:0xb4b5f0 (29 B, exact-refs)
    void GetValueAsString(CStyleBufferString* pOut) const;               // src: client.dll:0xb4b7b0 (129 B)
};

class CStylePropertyTextDecorationOps : public CStylePropertyTextDecoration {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb4c410 (50 B)
};

class CStylePropertyTextDecorationStyleOps : public CStylePropertyTextDecorationStyle {
public:
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb4c4c0 (50 B)
};

class CStylePropertyTextTransformOps : public CStylePropertyTextTransform {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb4c3f0 (28 B, exact-refs)
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);  // src: client.dll:0xb4c570 (50 B)
};

class CStylePropertyForegroundColorOps : public CStylePropertyForegroundColor {
public:
    void Merge(CStylePropertyForegroundColorOps* pTarget) const;         // src: client.dll:0xb4c740 (72 B)
};

class CStylePropertyTransform3DOps : public CStylePropertyTransform3D {
public:
    void SetDefaultValue();                                              // src: client.dll:0xb4cbd0 (29 B, exact-refs)
};

} // namespace panorama
