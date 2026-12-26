// Reconstructed Source 2 client.dll panorama CStyleProperty::Clone batch 27b (gem-w1, r20)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

void* operator new(size_t nSize); // src: client.dll:0x8d90d0
inline void* operator new(size_t, void* p) noexcept { return p; }

namespace panorama {

struct CUILength {
    uint32_t m_nType;  // +0x00 (0x800000 == unset sentinel)
    uint32_t m_nValue; // +0x04

    CUILength() : m_nType(0x800000u), m_nValue(0) {}
};

struct CStyleBorderColor {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
    CStyleBorderColor() {}
};

struct CStyleShadowColor {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
    CStyleShadowColor() {}
    CStyleShadowColor(uint8_t cr, uint8_t cg, uint8_t cb, uint8_t ca) : r(cr), g(cg), b(cb), a(ca) {}
};

struct CStyleShadowLength {
    uint32_t m_flVal; // +0x00
    uint32_t m_eUnit; // +0x04
    CStyleShadowLength() : m_flVal(0), m_eUnit(1) {}
};

extern uint8_t g_SymBorder;      // src: client.dll:0x1123145
extern uint8_t g_SymCtxMenuPos;  // src: client.dll:0x1121daa
extern uint8_t g_SymTooltipPos;  // src: client.dll:0x1121da9
extern uint8_t g_SymBoxShadow;   // src: client.dll:0x1121daf

class CStyleProperty {
public:
    uint8_t m_nPropId; // +0x08
    uint8_t m_bFlags;  // +0x09

    explicit CStyleProperty(uint8_t nPropId) : m_nPropId(nPropId), m_bFlags(0) {}
    virtual ~CStyleProperty(); // slot 0
};
static_assert(sizeof(CStyleProperty) == 0x10, "CStyleProperty size");

// =============================================================================
// 1. CStylePropertyContextUIPosition hierarchy
//    - CStylePropertyContextMenuPosition::Clone (client.dll:0xb4fc50, 143 B)
//    - CStylePropertyTooltipPosition::Clone     (client.dll:0xb51010, 143 B)
// =============================================================================
class CStylePropertyContextUIPosition : public CStyleProperty {
public:
    uint8_t m_ePos[4]; // +0x10

    explicit CStylePropertyContextUIPosition(uint8_t nPropId)
        : CStyleProperty(nPropId) {
        for (uint8_t& e : m_ePos) {
            e = 0;
        }
    }
    ~CStylePropertyContextUIPosition() override;
};
static_assert(sizeof(CStylePropertyContextUIPosition) == 0x18, "CStylePropertyContextUIPosition size");

// src: RTTI (.?AVCStylePropertyContextMenuPosition@panorama@@ at client.dll:0xcca458)
class CStylePropertyContextMenuPosition : public CStylePropertyContextUIPosition {
public:
    CStylePropertyContextMenuPosition() : CStylePropertyContextUIPosition(g_SymCtxMenuPos) {}
    CStylePropertyContextMenuPosition* Clone() const;
};

CStylePropertyContextMenuPosition* CStylePropertyContextMenuPosition::Clone() const {
    CStylePropertyContextMenuPosition* pCopy = new CStylePropertyContextMenuPosition();
    new (pCopy) CStylePropertyContextMenuPosition(*this);
    return pCopy;
}

// src: RTTI (.?AVCStylePropertyTooltipPosition@panorama@@ at client.dll:0xcca120)
class CStylePropertyTooltipPosition : public CStylePropertyContextUIPosition {
public:
    CStylePropertyTooltipPosition() : CStylePropertyContextUIPosition(g_SymTooltipPos) {}
    CStylePropertyTooltipPosition* Clone() const;
};

CStylePropertyTooltipPosition* CStylePropertyTooltipPosition::Clone() const {
    CStylePropertyTooltipPosition* pCopy = new CStylePropertyTooltipPosition();
    new (pCopy) CStylePropertyTooltipPosition(*this);
    return pCopy;
}

// =============================================================================
// 2. CStylePropertyBoxShadow::Clone (client.dll:0xb4f8f0, 210 B)
// src: RTTI (.?AVCStylePropertyBoxShadow@panorama@@ at client.dll:0xccae40)
// =============================================================================
class CStylePropertyBoxShadow : public CStyleProperty {
public:
    uint8_t m_b10;               // +0x10
    uint8_t m_b11;               // +0x11
    uint8_t m_b12;               // +0x12
    CStyleShadowLength m_Len14;  // +0x14 (0, 1)
    CStyleShadowLength m_Len1C;  // +0x1C (0, 1)
    CStyleShadowLength m_Len24;  // +0x24 (0, 1)
    CStyleShadowLength m_Len2C;  // +0x2C (0, 1)
    CStyleShadowColor m_Color;   // +0x34 (0x50212121)

    CStylePropertyBoxShadow()
        : CStyleProperty(g_SymBoxShadow) {
        m_Color = CStyleShadowColor(0x21, 0x21, 0x21, 0x50);
        m_b10 = 0;
        m_b11 = 0;
        m_b12 = 0;
    }

    CStylePropertyBoxShadow* Clone() const;
};
static_assert(sizeof(CStylePropertyBoxShadow) == 0x38, "CStylePropertyBoxShadow size");

CStylePropertyBoxShadow* CStylePropertyBoxShadow::Clone() const {
    CStylePropertyBoxShadow* pCopy = new CStylePropertyBoxShadow();
    new (pCopy) CStylePropertyBoxShadow(*this);
    return pCopy;
}

// =============================================================================
// 3. CStylePropertyBorder::Clone (client.dll:0xb4f770, 189 B)
//    CreateStylePropertyBorder   (client.dll:0xb51730, 123 B)
// src: RTTI (.?AVCStylePropertyBorder@panorama@@ at client.dll:0xcc58e8)
// =============================================================================
class CStylePropertyBorder : public CStyleProperty {
public:
    uint32_t m_nVal10;            // +0x10
    CUILength m_Len14;            // +0x14
    CUILength m_Len1C;            // +0x1C
    CUILength m_Len24;            // +0x24
    CUILength m_Len2C;            // +0x2C
    uint32_t m_nVal34;            // +0x34
    CStyleBorderColor m_Color[4]; // +0x38..0x48

    CStylePropertyBorder()
        : CStyleProperty(g_SymBorder) {
        m_nVal34 = 0;
        m_nVal10 = 0xFFFFFFFFu;
        CStyleBorderColor c;
        c.r = 0; c.g = 0; c.b = 0; c.a = 0;
        for (int i = 0; i < 4; ++i) {
            m_Color[i] = c;
        }
    }

    CStylePropertyBorder* Clone() const;
};
static_assert(sizeof(CStylePropertyBorder) == 0x48, "CStylePropertyBorder size");

CStylePropertyBorder* CStylePropertyBorder::Clone() const {
    CStylePropertyBorder* pCopy = new CStylePropertyBorder();
    new (pCopy) CStylePropertyBorder(*this);
    return pCopy;
}

} // namespace panorama
