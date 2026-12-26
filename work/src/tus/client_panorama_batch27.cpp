// Reconstructed Source 2 client.dll panorama style property & UI factories batch 27 (gem-w1, r20)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

inline void* operator new(size_t, void* p) noexcept { return p; }

void* operator new(size_t nSize); // src: client.dll:0x8d90d0

struct IMemAlloc {
    virtual void v00() = 0;
    virtual void* Alloc(size_t nSize) = 0; // slot 1 (+0x08)
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: client.dll:0xc89748 (imp:tier0.dll!g_pMemAlloc)

inline void* operator new(size_t nSize, IMemAlloc* pAlloc) noexcept {
    return pAlloc->Alloc(nSize);
}
inline void operator delete(void*, IMemAlloc*) noexcept {}

extern "C" __declspec(dllimport) void SteamAPI_RegisterCallback(void* pCallback, int iCallback); // src: client.dll:0xc893f8

namespace panorama {

struct PanelHandle_t {
    uint32_t m_nLow;
    uint32_t m_nHigh;
};
extern PanelHandle_t g_InvalidPanelHandle; // src: client.dll:0x1052a50

class IUIPanel {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void LoadLayout(const char* pszPath, bool bOverride, bool bCreateNew) = 0; // slot 12 (+0x60)
};

class CPanel2D;
class IUIWindow;

class IUIPanelClient {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0;
    virtual CPanel2D* GetPanel() = 0; // slot 7 (+0x38)
};

class CPanel2D {
public:
    CPanel2D(CPanel2D* pParent, const char* pszID); // src: client.dll:0xaf5d30
    CPanel2D(IUIWindow* pWindow, const char* pszID); // src: client.dll:0xaf5db0
    virtual IUIPanel* GetPanel();                   // slot 0
    virtual void v01();                             // slot 1
    virtual ~CPanel2D();                            // slot 2
    IUIPanel* m_pPanel;       // +0x08
    uint8_t m_Opaque10[0x10]; // +0x10 // RULE-EXCEPTION: filler-member, opaque panel base
};

struct CPanelPtr {
    PanelHandle_t m_Handle;
    CPanelPtr() : m_Handle(g_InvalidPanelHandle) {}
};

// =============================================================================
// Style property base & value types
// =============================================================================
struct CUILength {
    uint32_t m_nType;  // +0x00 (0x800000 == unset sentinel)
    uint32_t m_nValue; // +0x04

    CUILength() : m_nType(0x800000u), m_nValue(0) {}
};

struct CStyleColorPair {
    uint32_t m_nVal; // +0x00
};

struct CStyleFloatVec4 {
    float m_fl0;
    float m_fl1;
    float m_fl2;
    float m_fl3;
    CStyleFloatVec4() : m_fl0(1.0f), m_fl1(1.0f), m_fl2(1.0f), m_fl3(1.0f) {}
};

extern uint8_t g_bStylePropDefaultOpacityMask; // src: client.dll:0x1122ba3
extern uint8_t g_bStylePropDefaultClip;        // src: client.dll:0x1123145? no: 0x1122b0c
extern uint8_t g_bStylePropDefaultBorder;      // src: client.dll:0x1123145
extern uint8_t g_bStylePropDefaultBorderRad;   // src: client.dll:0x112301a

class CStyleProperty {
public:
    uint8_t m_nPropId; // +0x08
    uint8_t m_bFlags;  // +0x09

    explicit CStyleProperty(uint8_t nPropId) : m_nPropId(nPropId), m_bFlags(0) {}
    virtual ~CStyleProperty(); // slot 0
};
static_assert(sizeof(CStyleProperty) == 0x10, "CStyleProperty size");

// -----------------------------------------------------------------------------
// 1. CreateStylePropertyOpacityMask (client.dll:0xb51f70, 122 B)
// src: RTTI (.?AVCStylePropertyOpacityMask@panorama@@ at client.dll:0xcc7380)
// -----------------------------------------------------------------------------
struct CStyleImageString {
    char* m_pString;
    CStyleImageString() : m_pString(nullptr) {}
};

class CStylePropertyOpacityMask : public CStyleProperty {
public:
    void* m_p10;               // +0x10
    void* m_p18;               // +0x18
    void* m_p20;               // +0x20
    void* m_p28;               // +0x28
    CStyleFloatVec4 m_Color;   // +0x30
    CStyleImageString m_str40; // +0x40
    CStyleImageString m_str48; // +0x48
    CStyleImageString m_str50; // +0x50
    CStyleImageString m_str58; // +0x58
    uint8_t m_b60;             // +0x60

