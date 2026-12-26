#pragma once
// src: RTTI (.?AVCNavArea@@, .?AVCNavPoly@@, .?AVCNavVolume@@,
//            .?AVCNavVolumeVector@@, .?AVCNavVolumeAll@@ in server.dll);
//      imp:tier0.dll!g_pMemAlloc;
//      schema (work/schemas/server.dll.json CNavVolumeVector : CNavVolume, sizeof == 0xa0).
// Standalone Source 2 server navlib header
// (reads frozen navlib_volumes.h, navlib_p15.h, tier0_memalloc.h, tier1/utlvector.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero ODR duplicates).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <xmmintrin.h>
#include <new>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/navlib_volumes.h"
#include "source2/navlib_p15.h"

extern void* NavAllocBytes(size_t nSize);       // src: server.dll:0x993470
extern void NavVolumeDestroyFields(void* pVol); // src: server.dll:0x095180
extern void NavVolumePoolFree(void* pPool);     // src: server.dll:0xbd9e10
extern void* g_pNavVolumeAllPool;               // src: server.dll:0x1135c90
extern void* g_pNavVolumeVectorPool;            // src: server.dll:0x1135c88

// ---------------------------------------------------------------------------
// 1. Extended IMemAlloc with GetSize (+0xa8) for CNavArea ladder list growth
// ---------------------------------------------------------------------------
class INavMemAlloc {
public:
    virtual void v00();
    virtual void* Alloc(size_t nSize);                  // slot 1 (+0x08)
    virtual void v02();
    virtual void* Realloc(void* pMem, size_t nSize);    // slot 3 (+0x18)
    virtual void v04();
    virtual void Free(void* pMem);                      // slot 5 (+0x28)
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20();
    virtual size_t GetSize(void* pMem);                 // slot 21 (+0xa8)
};

static inline INavMemAlloc* GetNavMemAlloc() {
    return static_cast<INavMemAlloc*>(static_cast<void*>(g_pMemAlloc));
}

// ---------------------------------------------------------------------------
// 2. CNavArea extended operations (derives directly from frozen CNavArea, sizeof 0xf0)
// ---------------------------------------------------------------------------
struct NavLadderArray_t {
    int32_t m_nCount;          // +0x00
    CNavLadder* m_aLadders[1]; // +0x08
};

struct NavAreaLadderLinks_t {
    NavLadderArray_t* m_pLadders[2]; // +0x00 (0=up, 1=down)
    void* m_pReserved10;             // +0x10
    void* m_pOtherLinks;             // +0x18

    NavAreaLadderLinks_t() {
        m_pLadders[0] = nullptr;
        m_pLadders[1] = nullptr;
        m_pOtherLinks = nullptr;
    }
};
static_assert(sizeof(NavAreaLadderLinks_t) == 0x20, "NavAreaLadderLinks_t size");

class CNavAreaDispatchOps : public CNavArea {
public:
    void Disconnect(CNavArea* pOther);          // src: server.dll:0xbb9ec0

    void DisconnectAllInDir(int nDir);          // server.dll:0xbba200 (1ch, 93 B)
    void AddLadderDown(CNavLadder* pLadder);    // server.dll:0xbb8a40 (1ch, 266 B)
    void AddLadderUp(CNavLadder* pLadder);      // server.dll:0xbb8b50 (1ch, 260 B)
};
static_assert(sizeof(CNavAreaDispatchOps) == 0xf0, "CNavAreaDispatchOps size");

// ---------------------------------------------------------------------------
// 3. CNavArea 2D radius mark functor (server.dll:0xbad400, 1ch, 82 B, exact-refs)
// ---------------------------------------------------------------------------
struct NavVec2_t {
    float x;
    float y;
};
static_assert(sizeof(NavVec2_t) == 8, "NavVec2_t size");

struct NavMarkRadiusFunctor {
    uint64_t m_nContext;        // +0x00
    const NavVec2_t* m_pOrigin; // +0x08

    bool operator()(CNavArea** ppArea) const; // server.dll:0xbad400 (1ch, 82 B, exact-refs)
};
static_assert(offsetof(NavMarkRadiusFunctor, m_pOrigin) == 0x08, "NavMarkRadiusFunctor::m_pOrigin");

// ---------------------------------------------------------------------------
// 4. CNavVolumeVector / CNavVolumeAll release operations (derives from frozen CNavVolumeVector)
// ---------------------------------------------------------------------------
class CNavVolumeVectorOps : public CNavVolumeVector {
public:
    void ReleaseVectorVolume(); // server.dll:0xbb07e0 (1ch, 25 B)
};
static_assert(sizeof(CNavVolumeVectorOps) == 0xa0, "CNavVolumeVectorOps size");

class CNavVolumeAllOps : public CNavVolumeVector {
public:
    void ReleaseAllVolume();    // server.dll:0xbb07c0 (1ch, 25 B)
};
static_assert(sizeof(CNavVolumeAllOps) == 0xa0, "CNavVolumeAllOps size");
