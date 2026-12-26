// Reconstructed Source 2 client.dll P2 math/hash/handle helpers batch 21b (gem-w1, r15)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) float V_tanf(float x); // src: tier0.dll!V_tanf
__declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pStr, const char* pDebug, bool bInsert); // src: vstdlib.dll!RegisterStringToken
}

extern uint32_t MurmurHash2LowerB21b(const char* pStr, uint32_t nSeed); // src: client.dll:0xbf8b40
extern bool g_bRegisterStringTokensB21b;                                // src: client.dll:0x112d9a8

struct Vec3B21b {
    float x, y, z;
};

// =============================================================================
// 1. Jenkins 32-bit hash table lookup (client.dll:0xaebb80, 227 B)
// =============================================================================
struct SHashEntryB21b {
    int32_t m_nHashCode; // +0x00 (sign bit = empty, bit 30 = tombstone)
    uint32_t m_nKey;     // +0x04
    int32_t m_nVal;      // +0x08
};
static_assert(sizeof(SHashEntryB21b) == 0x0c, "SHashEntryB21b size");

struct SHashTableB21b {
    SHashEntryB21b* m_pEntries; // +0x00
    uint32_t m_nAlloc;          // +0x08
    uint32_t m_Reserved0C;      // +0x0c
    uint32_t m_nCount;          // +0x10

    static uint32_t HashKey(uint32_t k) {
        k = (k + 0x7ed55d16u) + (k << 12);
        k = (k ^ 0xc761c23cu) ^ (k >> 19);
        k = (k + 0x165667b1u) + (k << 5);
        k = (k + 0xd3a2646cu) ^ (k << 9);
        k = (k + 0xfd7046c5u) + (k << 3);
        k = (k ^ 0xb55a4f09u) ^ (k >> 16);
        return k;
    }

    static int32_t HashToBucket(int32_t nHash, uint32_t nMask) {
        return (nHash & static_cast<int32_t>(nMask)) | (nHash >> 31);
    }

    // src: guess - Jenkins-hashed linear-probing table lookup (client.dll:0xaebb80)
    int32_t Find(uint32_t nKey) const;
};

int32_t SHashTableB21b::Find(uint32_t nKey) const {
    const uint32_t nHash = HashKey(nKey);
    if (m_nCount != 0) {
        const uint32_t nMask = m_nAlloc - 1;
        const uint32_t nStart = nHash & nMask;
        if (HashToBucket(m_pEntries[nStart].m_nHashCode, nMask) == static_cast<int32_t>(nStart)) {
            uint32_t nIdx = nStart;
            while (true) {
                int32_t nEntryHash = m_pEntries[nIdx].m_nHashCode;
                if (HashToBucket(nEntryHash, nMask) == static_cast<int32_t>(nStart)) {
                    if (((nEntryHash ^ static_cast<int32_t>(nHash)) & 0x3fffffff) == 0 && m_pEntries[nIdx].m_nKey == nKey) {
                        return static_cast<int32_t>(nIdx);
                    }
                    if ((nEntryHash & 0x40000000) != 0) {
                        return -1;
                    }
                }
                nIdx = (nIdx + 1) & nMask;
            }
        }
    }
    return -1;
}

// =============================================================================
// 2-3. String-token hash lookup helpers (0xaee0a0, 186 B; 0xaee160, 158 B)
// =============================================================================
struct SStringEntryB21b {
    uint64_t m_Reserved00; // +0x00
    const char* m_pName;   // +0x08
    uint64_t m_Reserved10; // +0x10
    uint64_t m_Reserved18; // +0x18
};
static_assert(sizeof(SStringEntryB21b) == 0x20, "SStringEntryB21b size");

struct SStringGroupB21b {
    uint64_t m_Reserved00;       // +0x00
    uint64_t m_Reserved08;       // +0x08
    uint64_t m_Reserved10;       // +0x10
    SStringEntryB21b* m_pEntries;// +0x18
    uint64_t m_Reserved20;       // +0x20
};
static_assert(sizeof(SStringGroupB21b) == 0x28, "SStringGroupB21b size");

class CTokenTableOwnerB21b {
public:
    uint8_t m_Opaque00[0x238];  // +0x00..+0x238 // RULE-EXCEPTION: filler-member, opaque owner prefix
    SStringGroupB21b* m_pGroups;// +0x238
    uint8_t m_Opaque240[0xa0];  // +0x240..+0x2e0 // RULE-EXCEPTION: filler-member, opaque owner gap
    SHashTableB21b m_Table;     // +0x2e0

    // src: guess - hashes group entry name and looks up value (client.dll:0xaee0a0)
    int32_t FindByGroupEntry(int32_t nGroup, int32_t nEntry) const;