    CStylePropertyOpacityMask()
        : CStyleProperty(g_bStylePropDefaultOpacityMask) {
        m_p10 = nullptr;
        m_p18 = nullptr;
        m_p20 = nullptr;
        m_p28 = nullptr;
        m_b60 = 0;
    }
};
static_assert(sizeof(CStylePropertyOpacityMask) == 0x68, "CStylePropertyOpacityMask size");

// src: RTTI (.?AVCStylePropertyOpacityMask@panorama@@ at client.dll:0xcc7380)
CStylePropertyOpacityMask* CreateStylePropertyOpacityMask() {
    return new CStylePropertyOpacityMask();
}

// -----------------------------------------------------------------------------
// 2. CreateStylePropertyClip (client.dll:0xb518f0, 127 B)
// src: RTTI (.?AVCStylePropertyClip@panorama@@ at client.dll:0xccc180)
// -----------------------------------------------------------------------------
class CStylePropertyClip : public CStyleProperty {
public:
    uint8_t m_b10;         // +0x10
    CUILength m_Len14;     // +0x14
    CUILength m_Len1C;     // +0x1C
    CUILength m_Len24;     // +0x24
    CUILength m_Len2C;     // +0x2C
    uint8_t m_b34;         // +0x34
    CUILength m_Len38;     // +0x38
    CUILength m_Len40;     // +0x40
    CStyleColorPair m_C48; // +0x48
    CStyleColorPair m_C4C; // +0x4C

    CStylePropertyClip()
        : CStyleProperty(g_bStylePropDefaultClip) {
        m_b10 = 0;
        m_b34 = 0;
        m_C48.m_nVal = 0x800000u;
        m_C4C.m_nVal = 0x800000u;
    }
};
static_assert(sizeof(CStylePropertyClip) == 0x50, "CStylePropertyClip size");

// src: RTTI (.?AVCStylePropertyClip@panorama@@ at client.dll:0xccc180)
CStylePropertyClip* CreateStylePropertyClip() {
    return new CStylePropertyClip();
}

// -----------------------------------------------------------------------------
// 3. CreateStylePropertyBorder (client.dll:0xb51730, 123 B)
// src: RTTI (.?AVCStylePropertyBorder@panorama@@ at client.dll:0xcc58e8)
// -----------------------------------------------------------------------------
struct CStyleBorderColor {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
    CStyleBorderColor() {}
};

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
        : CStyleProperty(g_bStylePropDefaultBorder) {
        m_Color[1].r = 0;
        m_Color[1].g = 0;
        m_Color[1].b = 0;
        m_Color[1].a = 0;
        m_Color[2].r = 0;
        m_Color[2].g = 0;
        m_Color[2].b = 0;
        m_Color[2].a = 0;
        m_nVal34 = 0;
        m_nVal10 = 0xFFFFFFFFu;
        CStyleBorderColor c;
        c.r = 0; c.g = 0; c.b = 0; c.a = 0;
        for (int i = 0; i < 4; ++i) {
            m_Color[i] = c;
        }
    }
};
static_assert(sizeof(CStylePropertyBorder) == 0x48, "CStylePropertyBorder size");

// src: RTTI (.?AVCStylePropertyBorder@panorama@@ at client.dll:0xcc58e8)
CStylePropertyBorder* CreateStylePropertyBorder() {
    return new CStylePropertyBorder();
}

// -----------------------------------------------------------------------------
// 4. CStylePropertyBorderRadius::Clone (client.dll:0xb4f830, 185 B)
// src: RTTI (.?AVCStylePropertyBorderRadius@panorama@@ at client.dll:0xcc67a0)
// -----------------------------------------------------------------------------
class CStylePropertyBorderRadius : public CStyleProperty {
public:
    CUILength m_Len[8]; // +0x10..0x4F

    CStylePropertyBorderRadius()
        : CStyleProperty(g_bStylePropDefaultBorderRad) {}

    CStylePropertyBorderRadius& operator=(const CStylePropertyBorderRadius& rhs) {
        m_nPropId = rhs.m_nPropId;
        m_bFlags = rhs.m_bFlags;
        for (int i = 0; i < 8; ++i) {
            m_Len[i] = rhs.m_Len[i];
        }
        return *this;
    }

    CStylePropertyBorderRadius* Clone() const;
};
static_assert(sizeof(CStylePropertyBorderRadius) == 0x50, "CStylePropertyBorderRadius size");

CStylePropertyBorderRadius* CStylePropertyBorderRadius::Clone() const {
    CStylePropertyBorderRadius* pCopy = new CStylePropertyBorderRadius();
    new (pCopy) CStylePropertyBorderRadius(*this);
    return pCopy;
}

// -----------------------------------------------------------------------------
// 5. CSimpleContextMenu::CSimpleContextMenu (client.dll:0xb64890, 111 B)
// src: RTTI (.?AVCSimpleContextMenu@panorama@@ at client.dll:0xcd11e0)
// -----------------------------------------------------------------------------
class CContextMenu : public CPanel2D {
public:
    CPanelPtr m_hPanel20; // +0x20
    CPanelPtr m_hPanel28; // +0x28

    void InitMenu(void* pArg); // src: client.dll:0xb652d0

    CContextMenu(IUIWindow* pWindow, const char* pszID, void* pArg)
        : CPanel2D(pWindow, pszID) {
        InitMenu(pArg);
    }
    ~CContextMenu() override;
};
static_assert(sizeof(CContextMenu) == 0x30, "CContextMenu size");

class CSimpleContextMenu : public CContextMenu {
public:
    CSimpleContextMenu(IUIWindow* pWindow, const char* pszID, void* pArg);
    ~CSimpleContextMenu() override;
};

CSimpleContextMenu::CSimpleContextMenu(IUIWindow* pWindow, const char* pszID, void* pArg)
    : CContextMenu(pWindow, pszID, pArg) {
    m_pPanel->LoadLayout("file://{resources}/layout/contextmenu.xml", false, false);
}

} // namespace panorama
