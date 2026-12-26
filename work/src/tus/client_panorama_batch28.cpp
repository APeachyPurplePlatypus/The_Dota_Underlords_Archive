// Reconstructed Source 2 client.dll panorama CStyleProperty factories & Clone batch 28 (gem-w1, r21)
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

struct CUILength {
    uint32_t m_nType;  // +0x00 (0x800000 == unset sentinel)
    uint32_t m_nValue; // +0x04

    CUILength() : m_nType(0x800000u), m_nValue(0) {}
};

extern uint8_t g_SymBorder;          // src: client.dll:0x1123145
extern uint8_t g_SymMaxHeight;       // src: client.dll:0x11228c4
extern uint8_t g_SymMaxWidth;        // src: client.dll:0x1122ba1
extern uint8_t g_SymForegroundColor; // src: client.dll:0x11221a8
extern uint8_t g_SymBackgroundImage; // src: client.dll:0x1122b0a
extern uint8_t g_SymEntranceSound;   // src: client.dll:0x1122c3c
extern uint8_t g_SymExitSound;       // src: client.dll:0x1122b0f
extern uint8_t g_SymCtxMenuPos;      // src: client.dll:0x1121daa
extern uint8_t g_SymTooltipPos;      // src: client.dll:0x1121da9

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

static inline CStyleProperty MakeStylePropertyBase(uint8_t nPropId) {
    CStyleProperty base;
    base.m_eSym.m_nId = nPropId;
    base.m_bImportant = false;
    return base;
}

// =============================================================================
// 1. CStylePropertyBorder
//    - CreateStylePropertyBorder    (client.dll:0xb51730, 123 B)
//    - CStylePropertyBorder::Clone  (client.dll:0xb4f770, 189 B)
// src: RTTI (.?AVCStylePropertyBorder@panorama@@ at client.dll:0xcc58e8)
// =============================================================================
class CStylePropertyBorder : public CStyleProperty {
public:
    uint32_t m_nVal10;     // +0x10
    CUILength m_Len[4];    // +0x14..0x33
    uint32_t m_nVal34;     // +0x34
    Color m_Color[4];      // +0x38..0x47

    CStylePropertyBorder()
        : CStyleProperty(g_SymBorder) {
        m_nVal10 = 0xFFFFFFFFu;
        m_nVal34 = 0;
        for (int i = 0; i < 4; ++i) {
            m_Color[i] = Color(0, 0, 0, 0);
        }
    }

    CStylePropertyBorder* Clone() const;
};
static_assert(sizeof(CStylePropertyBorder) == 0x48, "CStylePropertyBorder size");

CStylePropertyBorder* CreateStylePropertyBorder() {
    return new CStylePropertyBorder();
}

CStylePropertyBorder* CStylePropertyBorder::Clone() const {
    CStylePropertyBorder* pCopy = new CStylePropertyBorder();
    new (pCopy) CStylePropertyBorder(*this);
    return pCopy;
}

// =============================================================================
// 2. CStylePropertyMaxHeight
//    - CreateStylePropertyMaxHeight    (client.dll:0xb51db0, 65 B)
//    - CStylePropertyMaxHeight::Clone  (client.dll:0xb502b0, 115 B)
// src: RTTI (.?AVCStylePropertyMaxHeight@panorama@@ at client.dll:0xcc8450)
// =============================================================================
class CStylePropertyMaxHeight : public CStyleProperty {
public:
    bool m_bInherit;     // +0x10
    CUILength m_Length;  // +0x14

    CStylePropertyMaxHeight()
        : CStyleProperty(g_SymMaxHeight) {
        m_bInherit = false;
    }

    CStylePropertyMaxHeight* Clone() const;
};
static_assert(sizeof(CStylePropertyMaxHeight) == 0x20, "CStylePropertyMaxHeight size");

CStylePropertyMaxHeight* CreateStylePropertyMaxHeight() {
    return new CStylePropertyMaxHeight();
}

CStylePropertyMaxHeight* CStylePropertyMaxHeight::Clone() const {
    CStylePropertyMaxHeight* pCopy = new CStylePropertyMaxHeight();
    new (pCopy) CStylePropertyMaxHeight(*this);
    return pCopy;
}

