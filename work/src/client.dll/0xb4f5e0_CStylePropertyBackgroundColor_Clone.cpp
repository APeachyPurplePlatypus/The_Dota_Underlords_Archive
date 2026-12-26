// src: RTTI (.?AVCStylePropertyBackgroundColor@panorama@@, vtable client.dll:0xcc5508,
//      .?AVCStylePropertyFillColor@panorama@@, vtable client.dll:0xccd890,
//      .?AVCStyleProperty@panorama@@, vtable client.dll:0xcc7410, clone client.dll:0xb4f5e0, 155 B)
// guess: method name (Clone) and field names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include <stddef.h>
#include <stdint.h>
#include <new>

void* operator new(size_t nSize); // src: client.dll:0x8d90d0 (panorama.lib)

namespace panorama {

extern uint8_t g_eStyleSymBackgroundColor; // src: client.dll:0x1122c3f

struct CFillBrushStorage {
    int16_t m_nCount;     // +0x00
    int16_t m_nAllocated; // +0x02
    uint32_t m_nPad;      // +0x04
    uint64_t m_nInline0;  // +0x08
    uint64_t m_nInline1;  // +0x10
    uint64_t m_nInline2;  // +0x18

    CFillBrushStorage() : m_nCount(0), m_nAllocated(1) {}
    CFillBrushStorage& operator=(const CFillBrushStorage& other); // src: client.dll:0xb4e2b0
    CFillBrushStorage(const CFillBrushStorage& other) : m_nCount(0), m_nAllocated(1) {
        *this = other;
    }
};
static_assert(sizeof(CFillBrushStorage) == 0x20, "CFillBrushStorage size");

class CStyleProperty {
public:
    virtual ~CStyleProperty();
    virtual CStyleProperty* Clone() const = 0;

    uint8_t m_eSym;      // +0x08
    bool m_bImportant;   // +0x09

    CStyleProperty(uint8_t eSym) : m_eSym(eSym), m_bImportant(false) {}
    CStyleProperty(const CStyleProperty& other)
        : m_eSym(other.m_eSym), m_bImportant(other.m_bImportant) {}
};

class CStylePropertyFillColor : public CStyleProperty {
public:
    CFillBrushStorage m_Brushes; // +0x10

    CStylePropertyFillColor(uint8_t eSym) : CStyleProperty(eSym), m_Brushes() {}
    CStylePropertyFillColor(const CStylePropertyFillColor& other)
        : CStyleProperty(other), m_Brushes(other.m_Brushes) {}
};

class CStylePropertyBackgroundColor : public CStylePropertyFillColor {
public:
    float m_flOpacity; // +0x30

    CStylePropertyBackgroundColor()
        : CStylePropertyFillColor(g_eStyleSymBackgroundColor), m_flOpacity(-1.0f) {}
    CStylePropertyBackgroundColor(const CStylePropertyBackgroundColor& other)
        : CStylePropertyFillColor(other), m_flOpacity(-1.0f) {
        m_flOpacity = other.m_flOpacity;
    }

    CStyleProperty* Clone() const override;
};

CStyleProperty* CStylePropertyBackgroundColor::Clone() const {
    CStylePropertyBackgroundColor* pCopy = new CStylePropertyBackgroundColor();
    return ::new (pCopy) CStylePropertyBackgroundColor(*this);
}

static_assert(sizeof(CStylePropertyBackgroundColor) == 0x38, "CStylePropertyBackgroundColor size");

} // namespace panorama
