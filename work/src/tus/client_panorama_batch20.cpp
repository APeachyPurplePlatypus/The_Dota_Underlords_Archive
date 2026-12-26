// Reconstructed Source 2 client.dll panorama/tier1/blend batch 20 (gem-w1, r14)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <math.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern "C" {
__declspec(dllimport) int Plat_IsInDebugSession(int bForce = 0); // src: tier0.dll!Plat_IsInDebugSession
}

class IMemAllocB20 {
public:
    virtual void v00() = 0;
    virtual void* Alloc(size_t nSize) = 0;                 // slot 1 (+0x08)
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void Free(void* pMem) = 0;                     // slot 5 (+0x28)
};

extern "C" __declspec(dllimport) IMemAllocB20* g_pMemAlloc; // src: tier0.dll!g_pMemAlloc

void* operator new(size_t nSize);            // src: client.dll:0x8d90d0
void operator delete(void* p, size_t nSize); // src: client.dll:0xacbeb0

// =============================================================================
// 1. SBlendVariant::operator= (client.dll:0xc24fd0, 169 B)
//    SBlendPayload::SBlendPayload() declared out-of-line so /Ob3 cannot inline.
// =============================================================================
struct VectorB20 {
    float x, y, z;
    VectorB20& operator=(const VectorB20& other) { // src: public SDK mathlib/vector.h Vector::operator=
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    float NormalizeInPlace(); // src: client.dll:0xadd1d0
};
extern VectorB20 g_DefaultDirB20; // src: client.dll:0x104a920
extern bool AlmostEqualFloat(float a, float b, float eps); // src: client.dll:0x249570

static inline bool VecWithinB20(const VectorB20& a, const VectorB20& b, float tol) {
    if (fabsf(a.x - b.x) > tol) return false;
    if (fabsf(a.y - b.y) > tol) return false;
    return fabsf(a.z - b.z) <= tol;
}

struct SBlendSub00B20 {
    float m_flX;     // +0x00
    float m_flY;     // +0x04
    float m_flZ;     // +0x08
    uint32_t m_w0c;  // +0x0c
    float m_v1;      // +0x10
    float m_flSeq;   // +0x14

    // src: guess - compares vector and trailing float within 0.01f (client.dll:0xae41d0)
    bool IsDifferent(const SBlendSub00B20& o) const;
};
static_assert(sizeof(SBlendSub00B20) == 0x18, "SBlendSub00B20 size");

bool SBlendSub00B20::IsDifferent(const SBlendSub00B20& o) const {
    return !(AlmostEqualFloat(m_flX, o.m_flX, 0.01f) &&
             AlmostEqualFloat(m_flY, o.m_flY, 0.01f) &&
             AlmostEqualFloat(m_flZ, o.m_flZ, 0.01f) &&
             AlmostEqualFloat(m_flSeq, o.m_flSeq, 0.01f));
}

struct SBlendSub18B20 {
    VectorB20 m_v00; // +0x00
    VectorB20 m_v0c; // +0x0c
    VectorB20 m_v18; // +0x18
    uint32_t m_w9;   // +0x24
    uint32_t m_w10;  // +0x28
    uint32_t m_w11;  // +0x2c
    uint8_t m_bFlag; // +0x30
    float m_fl34;    // +0x34

    // src: guess - compares 3 vectors and trailing float within 0.01f (client.dll:0xc65240)
    bool IsDifferent(const SBlendSub18B20& o) const;

    SBlendSub18B20& operator=(const SBlendSub18B20& o) {
        m_v00 = o.m_v00;
        m_v0c = o.m_v0c;
        m_v18 = o.m_v18;
        m_w9 = o.m_w9;
        m_w10 = o.m_w10;
        m_w11 = o.m_w11;
        m_bFlag = o.m_bFlag;
        m_fl34 = o.m_fl34;
        return *this;
    }
};
static_assert(sizeof(SBlendSub18B20) == 0x38, "SBlendSub18B20 size");

bool SBlendSub18B20::IsDifferent(const SBlendSub18B20& o) const {
    return !(VecWithinB20(m_v00, o.m_v00, 0.01f) &&
             VecWithinB20(m_v0c, o.m_v0c, 0.01f) &&
             VecWithinB20(m_v18, o.m_v18, 0.01f) &&
             AlmostEqualFloat(m_fl34, o.m_fl34, 0.01f));
}

struct SBlendPayloadB20 {
    SBlendSub00B20 m_Sub00; // +0x00
    SBlendSub18B20 m_Sub18; // +0x18
    float m_flAlpha;        // +0x50

