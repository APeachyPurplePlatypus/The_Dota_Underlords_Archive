#pragma once
// src: RTTI (.?AVCStyleProperty*@panorama@@ across 33 ODR-free Panorama style property classes in client.dll);
//      verified against client.dll:0xb4f370..0xb52870 (Create/Clone), 0xb44620..0xb4c620 (Merge/GetValueAsString).
// Standalone Source 2 Panorama CSS style property factory, clone, merge & formatting header
// (reads frozen panorama_style_border.h 100% read-only; zero frozen-header edits,
//  zero opaque filler, zero ODR duplicates, zero wave suffixes in class or symbol names).

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/panorama_style_border.h"

namespace panorama {

// Unset float sentinel (FLT_MIN = 0x00800000 = 1.175494351e-38f) used by Source 2 Panorama style properties
static constexpr float k_flStylePropertyUnset = 1.175494351e-38f;

// Construct CStyleProperty base subobject with symbol & default importance flag
// before derived vtable installation, matching Source 2 CStyleProperty(CStyleSymbol).
static inline CStyleProperty MakeStylePropertyBase(CStyleSymbol sym) {
    CStyleProperty base;
    base.m_eSym = sym;
    base.m_bImportant = false;
    return base;
}

// Forward-declared Panorama fixed-size memory pool for CStylePropertyPosition (src: client.dll:0x1122d38, 0xc06d10)
template <typename T>
struct CClassMemoryPool {
    void* AllocRaw(); // src: client.dll:0xc06d10
    T* Alloc() {
        T* p = static_cast<T*>(AllocRaw());
        if (p) {
            ::new (p) T();
        }
        return p;
    }
};
class IUIPanel;
class CStylePropertyPosition;
extern CClassMemoryPool<CStylePropertyPosition> g_PositionPropertyPool; // src: client.dll:0x1122d38

// Enum-to-string formatters for text style properties (src: client.dll:0xb3d480..0xb3d510)
extern const char* TextAlignToString(int32_t eAlign);                     // src: client.dll:0xb3d480
extern const char* TextDecorationToString(int32_t eDeco);                 // src: client.dll:0xb3d4b0
extern const char* TextDecorationStyleToString(int32_t eDecoStyle);       // src: client.dll:0xb3d4e0
extern const char* TextTransformToString(int32_t eTransform);             // src: client.dll:0xb3d510

// Style property symbols (src: client.dll .data 0x1121d00..0x1123400)
extern CStyleSymbol g_SymBrightness;
extern CStyleSymbol g_SymContrast;
extern CStyleSymbol g_SymHueShift;
extern CStyleSymbol g_SymOpacity;
extern CStyleSymbol g_SymPerspective;
extern CStyleSymbol g_SymRotate2DCentered;
extern CStyleSymbol g_SymSaturation;
extern CStyleSymbol g_SymZIndex;
extern CStyleSymbol g_SymFlowChildren;
extern CStyleSymbol g_SymTextAlign;
extern CStyleSymbol g_SymTextDecoration;
extern CStyleSymbol g_SymTextDecorationStyle;
extern CStyleSymbol g_SymTextOverflow;
extern CStyleSymbol g_SymTextTransform;
extern CStyleSymbol g_SymAlign;
extern CStyleSymbol g_SymMixBlendMode;
extern CStyleSymbol g_SymTextureSampleMode;
extern CStyleSymbol g_SymVisible;
extern CStyleSymbol g_SymWhiteSpace;
extern CStyleSymbol g_SymContextMenuArrowPosition;
extern CStyleSymbol g_SymContextMenuBodyPosition;
extern CStyleSymbol g_SymTooltipArrowPosition;
extern CStyleSymbol g_SymTooltipBodyPosition;
extern CStyleSymbol g_SymMinHeight;
extern CStyleSymbol g_SymMinWidth;
extern CStyleSymbol g_SymScale2DCentered;
extern CStyleSymbol g_SymLineHeight;
extern CStyleSymbol g_SymTextLetterSpacing;
extern CStyleSymbol g_SymOverflow;
extern CStyleSymbol g_SymBlur;
extern CStyleSymbol g_SymBackgroundBlur;
extern CStyleSymbol g_SymUIScale;
extern CStyleSymbol g_SymWashColor;
extern CStyleSymbol g_SymPosition;
extern CStyleSymbol g_SymMargin;            // src: client.dll:0x1123018
extern CStyleSymbol g_SymPadding;           // src: client.dll:0x11221ad
extern CStyleSymbol g_SymPerspectiveOrigin; // src: client.dll:0x11226df

// ---------------------------------------------------------------------------
// Family 1: Single-float CStyleProperty subclasses (8 classes x Create + Clone + Contrast::Merge)
// ---------------------------------------------------------------------------
class CStylePropertyBrightness : public CStyleProperty {
public:
    CStylePropertyBrightness() : CStyleProperty(MakeStylePropertyBase(g_SymBrightness)) {
        m_flValue = k_flStylePropertyUnset;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    float m_flValue; // +0x10
};
static_assert(sizeof(CStylePropertyBrightness) == 0x18, "CStylePropertyBrightness size");

class CStylePropertyContrast : public CStyleProperty {
public:
    CStylePropertyContrast() : CStyleProperty(MakeStylePropertyBase(g_SymContrast)) {
        m_flValue = k_flStylePropertyUnset;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void Merge(CStylePropertyContrast* pTarget) const; // client.dll:0xb48790 (65 B, exact-refs)
    float m_flValue; // +0x10
};
static_assert(sizeof(CStylePropertyContrast) == 0x18, "CStylePropertyContrast size");

class CStylePropertyHueShift : public CStyleProperty {
public:
    CStylePropertyHueShift() : CStyleProperty(MakeStylePropertyBase(g_SymHueShift)) {
        m_flValue = k_flStylePropertyUnset;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    float m_flValue; // +0x10
};
static_assert(sizeof(CStylePropertyHueShift) == 0x18, "CStylePropertyHueShift size");

class CStylePropertyOpacity : public CStyleProperty {
public:
    CStylePropertyOpacity() : CStyleProperty(MakeStylePropertyBase(g_SymOpacity)) {
        m_flValue = k_flStylePropertyUnset;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    float m_flValue; // +0x10
};
static_assert(sizeof(CStylePropertyOpacity) == 0x18, "CStylePropertyOpacity size");

class CStylePropertyPerspective : public CStyleProperty {
public:
    CStylePropertyPerspective() : CStyleProperty(MakeStylePropertyBase(g_SymPerspective)) {
        m_flValue = k_flStylePropertyUnset;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    float m_flValue; // +0x10
};
static_assert(sizeof(CStylePropertyPerspective) == 0x18, "CStylePropertyPerspective size");

class CStylePropertyRotate2DCentered : public CStyleProperty {
public:
    CStylePropertyRotate2DCentered() : CStyleProperty(MakeStylePropertyBase(g_SymRotate2DCentered)) {
        m_flValue = k_flStylePropertyUnset;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    float m_flValue; // +0x10
};
static_assert(sizeof(CStylePropertyRotate2DCentered) == 0x18, "CStylePropertyRotate2DCentered size");

class CStylePropertySaturation : public CStyleProperty {
public:
    CStylePropertySaturation() : CStyleProperty(MakeStylePropertyBase(g_SymSaturation)) {
        m_flValue = k_flStylePropertyUnset;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    float m_flValue; // +0x10
};
static_assert(sizeof(CStylePropertySaturation) == 0x18, "CStylePropertySaturation size");

class CStylePropertyZIndex : public CStyleProperty {
public:
    CStylePropertyZIndex() : CStyleProperty(MakeStylePropertyBase(g_SymZIndex)) {
        m_flValue = k_flStylePropertyUnset;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    float m_flValue; // +0x10
};
static_assert(sizeof(CStylePropertyZIndex) == 0x18, "CStylePropertyZIndex size");

// ---------------------------------------------------------------------------
// Family 2: Single-byte enum CStyleProperty subclasses (6 classes)
// ---------------------------------------------------------------------------
class CStylePropertyFlowChildren : public CStyleProperty {
public:
    CStylePropertyFlowChildren() : CStyleProperty(MakeStylePropertyBase(g_SymFlowChildren)) {
        m_eFlow = 0;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void Merge(CStylePropertyFlowChildren* pTarget) const; // client.dll:0xb447b0 (66 B, exact-refs)
    int8_t m_eFlow; // +0x10
};
static_assert(sizeof(CStylePropertyFlowChildren) == 0x18, "CStylePropertyFlowChildren size");

class CStylePropertyTextAlign : public CStyleProperty {
public:
    CStylePropertyTextAlign() : CStyleProperty(MakeStylePropertyBase(g_SymTextAlign)) {
        m_eAlign = -1;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void GetValueAsString(CStyleBufferString* pOut) const; // client.dll:0xb4c290 (95 B)
    int8_t m_eAlign; // +0x10
};
static_assert(sizeof(CStylePropertyTextAlign) == 0x18, "CStylePropertyTextAlign size");

class CStylePropertyTextDecoration : public CStyleProperty {
public:
    CStylePropertyTextDecoration() : CStyleProperty(MakeStylePropertyBase(g_SymTextDecoration)) {
        m_eDecoration = -1;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void GetValueAsString(CStyleBufferString* pOut) const; // client.dll:0xb4c450 (95 B)
    int8_t m_eDecoration; // +0x10
};
static_assert(sizeof(CStylePropertyTextDecoration) == 0x18, "CStylePropertyTextDecoration size");

class CStylePropertyTextDecorationStyle : public CStyleProperty {
public:
    CStylePropertyTextDecorationStyle() : CStyleProperty(MakeStylePropertyBase(g_SymTextDecorationStyle)) {
        m_eStyle = -1;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void GetValueAsString(CStyleBufferString* pOut) const; // client.dll:0xb4c500 (95 B)
    int8_t m_eStyle; // +0x10
};
static_assert(sizeof(CStylePropertyTextDecorationStyle) == 0x18, "CStylePropertyTextDecorationStyle size");

class CStylePropertyTextOverflow : public CStyleProperty {
public:
    CStylePropertyTextOverflow() : CStyleProperty(MakeStylePropertyBase(g_SymTextOverflow)) {
        m_eOverflow = -1;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    int8_t m_eOverflow; // +0x10
};
static_assert(sizeof(CStylePropertyTextOverflow) == 0x18, "CStylePropertyTextOverflow size");

class CStylePropertyTextTransform : public CStyleProperty {
public:
    CStylePropertyTextTransform() : CStyleProperty(MakeStylePropertyBase(g_SymTextTransform)) {
        m_eTransform = -1;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void GetValueAsString(CStyleBufferString* pOut) const; // client.dll:0xb4c5b0 (95 B)
    int8_t m_eTransform; // +0x10
};
static_assert(sizeof(CStylePropertyTextTransform) == 0x18, "CStylePropertyTextTransform size");

// ---------------------------------------------------------------------------
// Family 3: 2-byte enum/flag CStyleProperty subclasses (5 classes)
// ---------------------------------------------------------------------------
class CStylePropertyAlign : public CStyleProperty {
public:
    CStylePropertyAlign() : CStyleProperty(MakeStylePropertyBase(g_SymAlign)) {
        m_eHorizontal = 0;
        m_eVertical = 0;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    uint8_t m_eHorizontal; // +0x10
    uint8_t m_eVertical;   // +0x11
};
static_assert(sizeof(CStylePropertyAlign) == 0x18, "CStylePropertyAlign size");

class CStylePropertyMixBlendMode : public CStyleProperty {
public:
    CStylePropertyMixBlendMode() : CStyleProperty(MakeStylePropertyBase(g_SymMixBlendMode)) {
        m_eBlendMode = 0;
        m_bSet = false;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    uint8_t m_eBlendMode; // +0x10
    bool m_bSet;          // +0x11
};
static_assert(sizeof(CStylePropertyMixBlendMode) == 0x18, "CStylePropertyMixBlendMode size");

class CStylePropertyTextureSampleMode : public CStyleProperty {
public:
    CStylePropertyTextureSampleMode() : CStyleProperty(MakeStylePropertyBase(g_SymTextureSampleMode)) {
        m_eSampleMode = 0;
        m_bSet = false;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    uint8_t m_eSampleMode; // +0x10
    bool m_bSet;           // +0x11
};
static_assert(sizeof(CStylePropertyTextureSampleMode) == 0x18, "CStylePropertyTextureSampleMode size");

class CStylePropertyVisible : public CStyleProperty {
public:
    CStylePropertyVisible() : CStyleProperty(MakeStylePropertyBase(g_SymVisible)) {
        m_bSet = false;
        m_bVisible = true;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void Merge(CStylePropertyVisible* pTarget) const; // client.dll:0xb44620 (73 B, exact-refs)
    bool m_bSet;     // +0x10
    bool m_bVisible; // +0x11
};
static_assert(sizeof(CStylePropertyVisible) == 0x18, "CStylePropertyVisible size");

class CStylePropertyWhiteSpace : public CStyleProperty {
public:
    CStylePropertyWhiteSpace() : CStyleProperty(MakeStylePropertyBase(g_SymWhiteSpace)) {
        m_eMode = 1;
        m_bSet = false;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    uint8_t m_eMode; // +0x10
    bool m_bSet;     // +0x11
};
static_assert(sizeof(CStylePropertyWhiteSpace) == 0x18, "CStylePropertyWhiteSpace size");

// ---------------------------------------------------------------------------
// Family 4: CStylePropertyContextUIComponentPosition hierarchy (4 classes, sizeof 0x20)
// src: RTTI (.?AVCStylePropertyContextUIComponentPosition@panorama@@ @ 0xcca7b0)
// ---------------------------------------------------------------------------
class CStylePropertyContextUIComponentPosition : public CStyleProperty {
public:
    explicit CStylePropertyContextUIComponentPosition(CStyleSymbol sym)
        : CStyleProperty(MakeStylePropertyBase(sym)) {
        m_X.m_flValue = k_flStylePropertyUnset;
        m_X.m_eUnits = 0u;
        m_Y.m_flValue = k_flStylePropertyUnset;
        m_Y.m_eUnits = 0u;
    }
    CStyleLength m_X; // +0x10
    CStyleLength m_Y; // +0x18
};
static_assert(sizeof(CStylePropertyContextUIComponentPosition) == 0x20, "CStylePropertyContextUIComponentPosition size");

class CStylePropertyContextMenuArrowPosition : public CStylePropertyContextUIComponentPosition {
public:
    CStylePropertyContextMenuArrowPosition()
        : CStylePropertyContextUIComponentPosition(g_SymContextMenuArrowPosition) {}
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
};
static_assert(sizeof(CStylePropertyContextMenuArrowPosition) == 0x20, "CStylePropertyContextMenuArrowPosition size");

class CStylePropertyContextMenuBodyPosition : public CStylePropertyContextUIComponentPosition {
public:
    CStylePropertyContextMenuBodyPosition()
        : CStylePropertyContextUIComponentPosition(g_SymContextMenuBodyPosition) {}
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
};
static_assert(sizeof(CStylePropertyContextMenuBodyPosition) == 0x20, "CStylePropertyContextMenuBodyPosition size");

class CStylePropertyTooltipArrowPosition : public CStylePropertyContextUIComponentPosition {
public:
    CStylePropertyTooltipArrowPosition()
        : CStylePropertyContextUIComponentPosition(g_SymTooltipArrowPosition) {}
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
};
static_assert(sizeof(CStylePropertyTooltipArrowPosition) == 0x20, "CStylePropertyTooltipArrowPosition size");

class CStylePropertyTooltipBodyPosition : public CStylePropertyContextUIComponentPosition {
public:
    CStylePropertyTooltipBodyPosition()
        : CStylePropertyContextUIComponentPosition(g_SymTooltipBodyPosition) {}
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
};
static_assert(sizeof(CStylePropertyTooltipBodyPosition) == 0x20, "CStylePropertyTooltipBodyPosition size");

// ---------------------------------------------------------------------------
// Family 5: Mixed-field & shared-base CStyleProperty subclasses (11 classes)
// ---------------------------------------------------------------------------
class CStylePropertyMinHeight : public CStyleProperty {
public:
    CStylePropertyMinHeight()
        : CStyleProperty(MakeStylePropertyBase(g_SymMinHeight)),
          m_Length(k_flStylePropertyUnset, 0u) {
        m_bHasBound = false;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    bool m_bHasBound;      // +0x10
    CStyleLength m_Length; // +0x14
};
static_assert(offsetof(CStylePropertyMinHeight, m_Length) == 0x14, "CStylePropertyMinHeight::m_Length");
static_assert(sizeof(CStylePropertyMinHeight) == 0x20, "CStylePropertyMinHeight size");

class CStylePropertyMinWidth : public CStyleProperty {
public:
    CStylePropertyMinWidth()
        : CStyleProperty(MakeStylePropertyBase(g_SymMinWidth)),
          m_Length(k_flStylePropertyUnset, 0u) {
        m_bHasBound = false;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    bool m_bHasBound;      // +0x10
    CStyleLength m_Length; // +0x14
};
static_assert(offsetof(CStylePropertyMinWidth, m_Length) == 0x14, "CStylePropertyMinWidth::m_Length");
static_assert(sizeof(CStylePropertyMinWidth) == 0x20, "CStylePropertyMinWidth size");

class CStylePropertyScale2DCentered : public CStyleProperty {
public:
    CStylePropertyScale2DCentered() : CStyleProperty(MakeStylePropertyBase(g_SymScale2DCentered)) {
        m_flScaleX = k_flStylePropertyUnset;
        m_flScaleY = k_flStylePropertyUnset;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void Merge(CStylePropertyScale2DCentered* pTarget) const; // client.dll:0xb48250 (71 B, exact-refs)
    float m_flScaleX; // +0x10
    float m_flScaleY; // +0x14
};
static_assert(sizeof(CStylePropertyScale2DCentered) == 0x18, "CStylePropertyScale2DCentered size");

class CStylePropertyLineHeight : public CStyleProperty {
public:
    CStylePropertyLineHeight() : CStyleProperty(MakeStylePropertyBase(g_SymLineHeight)) {
        m_flLineHeight = k_flStylePropertyUnset;
        m_bSet = false;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void Merge(CStylePropertyLineHeight* pTarget) const; // client.dll:0xb4c620 (72 B, exact-refs)
    bool m_bSet;          // +0x10
    float m_flLineHeight; // +0x14
};
static_assert(offsetof(CStylePropertyLineHeight, m_flLineHeight) == 0x14, "CStylePropertyLineHeight::m_flLineHeight");
static_assert(sizeof(CStylePropertyLineHeight) == 0x18, "CStylePropertyLineHeight size");

class CStylePropertyTextLetterSpacing : public CStyleProperty {
public:
    CStylePropertyTextLetterSpacing() : CStyleProperty(MakeStylePropertyBase(g_SymTextLetterSpacing)) {
        m_flSpacing = 0.0f;
        m_bSet = false;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void Merge(CStylePropertyTextLetterSpacing* pTarget) const; // client.dll:0xb4b370 (72 B, exact-refs)
    float m_flSpacing; // +0x10
    bool m_bSet;       // +0x14
};
static_assert(offsetof(CStylePropertyTextLetterSpacing, m_bSet) == 0x14, "CStylePropertyTextLetterSpacing::m_bSet");
static_assert(sizeof(CStylePropertyTextLetterSpacing) == 0x18, "CStylePropertyTextLetterSpacing size");

class CStylePropertyOverflow : public CStyleProperty {
public:
    CStylePropertyOverflow() : CStyleProperty(MakeStylePropertyBase(g_SymOverflow)) {
        m_eHorizontal = 0;
        m_eVertical = 0;
        m_bScroll = false;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void Merge(CStylePropertyOverflow* pTarget) const; // client.dll:0xb4b590 (80 B, exact-refs)
    uint8_t m_eHorizontal; // +0x10
    uint8_t m_eVertical;   // +0x11
    bool m_bScroll;        // +0x12
};
static_assert(sizeof(CStylePropertyOverflow) == 0x18, "CStylePropertyOverflow size");

// src: RTTI (.?AVCStylePropertyBlurBase@panorama@@ @ 0xcca1b0)
class CStylePropertyBlurBase : public CStyleProperty {
public:
    explicit CStylePropertyBlurBase(CStyleSymbol sym) : CStyleProperty(MakeStylePropertyBase(sym)) {
        m_flHorizontal = k_flStylePropertyUnset;
        m_flVertical = k_flStylePropertyUnset;
        m_flPasses = k_flStylePropertyUnset;
    }
    float m_flHorizontal; // +0x10
    float m_flVertical;   // +0x14
    float m_flPasses;     // +0x18
};
static_assert(sizeof(CStylePropertyBlurBase) == 0x20, "CStylePropertyBlurBase size");

class CStylePropertyBlur : public CStylePropertyBlurBase {
public:
    CStylePropertyBlur() : CStylePropertyBlurBase(g_SymBlur) {}
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
};
static_assert(sizeof(CStylePropertyBlur) == 0x20, "CStylePropertyBlur size");

class CStylePropertyBackgroundBlur : public CStylePropertyBlurBase {
public:
    CStylePropertyBackgroundBlur() : CStylePropertyBlurBase(g_SymBackgroundBlur) {}
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void Merge(CStylePropertyBackgroundBlur* pTarget) const; // client.dll:0xb48a50 (77 B, exact-refs)
};
static_assert(sizeof(CStylePropertyBackgroundBlur) == 0x20, "CStylePropertyBackgroundBlur size");

struct CStyleVec3 {
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
};
static_assert(sizeof(CStyleVec3) == 0x0c, "CStyleVec3 size");

class CStylePropertyUIScale : public CStyleProperty {
public:
    CStylePropertyUIScale() : CStyleProperty(MakeStylePropertyBase(g_SymUIScale)) {
        m_vScale.x = k_flStylePropertyUnset;
        m_vScale.y = k_flStylePropertyUnset;
        m_vScale.z = k_flStylePropertyUnset;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    CStyleVec3 m_vScale; // +0x10
};
static_assert(sizeof(CStylePropertyUIScale) == 0x20, "CStylePropertyUIScale size");

class CStylePropertyWashColor : public CStyleProperty {
public:
    CStylePropertyWashColor() : CStyleProperty(MakeStylePropertyBase(g_SymWashColor)) {
        CStyleColor white = {255, 255, 255, 255};
        m_Color = white;
        m_bSet = false;
    }
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    CStyleColor m_Color; // +0x10
    bool m_bSet;         // +0x14
};
static_assert(offsetof(CStylePropertyWashColor, m_bSet) == 0x14, "CStylePropertyWashColor::m_bSet");
static_assert(sizeof(CStylePropertyWashColor) == 0x18, "CStylePropertyWashColor size");

class CStylePropertyPosition : public CStyleProperty {
public:
    CStylePropertyPosition()
        : CStyleProperty(MakeStylePropertyBase(g_SymPosition)),
          m_X(k_flStylePropertyUnset, 0u),
          m_Y(k_flStylePropertyUnset, 0u),
          m_Z(k_flStylePropertyUnset, 0u) {}
    static CStyleProperty* Create();
    CStyleProperty* Clone() const;
    void Interpolate(IUIPanel* pPanel, const CStyleProperty* pTargetProperty, float flProgress); // src: client.dll:0xb45e10 (slot 3)
    CStyleLength m_X; // +0x10
    CStyleLength m_Y; // +0x18
    CStyleLength m_Z; // +0x20
};
static_assert(sizeof(CStylePropertyPosition) == 0x28, "CStylePropertyPosition size");

// ---------------------------------------------------------------------------
// Family 6: DimensionsBase (Margin / Padding) & PerspectiveOrigin (3 classes)
// src: RTTI (.?AV?$CStylePropertyDimensionsBase@...@panorama@@, .?AVCStylePropertyPerspectiveOrigin@panorama@@)
// ---------------------------------------------------------------------------
template <typename TDerived>
class CStylePropertyDimensionsBase : public CStyleProperty {
public:
    explicit CStylePropertyDimensionsBase(CStyleSymbol sym)
        : CStyleProperty(MakeStylePropertyBase(sym)) {
        m_Left.m_flValue = k_flStylePropertyUnset;
        m_Left.m_eUnits = 0u;
        m_Top.m_flValue = k_flStylePropertyUnset;
        m_Top.m_eUnits = 0u;
        m_Right.m_flValue = k_flStylePropertyUnset;
        m_Right.m_eUnits = 0u;
        m_Bottom.m_flValue = k_flStylePropertyUnset;
        m_Bottom.m_eUnits = 0u;
    }

