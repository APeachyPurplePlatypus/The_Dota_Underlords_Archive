// src: STL std::sort instantiations discovered via NINTHER_40 scan on client.dll:
//      1) client.dll:0xbed070 & 0xbed230 [tier1] - SortBBoxObj* center-axis asc
//      2) client.dll:0x2f6020 & 0x2ee1b0 [game]  - SortEntityHandleObj* CBaseHandle entry index asc
// Canonical tier1 recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include (for 0xbed070/0xbed230)
// Canonical game recipe:  14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include (for 0x2f6020/0x2ee1b0)
#include <algorithm>
#include <stddef.h>
#include <stdint.h>

// --- 1. client.dll:0xbed070 & 0xbed230 [tier1] ---
struct SortVec3 {
    float x;
    float y;
    float z;

    float operator[](int i) const { return (&x)[i]; }
};

static inline SortVec3 ComputeBBoxCenter(const SortVec3& vMins, const SortVec3& vMaxs) {
    SortVec3 vOut;
    vOut.x = (vMaxs.x + vMins.x) * 0.5f;
    vOut.y = (vMaxs.y + vMins.y) * 0.5f;
    vOut.z = (vMaxs.z + vMins.z) * 0.5f;
    return vOut;
}

struct SortBBoxObj {
    uint64_t m_ullFields[14]; // +0x00..+0x6f
    SortVec3 m_vMins;         // +0x70
    SortVec3 m_vMaxs;         // +0x7c
};
static_assert(offsetof(SortBBoxObj, m_vMins) == 0x70, "m_vMins");
static_assert(offsetof(SortBBoxObj, m_vMaxs) == 0x7c, "m_vMaxs");

struct SortBBoxAxisLess {
    int m_nAxis;

    bool operator()(const SortBBoxObj* a, const SortBBoxObj* b) const {
        SortVec3 vCenterA = ComputeBBoxCenter(a->m_vMins, a->m_vMaxs);
        SortVec3 vCenterB = ComputeBBoxCenter(b->m_vMins, b->m_vMaxs);
        return vCenterA[m_nAxis] < vCenterB[m_nAxis];
    }
};

void ForceSortBBoxObjs(SortBBoxObj** pFirst, SortBBoxObj** pLast, int nAxis) {
    std::sort(pFirst, pLast, SortBBoxAxisLess{nAxis});
}

// --- 2. client.dll:0x2f6020 & 0x2ee1b0 [game] ---
static constexpr uint32_t kInvalidHandle = 0xFFFFFFFFu;
static constexpr uint32_t kEntryMask = 0x7FFFu;
static constexpr int kEntryBits = 15;

static inline uint32_t GetHandleEntryIndex(uint32_t hVal) {
    return (hVal == kInvalidHandle) ? kEntryMask : (hVal & kEntryMask);
}

static inline uint32_t AdjustHandleSerial(uint32_t hVal, uint32_t nFlags) {
    uint32_t nSerial = (hVal >> kEntryBits) - (nFlags & 1u);
    return GetHandleEntryIndex(hVal) | (nSerial << kEntryBits);
}

struct SortEntityHandleObj {
    uint64_t m_ullField00;
    uint64_t m_ullField08;
    uint32_t m_hHandle;    // +0x10
    uint32_t m_nField14;
    uint64_t m_ullField18;
    uint64_t m_ullField20;
    uint64_t m_ullField28;
    uint32_t m_nFlags;     // +0x30
};
static_assert(offsetof(SortEntityHandleObj, m_hHandle) == 0x10, "m_hHandle");
static_assert(offsetof(SortEntityHandleObj, m_nFlags) == 0x30, "m_nFlags");

struct SortEntityHandleLess {
    bool operator()(const SortEntityHandleObj* a, const SortEntityHandleObj* b) const {
        uint32_t hA = AdjustHandleSerial(a->m_hHandle, a->m_nFlags);
        uint32_t hB = AdjustHandleSerial(b->m_hHandle, b->m_nFlags);
        return GetHandleEntryIndex(hA) < GetHandleEntryIndex(hB);
    }
};

void ForceSortEntityHandleObjs(SortEntityHandleObj** pFirst, SortEntityHandleObj** pLast) {
    std::sort(pFirst, pLast, SortEntityHandleLess{});
}