// =============================================================================
// 3. CStylePropertyMaxWidth
//    - CreateStylePropertyMaxWidth    (client.dll:0xb51e00, 65 B)
//    - CStylePropertyMaxWidth::Clone  (client.dll:0xb50330, 115 B)
// src: RTTI (.?AVCStylePropertyMaxWidth@panorama@@ at client.dll:0xcc83c0)
// =============================================================================
class CStylePropertyMaxWidth : public CStyleProperty {
public:
    bool m_bInherit;     // +0x10
    CUILength m_Length;  // +0x14

    CStylePropertyMaxWidth()
        : CStyleProperty(g_SymMaxWidth) {
        m_bInherit = false;
    }

    CStylePropertyMaxWidth* Clone() const;
};
static_assert(sizeof(CStylePropertyMaxWidth) == 0x20, "CStylePropertyMaxWidth size");

CStylePropertyMaxWidth* CreateStylePropertyMaxWidth() {
    return new CStylePropertyMaxWidth();
}

CStylePropertyMaxWidth* CStylePropertyMaxWidth::Clone() const {
    CStylePropertyMaxWidth* pCopy = new CStylePropertyMaxWidth();
    new (pCopy) CStylePropertyMaxWidth(*this);
    return pCopy;
}

// =============================================================================
// 4. CStylePropertyForegroundColor
//    - CreateStylePropertyForegroundColor (client.dll:0xb51be0, 64 B)
// src: RTTI (.?AVCStylePropertyForegroundColor@panorama@@ at client.dll:0xccd920)
// =============================================================================
struct CFillBrushEntry {
    uint32_t m_eType;     // +0x00
    uint32_t m_nReserved; // +0x04
    uint64_t m_nColor;    // +0x08
    float m_flOpacity;    // +0x10
    uint32_t m_nPad;      // +0x14
};
static_assert(sizeof(CFillBrushEntry) == 0x18, "CFillBrushEntry size");

struct CFillBrushFixedVec {
    int16_t m_nSize;          // +0x00
    int16_t m_nAllocated;     // +0x02
    CFillBrushEntry m_Fixed;  // +0x08

    CFillBrushFixedVec() : m_nSize(0), m_nAllocated(1) {}
};

class CStylePropertyForegroundColor : public CStyleProperty {
public:
    CFillBrushFixedVec m_Brushes; // +0x10

    CStylePropertyForegroundColor()
        : CStyleProperty(MakeStylePropertyBase(g_SymForegroundColor)) {}
};
static_assert(sizeof(CStylePropertyForegroundColor) == 0x30, "CStylePropertyForegroundColor size");

CStyleProperty* CreateStylePropertyForegroundColor() {
    return new CStylePropertyForegroundColor();
}

// =============================================================================
// 5. CStylePropertyBackgroundImage
//    - CreateStylePropertyBackgroundImage    (client.dll:0xb51690, 70 B)
//    - CStylePropertyBackgroundImage::Clone  (client.dll:0xb4f680, 93 B)
// src: RTTI (.?AVCStylePropertyBackgroundImage@panorama@@ at client.dll:0xcc72f0)
// =============================================================================
class CStylePropertyBackgroundImage : public CStyleProperty {
public:
    int m_Size;               // +0x10
    void* m_pMemory;          // +0x18
    int m_nAllocationCount;   // +0x20
    int m_nGrowSize;          // +0x24

    CStylePropertyBackgroundImage()
        : CStyleProperty(g_SymBackgroundImage) {
        m_Size = 0;
        m_bImportant = false;
        m_pMemory = nullptr;
        m_nAllocationCount = 0;
        m_nGrowSize = 0;
    }

    CStylePropertyBackgroundImage* CopyFrom(const CStylePropertyBackgroundImage& other); // src: client.dll:0xb4dd70
    CStylePropertyBackgroundImage* Clone() const;
};
static_assert(sizeof(CStylePropertyBackgroundImage) == 0x28, "CStylePropertyBackgroundImage size");

CStylePropertyBackgroundImage* CreateStylePropertyBackgroundImage() {
    return new CStylePropertyBackgroundImage();
}