    // src: guess - initializes both sub-payloads with 5.0f and copies sequence tags (client.dll:0xc25980)
    SBlendPayloadB20();
};
static_assert(sizeof(SBlendPayloadB20) == 0x54, "SBlendPayloadB20 size");

struct SBlendVariantB20 {
    union {
        SBlendPayloadB20 m_Payload;
    };
    int32_t m_nTag; // +0x54

    // src: guess - tagged variant assignment operator (client.dll:0xc24fd0)
    SBlendVariantB20& operator=(const SBlendVariantB20& other);
};
static_assert(offsetof(SBlendVariantB20, m_nTag) == 0x54, "m_nTag");

SBlendVariantB20& SBlendVariantB20::operator=(const SBlendVariantB20& other) {
    if (this != &other) {
        if (other.m_nTag == 1) {
            if (m_nTag != 1) {
                new (&m_Payload) SBlendPayloadB20();
            }
            m_Payload.m_Sub00 = other.m_Payload.m_Sub00;
            m_Payload.m_Sub18 = other.m_Payload.m_Sub18;
            m_Payload.m_flAlpha = other.m_Payload.m_flAlpha;
        }
        m_nTag = other.m_nTag;
    }
    return *this;
}

// =============================================================================
// 2. CTextParserState ctor (client.dll:0xc1e4e0, 217 B)
// =============================================================================
class CUtlBufferB20 {
public:
    void* m_pMemory;        // +0x00
    int32_t m_nAllocCount;  // +0x08
    int32_t m_nGrowSize;    // +0x0c
    uint8_t m_Opaque[0x30]; // +0x10..+0x40 // RULE-EXCEPTION: filler-member, opaque CUtlBuffer tail

    CUtlBufferB20(int32_t nGrowSize, int32_t nInitSize, int32_t nFlags); // src: client.dll:0xc10180
    ~CUtlBufferB20() {
        if ((m_nGrowSize & 0xc0000000) == 0 && m_pMemory) {
            g_pMemAlloc->Free(m_pMemory);
        }
    }
};
static_assert(sizeof(CUtlBufferB20) == 0x40, "CUtlBufferB20 size");

struct CUtlMemFixedB20 {
    uint64_t* m_pMemory;   // +0x00
    int32_t m_nAllocCount; // +0x08
    uint32_t m_nGrowSize;  // +0x0c
    uint64_t m_Inline[8];  // +0x10..+0x50

    CUtlMemFixedB20() : m_pMemory(nullptr), m_nAllocCount(8), m_nGrowSize(0x80000000u) {
        if ((reinterpret_cast<uintptr_t>(this) & 7) != 0 && Plat_IsInDebugSession(0)) {
            __debugbreak();
        }
        m_pMemory = m_Inline;
    }
};

struct SParserVec268B20 {
    void* m_pPtr268;    // +0x00
    void* m_pPtr270;    // +0x08
    void* m_pPtr278;    // +0x10
    int32_t m_nState280;// +0x18

    SParserVec268B20() : m_pPtr268(nullptr), m_pPtr270(nullptr), m_pPtr278(nullptr), m_nState280(-1) {}
};

class CTextParserStateB20 {
public:
    uint8_t m_Opaque00[0x100]; // +0x00..+0x100 // RULE-EXCEPTION: filler-member, opaque parser prefix
    void* m_pPtr100;           // +0x100
    uint32_t m_nCount108;      // +0x108
    uint32_t m_nPad10C;        // +0x10c
    CUtlMemFixedB20 m_Fixed;   // +0x110..+0x160
    uint8_t m_Opaque160[0x100];// +0x160..+0x260 // RULE-EXCEPTION: filler-member, opaque parser middle
    int32_t m_nState260;       // +0x260
    int32_t m_nPad264;         // +0x264
    SParserVec268B20 m_Vec268; // +0x268..+0x288
    int32_t m_nState288;       // +0x288
    int32_t m_nReserved28C;    // +0x28c
    void* m_pPtr290;           // +0x290
    int32_t m_nState298;       // +0x298
    uint32_t m_nPad29C;        // +0x29c
    void* m_pPtr2A0;           // +0x2a0
    void* m_pPtr2A8;           // +0x2a8
    uint32_t m_nFlags2B0;      // +0x2b0
    uint32_t m_nPad2B4;        // +0x2b4
    CUtlBufferB20 m_Buf;       // +0x2b8