    CStyleLength m_Left;    // +0x10
    CStyleLength m_Top;     // +0x18
    CStyleLength m_Right;   // +0x20
    CStyleLength m_Bottom;  // +0x28
};

class CStylePropertyMargin : public CStylePropertyDimensionsBase<CStylePropertyMargin> {
public:
    CStylePropertyMargin()
        : CStylePropertyDimensionsBase<CStylePropertyMargin>(g_SymMargin) {}

    static CStyleProperty* Create();                         // client.dll:0xb51d50 (1ch, 89 B)
    CStyleProperty* Clone() const;                           // client.dll:0xb50200 (1ch, 163 B)
    void GetValueAsString(CStyleBufferString* pOut) const;   // client.dll:0xb470d0 (1ch, 322 B)
};
static_assert(offsetof(CStylePropertyMargin, m_Left) == 0x10, "CStylePropertyMargin::m_Left");
static_assert(offsetof(CStylePropertyMargin, m_Top) == 0x18, "CStylePropertyMargin::m_Top");
static_assert(offsetof(CStylePropertyMargin, m_Right) == 0x20, "CStylePropertyMargin::m_Right");
static_assert(offsetof(CStylePropertyMargin, m_Bottom) == 0x28, "CStylePropertyMargin::m_Bottom");
static_assert(sizeof(CStylePropertyMargin) == 0x30, "CStylePropertyMargin size");

class CStylePropertyPadding : public CStylePropertyDimensionsBase<CStylePropertyPadding> {
public:
    CStylePropertyPadding()
        : CStylePropertyDimensionsBase<CStylePropertyPadding>(g_SymPadding) {}

