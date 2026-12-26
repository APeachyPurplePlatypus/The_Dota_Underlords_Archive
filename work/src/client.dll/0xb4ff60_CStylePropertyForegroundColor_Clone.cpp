// src: RTTI (.?AVCStylePropertyForegroundColor@panorama@@, vtable client.dll:0xccd920,
//      .?AVCStylePropertyFillColor@panorama@@, vtable client.dll:0xccd890,
//      .?AVCStyleProperty@panorama@@, vtable client.dll:0xcc7410, clone client.dll:0xb4ff60, 135 B)
// guess: method name (Clone) and field names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include <stddef.h>
#include <stdint.h>
#include <new>

void* operator new(size_t nSize); // src: client.dll:0x8d90d0 (panorama.lib)

namespace panorama {

extern uint8_t g_eStyleSymForegroundColor; // src: client.dll:0x11221a8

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

class CStylePropertyForegroundColor : public CStylePropertyFillColor {
public:
    CStylePropertyForegroundColor() : CStylePropertyFillColor(g_eStyleSymForegroundColor) {}
    CStylePropertyForegroundColor(const CStylePropertyForegroundColor& other)
        : CStylePropertyFillColor(other) {}

    CStyleProperty* Clone() const override;
};

CStyleProperty* CStylePropertyForegroundColor::Clone() const {
    CStylePropertyForegroundColor* pCopy = new CStylePropertyForegroundColor();
    return ::new (pCopy) CStylePropertyForegroundColor(*this);
}

static_assert(sizeof(CStylePropertyForegroundColor) == 0x30, "CStylePropertyForegroundColor size");

} // namespace panorama
