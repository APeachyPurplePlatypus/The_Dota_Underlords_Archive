#pragma once
// src: RTTI (.?AVCStyleProperty@panorama@@, .?AVCStylePropertyBorder@panorama@@,
//      .?AVCStylePropertyBorderRadius@panorama@@ in client.dll)
//      str " / " @ 0xd3e10c, " " @ 0xd296f0
// Canonical Source 2 panorama::CStylePropertyBorder & CStylePropertyBorderRadius header.

#include <stddef.h>
#include <stdint.h>

template <int SIZE_BUF, bool QUIET_TRUNCATION> class CFmtStrN;
class CUtlString;
template <class T, class I> class CUtlMemory;
template <class T, class A> class CUtlVector;
template <class T, class LessFunc, class BaseVector> class CUtlSortVector;

namespace panorama {

struct CStylePropertyNameLess;

struct CStyleLength {
    float m_flValue;   // +0x00
    uint32_t m_eUnits; // +0x04

    CStyleLength() = default;
    CStyleLength(float flVal, uint32_t eUnits) : m_flValue(flVal), m_eUnits(eUnits) {}

    static CStyleLength Interpolate(float flProgress, CStyleLength a, CStyleLength b, float flBasis); // src: client.dll:0xb63970
    static bool BParseLength(CStyleLength* pOut, const char* pszText, const char** ppEnd, float flDefault); // src: client.dll:0xb39670
};
static_assert(sizeof(CStyleLength) == 0x08, "CStyleLength size");

struct CStyleColor {
    uint8_t r; // +0x00
    uint8_t g; // +0x01
    uint8_t b; // +0x02
    uint8_t a; // +0x03
};
static_assert(sizeof(CStyleColor) == 0x04, "CStyleColor size");

struct CStyleBorderCornerRadius {
    CStyleLength m_Horizontal; // +0x00
    CStyleLength m_Vertical;   // +0x08
};
static_assert(sizeof(CStyleBorderCornerRadius) == 0x10, "CStyleBorderCornerRadius size");

struct CStyleSymbol {
    // src: client.dll:0xb90ba0 construction loop stores invalid symbol 0xff.
    CStyleSymbol() : m_nId(0xff) {}
    CStyleSymbol(const CStyleSymbol& rhs) : m_nId(rhs.m_nId) {} // passed by address of a copy: client.dll:0xaf774d
    bool operator==(const CStyleSymbol& rhs) const { return m_nId == rhs.m_nId; }
    uint8_t m_nId;
};
static_assert(sizeof(CStyleSymbol) == 0x01, "CStyleSymbol size");

extern CStyleSymbol g_SymBorderRadius;            // src: client.dll:0x112301a
extern CStyleSymbol g_SymBorderTopLeftRadius;     // src: client.dll:0x11226da
extern CStyleSymbol g_SymBorderTopRightRadius;    // src: client.dll:0x1123019
extern CStyleSymbol g_SymBorderBottomRightRadius; // src: client.dll:0x1122c3d
extern CStyleSymbol g_SymBorderBottomLeftRadius;  // src: client.dll:0x112245d

extern CStyleSymbol g_SymBorder;            // src: client.dll:0x1123145
extern CStyleSymbol g_SymBorderTop;         // src: client.dll:0x11221a9
extern CStyleSymbol g_SymBorderRight;       // src: client.dll:0x11231dd
extern CStyleSymbol g_SymBorderBottom;      // src: client.dll:0x1122459
extern CStyleSymbol g_SymBorderLeft;        // src: client.dll:0x1122337
extern CStyleSymbol g_SymBorderWidth;       // src: client.dll:0x1122dd2
extern CStyleSymbol g_SymBorderTopWidth;    // src: client.dll:0x11228c1
extern CStyleSymbol g_SymBorderRightWidth;  // src: client.dll:0x1122ba4
extern CStyleSymbol g_SymBorderBottomWidth; // src: client.dll:0x1122334
extern CStyleSymbol g_SymBorderLeftWidth;   // src: client.dll:0x1122dd5
extern CStyleSymbol g_SymBorderStyle;       // src: client.dll:0x11226dd
extern CStyleSymbol g_SymBorderTopStyle;    // src: client.dll:0x112245b
extern CStyleSymbol g_SymBorderRightStyle;  // src: client.dll:0x1123144
extern CStyleSymbol g_SymBorderBottomStyle; // src: client.dll:0x1122116
extern CStyleSymbol g_SymBorderLeftStyle;   // src: client.dll:0x1123141
extern CStyleSymbol g_SymBorderColor;       // src: client.dll:0x11231d9
extern CStyleSymbol g_SymBorderTopColor;    // src: client.dll:0x11221aa
extern CStyleSymbol g_SymBorderRightColor;  // src: client.dll:0x11226de
extern CStyleSymbol g_SymBorderBottomColor; // src: client.dll:0x1122110
extern CStyleSymbol g_SymBorderLeftColor;   // src: client.dll:0x1122335

extern const char* SkipStyleWhitespace(const char* psz); // src: client.dll:0xb3ddd0
extern bool BParseBorderStyle(uint8_t* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb34460
extern bool BParseBorderColor(CStyleColor* pOut, const char* pszText, const char** ppEnd); // src: client.dll:0xb34550

struct CStyleBufferString {
    uint8_t m_OpaqueHeader[0x09]; // +0x000..+0x009 // RULE-EXCEPTION: filler-member, opaque CUtlBufferString header before inline char[1024] (+0x009)
    char m_szBuffer[1024];        // +0x009..+0x409
    int32_t m_nLength;            // +0x40c

    void AppendLength(const CStyleLength& len); // src: client.dll:0xb337d0
    void AppendString(const char* psz, ...);    // src: client.dll:0xa9ddd0
    void AppendUrl(const char* pszUrl);         // src: client.dll:0xb339e0

    void AppendInline(const char* psz) {
        char* pDst = m_szBuffer + m_nLength;
        const char* pSrc = psz;
        char* pEnd = pDst - 1;
        pEnd += (1024 - m_nLength);
        while (pDst < pEnd && *pSrc) {
            *pDst++ = *pSrc++;
        }
        *pDst = '\0';
        m_nLength = static_cast<int32_t>(pDst - m_szBuffer);
    }
};
static_assert(offsetof(CStyleBufferString, m_szBuffer) == 0x009, "CStyleBufferString::m_szBuffer");
static_assert(offsetof(CStyleBufferString, m_nLength) == 0x40c, "CStyleBufferString::m_nLength");

class CStyleProperty {
public:
    CStyleProperty() {}
    explicit CStyleProperty(CStyleSymbol eSym) : m_eSym(eSym), m_bImportant(false) {}
    virtual ~CStyleProperty() {}
    virtual void v01();
    virtual bool BCanTransition() const; // slot 2 (+0x10) guess: name; the transition parser asks a new property, client.dll:0xb3e4b1
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual bool BSetFromString(CStyleSymbol symParsedName, const char* pchString); // slot 6 (+0x30) (public panorama name; client.dll:0xb4c810)
    virtual void v07();
    virtual bool BIsDefault() const; // slot 8 (+0x40)
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual const char* GetDescription(CStyleSymbol symProperty); // slot 12 (+0x60) guess: name; the help text of the style panel, client.dll:0xb95080
    virtual bool BCanBeInherited() const;                         // slot 13 (+0x68) guess: name; 0x74430/0x74440 across CStyleProperty vtables
    virtual void GetAutoCompleteValues(CStyleSymbol symProperty, const char* pchCurrentValue, ::CUtlVector<::CUtlString, ::CUtlMemory<::CUtlString, int>>* pvecSuggestions); // slot 14 (+0x70) guess: name; client.dll:0xb8d960, 0xb4bc30

    CStyleSymbol m_eSym;     // +0x08
    bool m_bImportant;       // +0x09
};
static_assert(sizeof(CStyleProperty) == 0x10, "CStyleProperty size");

// Creates and frees style properties by symbol; IUIEngine slot 124 returns it. guess: names
// src: client.dll:0xb95080, 0xb98c20 (create, use, free), 0xb8d560 (slot 6 gives the list of property names).
class IUIStyleFactory {
public:
    virtual bool BRegisteredProperty(CStyleSymbol symName) = 0;            // slot 0 (+0x00) guess: name; asked before the creation, client.dll:0xb3e46d
    virtual void Unk_01() = 0;                                             // slot 1 (+0x08) (placeholder)
    virtual CStyleSymbol FindBasePropertySymbol(CStyleSymbol symName) = 0; // slot 2 (+0x10) guess: name; client.dll:0xb8d960
    virtual CStyleProperty* CreateStyleProperty(CStyleSymbol symName) = 0; // slot 3 (+0x18)
    virtual void Unk_04() = 0;                                             // slot 4 (+0x20) (placeholder)
    virtual void FreeStyleProperty(CStyleProperty* pProperty) = 0;         // slot 5 (+0x28)
    virtual const ::CUtlSortVector<::CUtlString, CStylePropertyNameLess, ::CUtlVector<::CUtlString, ::CUtlMemory<::CUtlString, int>>>& GetPropertyNames() = 0; // slot 6 (+0x30) guess: name; client.dll:0xb8d560
};

// The symbol of a style property name; an unknown name gives the invalid symbol. guess: name
CStyleSymbol ParseStylePropertyName(const char* pchName); // src: client.dll:0xbad490

class CStylePropertyBorder : public CStyleProperty {
public:
    uint8_t m_eBorderStyle[4];    // +0x10..+0x14 (0=none, 1=solid)
    CStyleLength m_Width[4];      // +0x14..+0x34
    bool m_bHasColor[4];          // +0x34..+0x38
    CStyleColor m_Color[4];       // +0x38..+0x48

    void GetValueAsString(CFmtStrN<1024, false>* pOut) const; // src: client.dll:0xb3fc60
    bool BParseSingleBorder(int32_t nSide, const char* pszValue); // src: client.dll:0xb4f260
    inline bool BParseSingleBorderInline(int32_t nSide, const char* pszValue) {
        if (CStyleLength::BParseLength(&m_Width[nSide], pszValue, &pszValue, 1.0f)) {
            if (BParseBorderStyle(&m_eBorderStyle[nSide], pszValue, &pszValue)) {
                if (BParseBorderColor(&m_Color[nSide], pszValue, &pszValue)) {
                    m_bHasColor[nSide] = true;
                }
            }
            return true;
        }
        return false;
    }
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);
};
static_assert(offsetof(CStylePropertyBorder, m_eBorderStyle) == 0x10, "CStylePropertyBorder::m_eBorderStyle");
static_assert(offsetof(CStylePropertyBorder, m_Width) == 0x14, "CStylePropertyBorder::m_Width");
static_assert(offsetof(CStylePropertyBorder, m_bHasColor) == 0x34, "CStylePropertyBorder::m_bHasColor");
static_assert(offsetof(CStylePropertyBorder, m_Color) == 0x38, "CStylePropertyBorder::m_Color");

class CStylePropertyBorderRadius : public CStyleProperty {
public:
    CStylePropertyBorderRadius() {}
    explicit CStylePropertyBorderRadius(CStyleSymbol eSym) : CStyleProperty(eSym) {}

    CStyleBorderCornerRadius m_Corners[4]; // +0x10..+0x50 (TL, TR, BR, BL)

    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue);
    void GetValueAsString(CStyleBufferString* pOut);
};
static_assert(offsetof(CStylePropertyBorderRadius, m_Corners) == 0x10, "CStylePropertyBorderRadius::m_Corners");
static_assert(sizeof(CStylePropertyBorderRadius) == 0x50, "CStylePropertyBorderRadius size");

} // namespace panorama
