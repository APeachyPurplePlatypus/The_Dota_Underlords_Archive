// src: server.dll Wave 40 Pure Destructors (canonical 14.29.30148):
//      0x437040 CAnimLayerOwner437040::~CAnimLayerOwner437040 (226 B)
//      0xa55e20 CNavVolumeCalculatedVector::~CNavVolumeCalculatedVector (206 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

void operator delete(void* p, size_t nSize) noexcept; // src: server.dll:0xb7f090

// ============================================================================
// Shared std::function-like callable holder (64 B, m_pImpl at +0x38)
// ============================================================================
class CFuncImplBase {
public:
    virtual void Slot00() = 0;
    virtual void Slot08() = 0;
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void DeleteThis(bool bDeallocate) = 0; // +0x20
};

struct CFuncHolder64 {
    ~CFuncHolder64() {
        if (m_pImpl) {
            m_pImpl->DeleteThis(m_pImpl != reinterpret_cast<CFuncImplBase*>(this));
            m_pImpl = nullptr;
        }
    }

    uint64_t m_aStorage[7]; // +0x00..+0x37
    CFuncImplBase* m_pImpl; // +0x38
};
static_assert(sizeof(CFuncHolder64) == 0x40, "CFuncHolder64");

// ============================================================================
// 1. server.dll:0x437040 (226 B) — CAnimLayerOwner437040::~CAnimLayerOwner437040
// ============================================================================
class CAnimationLayer {
public:
    virtual void AnimLayerSlot00() {}
    ~CAnimationLayer() {}
    uint8_t m_aLayerFields[0xa8];
};
static_assert(sizeof(CAnimationLayer) == 0xb0, "CAnimationLayer");

struct CAnimOwnerSub10 {
    uint64_t m_aVal[2];
};

class CAnimLayerBase437040 {
public:
    ~CAnimLayerBase437040(); // src: server.dll:0x6fad70
    uint8_t m_aBaseFields[0x338];
};

class CAnimLayerOwner437040 : public CAnimLayerBase437040 {
public:
    ~CAnimLayerOwner437040();

    CUtlVector<CAnimationLayer> m_vecLayers; // +0x338
    uint64_t m_nLayerMeta350;                // +0x350
    CAnimOwnerSub10* m_pSub10;               // +0x358
};
static_assert(offsetof(CAnimLayerOwner437040, m_vecLayers) == 0x338, "m_vecLayers");
static_assert(offsetof(CAnimLayerOwner437040, m_pSub10) == 0x358, "m_pSub10");

CAnimLayerOwner437040::~CAnimLayerOwner437040() {
    delete m_pSub10;
}

// ============================================================================
// 2. server.dll:0xa55e20 (206 B) — CNavVolumeCalculatedVector::~CNavVolumeCalculatedVector
// ============================================================================
struct CNavCalcGrid8000 {
    uint8_t m_aGridData[0x8000];
};

class CNavVolume {
public:
    virtual void VolumeSlot00() {}
    ~CNavVolume() {}

    uint64_t m_aVolFields[5]; // +0x08..+0x2f
    CFuncHolder64 m_fnFilter; // +0x30..+0x6f
    uint64_t m_nVolState70;   // +0x70..+0x77
    uint64_t m_nVolState78;   // +0x78..+0x7f
};
static_assert(sizeof(CNavVolume) == 0x80, "CNavVolume");

class CNavVolumeCalculatedVector : public CNavVolume {
public:
    virtual ~CNavVolumeCalculatedVector();

    CUtlVector<uint64_t> m_vecItems; // +0x80
    CNavCalcGrid8000* m_pGrid;       // +0x98
};
static_assert(offsetof(CNavVolumeCalculatedVector, m_vecItems) == 0x80, "m_vecItems");
static_assert(offsetof(CNavVolumeCalculatedVector, m_pGrid) == 0x98, "m_pGrid");

CNavVolumeCalculatedVector::~CNavVolumeCalculatedVector() {
    delete m_pGrid;
}