CStylePropertyBackgroundImage* CStylePropertyBackgroundImage::Clone() const {
    CStylePropertyBackgroundImage* pCopy = new CStylePropertyBackgroundImage();
    return pCopy->CopyFrom(*this);
}

// =============================================================================
// 6. CStylePropertySound base & EntranceSound / ExitSound
//    - CreateStylePropertyEntranceSound    (client.dll:0xb51ab0, 70 B)
//    - CStylePropertyEntranceSound::Clone  (client.dll:0xb4fd50, 111 B)
//    - CreateStylePropertyExitSound        (client.dll:0xb51b00, 70 B)
//    - CStylePropertyExitSound::Clone      (client.dll:0xb4fdc0, 111 B)
// src: RTTI (.?AVCStylePropertyEntranceSound@panorama@@ at client.dll:0xccbf68)
// src: RTTI (.?AVCStylePropertyExitSound@panorama@@ at client.dll:0xccc070)
// =============================================================================
class CStylePropertySound : public CStyleProperty {
public:
    int m_Size;               // +0x10
    void* m_pMemory;          // +0x18
    int m_nAllocationCount;   // +0x20
    int m_nGrowSize;          // +0x24

    explicit CStylePropertySound(uint8_t nPropId)
        : CStyleProperty(nPropId) {
        m_Size = 0;
        m_bImportant = false;
        m_pMemory = nullptr;
        m_nAllocationCount = 0;
        m_nGrowSize = 0;
    }

    CStylePropertySound(const CStylePropertySound& other); // src: client.dll:0xb4df50
};
static_assert(sizeof(CStylePropertySound) == 0x28, "CStylePropertySound size");

class CStylePropertyEntranceSound : public CStylePropertySound {
public:
    CStylePropertyEntranceSound() : CStylePropertySound(g_SymEntranceSound) {}
    CStylePropertyEntranceSound(const CStylePropertyEntranceSound& other) : CStylePropertySound(other) {}
    CStylePropertyEntranceSound* Clone() const;
};

CStylePropertyEntranceSound* CreateStylePropertyEntranceSound() {
    return new CStylePropertyEntranceSound();
}

CStylePropertyEntranceSound* CStylePropertyEntranceSound::Clone() const {
    CStylePropertyEntranceSound* pCopy = new CStylePropertyEntranceSound();
    new (pCopy) CStylePropertyEntranceSound(*this);
    return pCopy;
}

class CStylePropertyExitSound : public CStylePropertySound {
public:
    CStylePropertyExitSound() : CStylePropertySound(g_SymExitSound) {}
    CStylePropertyExitSound(const CStylePropertyExitSound& other) : CStylePropertySound(other) {}
    CStylePropertyExitSound* Clone() const;
};

CStylePropertyExitSound* CreateStylePropertyExitSound() {
    return new CStylePropertyExitSound();
}

CStylePropertyExitSound* CStylePropertyExitSound::Clone() const {
    CStylePropertyExitSound* pCopy = new CStylePropertyExitSound();
    new (pCopy) CStylePropertyExitSound(*this);
    return pCopy;
}

// =============================================================================
// 7. CStylePropertyContextUIPosition factories
//    - CreateStylePropertyContextMenuPosition (client.dll:0xb51a10, 95 B)
//    - CreateStylePropertyTooltipPosition     (client.dll:0xb52510, 95 B)
// src: RTTI (.?AVCStylePropertyContextMenuPosition@panorama@@ at client.dll:0xcca458)
// src: RTTI (.?AVCStylePropertyTooltipPosition@panorama@@ at client.dll:0xcca120)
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

class CStylePropertyContextMenuPosition : public CStylePropertyContextUIPosition {
public:
    CStylePropertyContextMenuPosition() : CStylePropertyContextUIPosition(g_SymCtxMenuPos) {}
};

CStylePropertyContextMenuPosition* CreateStylePropertyContextMenuPosition() {
    return new CStylePropertyContextMenuPosition();
}

class CStylePropertyTooltipPosition : public CStylePropertyContextUIPosition {
public:
    CStylePropertyTooltipPosition() : CStylePropertyContextUIPosition(g_SymTooltipPos) {}
};

CStylePropertyTooltipPosition* CreateStylePropertyTooltipPosition() {
    return new CStylePropertyTooltipPosition();
}

} // namespace panorama