    // src: guess - hashes string token and looks up value (client.dll:0xaee160)
    int32_t FindByName(const char* pName) const;
};
static_assert(offsetof(CTokenTableOwnerB21b, m_pGroups) == 0x238, "m_pGroups");
static_assert(offsetof(CTokenTableOwnerB21b, m_Table) == 0x2e0, "m_Table");

static uint32_t HashStringTokenB21b(const char* pName) {
    if (!pName || pName[0] == '\0') {
        return 0;
    }
    uint32_t nHash = MurmurHash2LowerB21b(pName, 0x31415926u);
    if (g_bRegisterStringTokensB21b) {
        RegisterStringToken(nHash, pName, nullptr, true);
    }
    return nHash;
}

int32_t CTokenTableOwnerB21b::FindByGroupEntry(int32_t nGroup, int32_t nEntry) const {
    const char* pName = m_pGroups[nGroup].m_pEntries[nEntry].m_pName;
    uint32_t nHash = HashStringTokenB21b(pName);
    int32_t nIdx = m_Table.Find(nHash);
    if (static_cast<uint32_t>(nIdx) < m_Table.m_nAlloc && m_Table.m_pEntries[nIdx].m_nHashCode >= 0) {
        return m_Table.m_pEntries[nIdx].m_nVal;
    }
    return -1;
}

int32_t CTokenTableOwnerB21b::FindByName(const char* pName) const {
    struct CTokenLocal {
        uint32_t m_nHashCode;
        explicit CTokenLocal(const char* pStr) {
            if (pStr && pStr[0] != '\0') {
                m_nHashCode = MurmurHash2LowerB21b(pStr, 0x31415926u);
                if (g_bRegisterStringTokensB21b) {
                    RegisterStringToken(m_nHashCode, pStr, nullptr, true);
                }
            } else {
                m_nHashCode = 0;
            }
        }
    };
    CTokenLocal token(pName);
    int32_t nIdx = m_Table.Find(token.m_nHashCode);
    if (static_cast<uint32_t>(nIdx) < m_Table.m_nAlloc && m_Table.m_pEntries[nIdx].m_nHashCode >= 0) {
        return m_Table.m_pEntries[nIdx].m_nVal;
    }
    return -1;
}

// =============================================================================
// 4-5. 1-indexed item dispatch helpers (0xaeef90, 134 B; 0xaef020, 128 B)
// =============================================================================
struct SItemDescB21b {
    uint8_t m_Opaque00[0x20]; // +0x00 // RULE-EXCEPTION: filler-member, opaque descriptor prefix
    uint8_t m_Field20[0x24];  // +0x20 // RULE-EXCEPTION: filler-member, opaque descriptor block A
    uint8_t m_Field44[0x3f];  // +0x44 // RULE-EXCEPTION: filler-member, opaque descriptor block B
    uint8_t m_Byte83;         // +0x83
    uint8_t m_Byte84;         // +0x84
};
static_assert(offsetof(SItemDescB21b, m_Byte83) == 0x83, "m_Byte83");
static_assert(offsetof(SItemDescB21b, m_Byte84) == 0x84, "m_Byte84");

struct SItemSlotB21b {
    uint64_t m_Reserved00;   // +0x00
    SItemDescB21b* m_pDesc;  // +0x08
    uint8_t m_Data10[0x0c];  // +0x10 // RULE-EXCEPTION: filler-member, opaque item slot block
    uint8_t m_Data1C[0x14];  // +0x1c // RULE-EXCEPTION: filler-member, opaque item slot tail
};
static_assert(sizeof(SItemSlotB21b) == 0x30, "SItemSlotB21b size");

extern void ResetResultB21b(void* pOut); // src: client.dll:0xadc700
extern void DispatchItemHelperB21b(uint8_t nMode, void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, void* pOut, uint8_t nFlag); // src: client.dll:0xaee710
extern uint8_t g_DefaultTargetB21b; // src: client.dll:0x104a820

class CItemDispatcherB21b {
public:
    uint8_t m_Opaque00[0x2b8]; // +0x00..+0x2b8 // RULE-EXCEPTION: filler-member, opaque owner prefix
    SItemSlotB21b* m_pSlots;   // +0x2b8

    // src: guess - dispatches 1-indexed item slot with explicit target and output (client.dll:0xaeef90)
    bool DispatchA(uint8_t nIdx, void* pTarget, void* pArg, void* pOut);

    // src: guess - dispatches 1-indexed item slot using global default target (client.dll:0xaef020)
    bool DispatchB(uint8_t nIdx, void* pArg, void* pOut);
};
static_assert(offsetof(CItemDispatcherB21b, m_pSlots) == 0x2b8, "m_pSlots");

static void DispatchSlotHelperB21b(SItemSlotB21b* pSlots, uint8_t nIdx, void* pArg, void* pTarget, void* pOut) {
    SItemSlotB21b* pSlot = &pSlots[nIdx - 1];
    SItemDescB21b* pDesc = pSlot->m_pDesc;
    uint8_t nFlag = pDesc->m_Byte84;
    uint8_t nMode = pDesc->m_Byte83;
    DispatchItemHelperB21b(nMode, pSlot->m_Data10, pSlot->m_Data1C, pDesc->m_Field20, pDesc->m_Field44, pArg, pTarget, pOut, nFlag);
}

