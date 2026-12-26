// Reconstructed Source 2 client.dll panorama CStyleProperty factories & Clone batch 29 (gem-w1, r22)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include "source2/color.h"

void* operator new(size_t nSize); // src: client.dll:0x8d90d0
inline void* operator new(size_t, void* p) noexcept { return p; }

namespace panorama {

struct CStyleSymbol {
    uint8_t m_nId;
};

struct CShadowLength {
    uint32_t m_flVal; // +0x00
    uint32_t m_eUnit; // +0x04

    CShadowLength() {}
};
static_assert(sizeof(CShadowLength) == 8, "CShadowLength size");

struct CMaskCoord {
    uint32_t m_nLow;  // +0x00
    uint32_t m_nHigh; // +0x04

    CMaskCoord() {}
};
static_assert(sizeof(CMaskCoord) == 8, "CMaskCoord size");

struct CPanoramaString {
    const char* m_pString;

    CPanoramaString() : m_pString(nullptr) {}
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue); // src: client.dll:0xbf7c40
    CPanoramaString(const CPanoramaString& other) : m_pString(nullptr) {
        Set(other.Get());
    }
};
static_assert(sizeof(CPanoramaString) == 8, "CPanoramaString size");

extern uint8_t g_SymImageShadow; // src: client.dll:0x1122c39
extern uint8_t g_SymOpacityMask; // src: client.dll:0x1122ba3

class CStyleProperty {
public:
    CStyleSymbol m_eSym; // +0x08
    bool m_bImportant;   // +0x09

    CStyleProperty() {}
    explicit CStyleProperty(uint8_t nPropId) : m_bImportant(false) { m_eSym.m_nId = nPropId; }
    CStyleProperty(const CStyleProperty& other)
        : m_eSym(other.m_eSym), m_bImportant(other.m_bImportant) {}
    virtual ~CStyleProperty(); // slot 0
};
static_assert(sizeof(CStyleProperty) == 0x10, "CStyleProperty size");

// =============================================================================
// 1. CStylePropertyImageShadow
//    - CreateStylePropertyImageShadow    (client.dll:0xb51ca0, 111 B)
//    - CStylePropertyImageShadow::Clone  (client.dll:0xb500d0, 186 B)
// src: RTTI (.?AVCStylePropertyImageShadow@panorama@@ at client.dll:0xccbd98)
// =============================================================================
class CStylePropertyImageShadow : public CStyleProperty {
public:
    bool m_bEnabled;          // +0x10
    CShadowLength m_OffsetX;  // +0x14
    CShadowLength m_OffsetY;  // +0x1C
    CShadowLength m_Blur;     // +0x24
    float m_flStrength;       // +0x2C
    Color m_Color;            // +0x30

    CStylePropertyImageShadow()
        : CStyleProperty(g_SymImageShadow) {
        m_Color = Color(0x21, 0x21, 0x21, 0x50);
        m_bEnabled = false;
        m_OffsetX.m_flVal = 0; m_OffsetX.m_eUnit = 1;
        m_OffsetY.m_flVal = 0; m_OffsetY.m_eUnit = 1;
        m_Blur.m_flVal = 0; m_Blur.m_eUnit = 1;
        m_flStrength = 1.0f;
    }

    CStylePropertyImageShadow* Clone() const;
};
static_assert(sizeof(CStylePropertyImageShadow) == 0x38, "CStylePropertyImageShadow size");

CStylePropertyImageShadow* CreateStylePropertyImageShadow() {
    return new CStylePropertyImageShadow();
}

CStylePropertyImageShadow* CStylePropertyImageShadow::Clone() const {
    CStylePropertyImageShadow* pCopy = new CStylePropertyImageShadow();
    new (pCopy) CStylePropertyImageShadow(*this);
    return pCopy;
}

// =============================================================================
// 2. CStylePropertyOpacityMask
//    - CStylePropertyOpacityMask::Clone (client.dll:0xb50590, 358 B)
// src: RTTI (.?AVCStylePropertyOpacityMask@panorama@@ at client.dll:0xcc7380)
// =============================================================================
class CStylePropertyOpacityMask : public CStyleProperty {
public:
    CMaskCoord m_Coord0;      // +0x10
    CMaskCoord m_Coord1;      // +0x18
    CMaskCoord m_Coord2;      // +0x20
    CMaskCoord m_Coord3;      // +0x28
    float m_flVal0;           // +0x30
    float m_flVal1;           // +0x34
    float m_flVal2;           // +0x38
    float m_flVal3;           // +0x3C
    CPanoramaString m_Name0;  // +0x40
    CPanoramaString m_Name1;  // +0x48
    CPanoramaString m_Name2;  // +0x50
    CPanoramaString m_Name3;  // +0x58
    bool m_bEnabled;          // +0x60

    CStylePropertyOpacityMask()
        : CStyleProperty(g_SymOpacityMask),
          m_Name0(),
          m_Name1(),
          m_Name2(),
          m_Name3() {
        m_Coord0.m_nLow = 0; m_Coord0.m_nHigh = 0; m_flVal0 = 1.0f;
        m_Coord1.m_nLow = 0; m_Coord1.m_nHigh = 0; m_flVal1 = 1.0f;
        m_Coord2.m_nLow = 0; m_Coord2.m_nHigh = 0; m_flVal2 = 1.0f;
        m_Coord3.m_nLow = 0; m_Coord3.m_nHigh = 0; m_flVal3 = 1.0f;
        m_bEnabled = false;
    }

    CStylePropertyOpacityMask* Clone() const;
};
static_assert(sizeof(CStylePropertyOpacityMask) == 0x68, "CStylePropertyOpacityMask size");

CStylePropertyOpacityMask* CStylePropertyOpacityMask::Clone() const {
    CStylePropertyOpacityMask* pCopy = new CStylePropertyOpacityMask();
    new (pCopy) CStylePropertyOpacityMask(*this);
    return pCopy;
}

} // namespace panorama