    void SetDelimiters(const char* pDelims); // src: client.dll:0xc21550

    // src: guess - initializes parser buffers and default whitespace delimiters (client.dll:0xc1e4e0)
    CTextParserStateB20();
};
static_assert(offsetof(CTextParserStateB20, m_Fixed) == 0x110, "m_Fixed");
static_assert(offsetof(CTextParserStateB20, m_Vec268) == 0x268, "m_Vec268");
static_assert(offsetof(CTextParserStateB20, m_nState288) == 0x288, "m_nState288");
static_assert(offsetof(CTextParserStateB20, m_nFlags2B0) == 0x2b0, "m_nFlags2B0");
static_assert(offsetof(CTextParserStateB20, m_Buf) == 0x2b8, "m_Buf");

CTextParserStateB20::CTextParserStateB20()
    : m_nCount108(0)
    , m_Fixed()
    , m_nState260(0)
    , m_Vec268()
    , m_pPtr290(nullptr)
    , m_nState298(0)
    , m_pPtr2A0(nullptr)
    , m_pPtr2A8(nullptr)
    , m_Buf(0, 0, 0) {
    m_nFlags2B0 = 0x01010101u;
    SetDelimiters(" \t\n\r");
    m_pPtr100 = nullptr;
    m_nState288 = 0;
}

// =============================================================================
// 3. Panorama event dispatch helper (client.dll:0xbb6090, 259 B)
// =============================================================================
namespace panorama {

struct SPanoramaSym64B20 {
    uint32_t m_nLo;
    uint32_t m_nHi;
};
extern SPanoramaSym64B20 g_InvalidPanelSymB20; // src: client.dll:0x1052a50
extern uint16_t g_EventSymC_B20;               // src: client.dll:0x104dd64

class IUIEngineB20 {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0;
    virtual SPanoramaSym64B20* MakeSymbol(SPanoramaSym64B20* pOut, const char* pName) = 0; // slot 34 (+0x110)
    virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0;
    virtual void v39() = 0; virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0;
    virtual void v43() = 0; virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0;
    virtual void v47() = 0; virtual void v48() = 0; virtual void v49() = 0;
    virtual void DispatchEvent(void* pEvent) = 0;                                          // slot 50 (+0x190)
};
extern IUIEngineB20* g_pUIEngineB20; // src: client.dll:0x1121670

struct SOwnedStringB20 {
    void* m_pData;
    void CopyFrom(const char* const* ppStr); // src: client.dll:0xaf4d50
};

// src: RTTI (.?AVCUIEventBase@panorama@@)
struct CUIEventBase {
    virtual void v00() {}
    uint16_t m_nSym;           // +0x08
    SPanoramaSym64B20 m_Panel; // +0x0c
    uint32_t m_nPad14;         // +0x14

    explicit CUIEventBase(const char* pName)
        : m_Panel(g_InvalidPanelSymB20)
        , m_nSym(g_EventSymC_B20) {
        if (pName) {
            SPanoramaSym64B20 tmp;
            m_Panel = *g_pUIEngineB20->MakeSymbol(&tmp, pName);
        } else {
            m_Panel = g_InvalidPanelSymB20;
        }
    }
};

// src: RTTI (.?AV?$CUIPanelEvent1@PEBD@panorama@@)
template <typename T>
struct CUIPanelEvent1 : public CUIEventBase {
    SOwnedStringB20 m_Text; // +0x18

    CUIPanelEvent1(const char* pName, T pText)
        : CUIEventBase(pName) {
        m_Text.CopyFrom(&pText);
    }
};
static_assert(sizeof(CUIPanelEvent1<const char*>) == 0x20, "CUIPanelEvent1<const char*> size");

class IVolumeTargetB20 {
public:
    virtual const char* GetName() = 0; // slot 0 (+0x00)
    void AdjustVolume(float flDelta);  // src: client.dll:0xaf6830
};

// src: guess - dispatches empty string event for target and resets volume (client.dll:0xbb6090)
bool DispatchResetVolumeEvent(IVolumeTargetB20* pTarget) {
    IUIEngineB20* pUI = g_pUIEngineB20;
    CUIPanelEvent1<const char*>* pEvt = new CUIPanelEvent1<const char*>(pTarget ? pTarget->GetName() : nullptr, static_cast<const char*>(""));
    pUI->DispatchEvent(pEvt);
    pTarget->AdjustVolume(0.0f);
    return true;
}

} // namespace panorama