bool CItemDispatcherB21b::DispatchA(uint8_t nIdx, void* pTarget, void* pArg, void* pOut) {
    if (nIdx == 0) {
        ResetResultB21b(pOut);
        return false;
    }
    DispatchSlotHelperB21b(m_pSlots, nIdx, pArg, pTarget, pOut);
    return true;
}

bool CItemDispatcherB21b::DispatchB(uint8_t nIdx, void* pArg, void* pOut) {
    if (nIdx == 0) {
        ResetResultB21b(pOut);
        return false;
    }
    DispatchSlotHelperB21b(m_pSlots, nIdx, pArg, &g_DefaultTargetB21b, pOut);
    return true;
}

// =============================================================================
// 6. Shape/ray query forwarder (client.dll:0xae5220, 192 B)
// =============================================================================
extern void EvalShapeQueryB21b(void* pOut, const Vec3B21b* pA, const Vec3B21b* pB, const Vec3B21b* pC, float f1, float f2, float f3, float f4, float f5, float f6, float f7); // src: client.dll:0xae4f60

class CShapeOwnerB21b {
public:
    uint8_t m_Opaque00[0x18];  // +0x00 // RULE-EXCEPTION: filler-member, opaque prefix
    float m_flParam0;          // +0x18
    float m_flParam1;          // +0x1c
    uint8_t m_Opaque20[0x164]; // +0x20..+0x184 // RULE-EXCEPTION: filler-member, opaque gap
    Vec3B21b m_vVecA;          // +0x184
    Vec3B21b m_vVecB;          // +0x190
    Vec3B21b m_vVecC;          // +0x19c

    // src: guess - copies cached vectors and forwards query parameters (client.dll:0xae5220)
    void Query(void* pOut, float f1, float f2, float f3, float f4, float f5) const;
};
static_assert(offsetof(CShapeOwnerB21b, m_vVecA) == 0x184, "m_vVecA");
static_assert(offsetof(CShapeOwnerB21b, m_vVecB) == 0x190, "m_vVecB");
static_assert(offsetof(CShapeOwnerB21b, m_vVecC) == 0x19c, "m_vVecC");

void CShapeOwnerB21b::Query(void* pOut, float f1, float f2, float f3, float f4, float f5) const {
    Vec3B21b a = m_vVecA;
    Vec3B21b c = m_vVecC;
    Vec3B21b b = m_vVecB;
    EvalShapeQueryB21b(pOut, &a, &c, &b, f1, m_flParam0, m_flParam1, f2, f3, f4, f5);
}

// =============================================================================
// 7. Perspective projection matrix builder (client.dll:0xae5840, 213 B)
// =============================================================================
struct SCameraParamsB21b {
    uint8_t m_Opaque00[0x18]; // +0x00 // RULE-EXCEPTION: filler-member, opaque camera prefix
    float m_flFovDeg;         // +0x18
    float m_Reserved1C;       // +0x1c
    float m_flNear;           // +0x20
    float m_flFar;            // +0x24
};

struct SMatrix4x4B21b {
    float m[4][4];
};

// src: guess - builds perspective projection matrix from camera FOV/clip planes and viewport size (client.dll:0xae5840)
void BuildPerspectiveMatrixB21b(SMatrix4x4B21b* pOut, const SCameraParamsB21b& cam, int32_t nWidth, int32_t nHeight) {
    constexpr float kHalfDegToRad = 0.00872664712369442f;
    float flFar = cam.m_flFar;
    float flNear = cam.m_flNear;
    float flHalfTan = V_tanf(cam.m_flFovDeg * kHalfDegToRad);
    pOut->m[0][1] = 0.0f;
    pOut->m[0][2] = 0.0f;
    pOut->m[0][3] = 0.0f;
    pOut->m[1][0] = 0.0f;
    pOut->m[1][2] = 0.0f;
    pOut->m[1][3] = 0.0f;
    pOut->m[2][0] = 0.0f;
    pOut->m[2][1] = 0.0f;
    pOut->m[3][0] = 0.0f;
    pOut->m[3][1] = 0.0f;
    pOut->m[3][3] = 0.0f;
    pOut->m[0][0] = 1.0f / flHalfTan;
    pOut->m[3][2] = -1.0f;
    float flAspect = static_cast<float>(nWidth) / static_cast<float>(nHeight);
    pOut->m[1][1] = 1.0f / (flHalfTan / flAspect);
    float flInvDepth = 1.0f / (flNear - flFar);
    pOut->m[2][3] = (flNear * flFar) * flInvDepth;
    pOut->m[2][2] = flFar * flInvDepth;
}