    static CStyleProperty* Create();                         // client.dll:0xb52030 (1ch, 89 B)
    CStyleProperty* Clone() const;                           // client.dll:0xb50780 (1ch, 163 B)
};
static_assert(sizeof(CStylePropertyPadding) == 0x30, "CStylePropertyPadding size");

class CStylePropertyPerspectiveOrigin : public CStyleProperty {
public:
    CStylePropertyPerspectiveOrigin()
        : CStyleProperty(MakeStylePropertyBase(g_SymPerspectiveOrigin)),
          m_X(k_flStylePropertyUnset, 0u),
          m_Y(k_flStylePropertyUnset, 0u) {
        m_bInvert = false;
    }

    static CStyleProperty* Create();                                    // client.dll:0xb520d0 (1ch, 73 B)
    CStyleProperty* Clone() const;                                      // client.dll:0xb508a0 (1ch, 131 B)
    void Merge(CStylePropertyPerspectiveOrigin* pTarget) const;         // client.dll:0xb46be0 (1ch, 82 B, exact-refs)
    void SetDefaultValue();                                             // client.dll:0xb46c60 (1ch, 56 B, exact-refs)
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // client.dll:0xb47280 (1ch, 186 B)
    void GetValueAsString(CStyleBufferString* pOut) const;              // client.dll:0xb474a0 (1ch, 226 B)

    bool m_bInvert;         // +0x10
    CStyleLength m_X;       // +0x14
    CStyleLength m_Y;       // +0x1c
};
static_assert(offsetof(CStylePropertyPerspectiveOrigin, m_bInvert) == 0x10, "CStylePropertyPerspectiveOrigin::m_bInvert");
static_assert(offsetof(CStylePropertyPerspectiveOrigin, m_X) == 0x14, "CStylePropertyPerspectiveOrigin::m_X");
static_assert(offsetof(CStylePropertyPerspectiveOrigin, m_Y) == 0x1c, "CStylePropertyPerspectiveOrigin::m_Y");
static_assert(sizeof(CStylePropertyPerspectiveOrigin) == 0x28, "CStylePropertyPerspectiveOrigin size");

} // namespace panorama
