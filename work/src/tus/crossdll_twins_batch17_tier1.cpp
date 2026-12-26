// Cross-DLL reloc-aware twins batch 17 - tier1 domain (gem-w2 r10)
// Canonical recipe: tier1 (14.29.30148, valve profile, flags: /Ob3 /fp:fast /Iwork/include)
// Zero shared header edits.
//
// Groups:
//   1. client.dll:0xa551a0 / server.dll:0xb276c0  ( 74 B x 2 = 148 B) recursive handle getter
//   2. client.dll:0xab2fa0 / server.dll:0xb66220  (186 B x 2 = 372 B) pattern/sequence matcher
//   3. client.dll:0xa572e0 / server.dll:0xb296b0  (261 B x 2 = 522 B) hash-table dispatch by uint8 key
//   4. client.dll:0xa4a570 / server.dll:0xb1bf70  (162 B x 2 = 324 B) container constructor

#include <stddef.h>
#include <stdint.h>

// ---------------------------------------------------------------------------
// Group 1: client.dll:0xa551a0 / server.dll:0xb276c0 (74 B x 2 = 148 B)
// ---------------------------------------------------------------------------

struct HandleValue_t {
    int32_t m_Value;
    explicit HandleValue_t(int32_t v) : m_Value(v) {}
    HandleValue_t(const HandleValue_t& other) : m_Value(other.m_Value) {}
};

struct HandleNode_t;

struct HandleLink_t {
    uint8_t m_Reserved00[0x18];
    HandleNode_t* m_pOwner; // +0x18
};

struct HandleNode_t {
    uint8_t m_Reserved00[0x38];
    HandleLink_t* m_pParentLink; // +0x38
    uint8_t m_Reserved40[0x08];
    uint32_t m_nFlags;           // +0x48
    uint8_t m_Reserved4C[0xA4];
    int32_t m_nHandle;           // +0xF0

    // src: guess - recursive handle lookup (client.dll:0xa551a0 / server.dll:0xb276c0)
    HandleValue_t GetResolvedHandle() const;
};
static_assert(offsetof(HandleNode_t, m_pParentLink) == 0x38, "m_pParentLink offset");
static_assert(offsetof(HandleNode_t, m_nFlags) == 0x48, "m_nFlags offset");
static_assert(offsetof(HandleNode_t, m_nHandle) == 0xF0, "m_nHandle offset");

HandleValue_t HandleNode_t::GetResolvedHandle() const {
    if (m_nFlags & 8) {
        return HandleValue_t(m_nHandle);
    }
    if (m_pParentLink) {
        return m_pParentLink->m_pOwner->GetResolvedHandle();
    }
    return HandleValue_t(-1);
}

// ---------------------------------------------------------------------------
// Group 2: client.dll:0xab2fa0 / server.dll:0xb66220 (186 B x 2 = 372 B)
// ---------------------------------------------------------------------------

extern int32_t g_nWildcardToken; // client.dll:0x111c908

struct MatchToken_t {
    int32_t m_nToken;
    uint8_t m_Reserved04[0x0C];
};
static_assert(sizeof(MatchToken_t) == 0x10, "MatchToken_t size");

struct MatchPattern_t {
    int32_t m_nCount;
    int32_t m_nAlloc;
    MatchToken_t* m_pTokens;
};

struct MatchResult_t {
    uint64_t m_Field00;
    uint64_t m_Field08;
    uint64_t m_Field10;
};
static_assert(sizeof(MatchResult_t) == 0x18, "MatchResult_t size");

struct TokenMatcher_t {
    uint8_t m_Reserved00[0x320];
    int32_t m_nInputCount;          // +0x320
    int32_t m_nInputAlloc;          // +0x324
    MatchToken_t* m_pInputTokens;   // +0x328
    uint8_t m_Reserved330[0x88];
    MatchResult_t* m_pResults;      // +0x3B8
    int32_t m_nResultCount;         // +0x3C0
    uint8_t m_Reserved3C4[0x0C];
    MatchPattern_t** m_ppPatterns;  // +0x3D0

    // src: guess - find first matching token pattern (client.dll:0xab2fa0 / server.dll:0xb66220)
    MatchResult_t* FindMatchingPattern() const;
};
static_assert(offsetof(TokenMatcher_t, m_nInputCount) == 0x320, "m_nInputCount offset");
static_assert(offsetof(TokenMatcher_t, m_pInputTokens) == 0x328, "m_pInputTokens offset");
static_assert(offsetof(TokenMatcher_t, m_pResults) == 0x3B8, "m_pResults offset");
static_assert(offsetof(TokenMatcher_t, m_nResultCount) == 0x3C0, "m_nResultCount offset");
static_assert(offsetof(TokenMatcher_t, m_ppPatterns) == 0x3D0, "m_ppPatterns offset");

MatchResult_t* TokenMatcher_t::FindMatchingPattern() const {
    for (int i = 0; i < m_nResultCount; ++i) {
        const MatchPattern_t* pPattern = m_ppPatterns[i];
        MatchResult_t* pResult = &m_pResults[i];
        if (m_nInputCount != pPattern->m_nCount) {
            continue;
        }
        bool bMatch = true;
        for (int j = 0; j < m_nInputCount; ++j) {
            int32_t nPatToken = pPattern->m_pTokens[j].m_nToken;
            if (m_pInputTokens[j].m_nToken != nPatToken && g_nWildcardToken != nPatToken) {
                bMatch = false;
                break;
            }
        }
        if (bMatch) {
            return pResult;
        }
    }
    return nullptr;
}

// ---------------------------------------------------------------------------
// Group 3: client.dll:0xa572e0 / server.dll:0xb296b0 (261 B x 2 = 522 B)
// ---------------------------------------------------------------------------

extern uint32_t MurmurHash2(const void* key, int len, uint32_t seed);

using DispatchCallbackFn = bool (*)(void* pContext, void* pArg1, void* pArg2, void* pArg3, void* pArg4);

#pragma pack(push, 4)
struct DispatchHashEntry_t {
    uint32_t m_nHash;           // +0x00 (bit 31: empty, bit 30: end-of-chain)
    uint8_t m_nKey;             // +0x04
    uint8_t m_Reserved05[0x07]; // +0x05
    void* m_pContext;           // +0x0C
    DispatchCallbackFn m_pFn;   // +0x14
};
#pragma pack(pop)
static_assert(sizeof(DispatchHashEntry_t) == 0x1C, "DispatchHashEntry_t size");
static_assert(offsetof(DispatchHashEntry_t, m_pContext) == 0x0C, "m_pContext offset");
static_assert(offsetof(DispatchHashEntry_t, m_pFn) == 0x14, "m_pFn offset");

struct DispatchTable_t {
    uint8_t m_Reserved00[0xE90];
    DispatchHashEntry_t* m_pEntries; // +0xE90
    uint32_t m_nCapacity;            // +0xE98
    uint32_t m_ReservedE9C;          // +0xE9C
    uint32_t m_nUsed;                // +0xEA0

    // src: guess - hash map callback dispatch by byte key (client.dll:0xa572e0 / server.dll:0xb296b0)
    int FindEntry(uint8_t nKey) const;
    bool DispatchByKey(uint8_t nKey, void* pArg1, void* pArg2, void* pArg3, void* pArg4) const;
};
static_assert(offsetof(DispatchTable_t, m_pEntries) == 0xE90, "m_pEntries offset");
static_assert(offsetof(DispatchTable_t, m_nCapacity) == 0xE98, "m_nCapacity offset");
static_assert(offsetof(DispatchTable_t, m_nUsed) == 0xEA0, "m_nUsed offset");

int DispatchTable_t::FindEntry(uint8_t nKey) const {
    uint32_t nKeyExt = nKey;
    uint32_t nHash = MurmurHash2(&nKeyExt, sizeof(nKeyExt), 0x3501a674u);
    if (m_nUsed == 0) {
        return -1;
    }
    uint32_t nMask = m_nCapacity - 1;
    uint32_t nBucket = nHash & nMask;
    const DispatchHashEntry_t* pEntries = m_pEntries;
    int32_t nFirst = static_cast<int32_t>(pEntries[nBucket].m_nHash);
    if (((static_cast<uint32_t>(nFirst) & nMask) | static_cast<uint32_t>(nFirst >> 31)) != nBucket) {
        return -1;
    }
    uint32_t nIdx = nBucket;
    for (;;) {
        int32_t nEntryHash = static_cast<int32_t>(pEntries[nIdx].m_nHash);
        uint32_t nEntryBucket = (static_cast<uint32_t>(nEntryHash) & nMask) | static_cast<uint32_t>(nEntryHash >> 31);
        if (nEntryBucket == nBucket) {
            if (((static_cast<uint32_t>(nEntryHash) ^ nHash) & 0x3fffffffu) == 0 &&
                pEntries[nIdx].m_nKey == nKey) {
                return static_cast<int>(nIdx);
            }
            if ((static_cast<uint32_t>(nEntryHash) & 0x40000000u) != 0) {
                return -1;
            }
        }
        nIdx = (nIdx + 1) & nMask;
    }
}

bool DispatchTable_t::DispatchByKey(uint8_t nKey, void* pArg1, void* pArg2, void* pArg3, void* pArg4) const {
    int idx = FindEntry(nKey);
    if (idx == -1) {
        return false;
    }
    const DispatchHashEntry_t& entry = m_pEntries[idx];
    return entry.m_pFn(entry.m_pContext, pArg1, pArg2, pArg3, pArg4);
}

// ---------------------------------------------------------------------------
// Group 4: client.dll:0xa4a570 / server.dll:0xb1bf70 (162 B x 2 = 324 B)
// ---------------------------------------------------------------------------

extern void SetPoolGrowMode(void* pSelf, int32_t nElemSize, int32_t nGrow, int32_t nMax);

struct SubList_t {
    void* m_pMemory;        // +0x00
    int32_t m_nAllocCount;  // +0x08
    int32_t m_nGrowSize;    // +0x0C
    int32_t m_nRoot;        // +0x10
    int32_t m_nNumElements; // +0x14
    void* m_pReserved18;    // +0x18
    void* m_pReserved20;    // +0x20
    void* m_pReserved28;    // +0x28

    SubList_t()
        : m_pMemory(nullptr),
          m_nAllocCount(0),
          m_nGrowSize(0),
          m_nRoot(-1),
          m_nNumElements(0),
          m_pReserved18(nullptr),
          m_pReserved20(nullptr),
          m_pReserved28(nullptr) {}
};

struct PooledRegistry_t {
    SubList_t m_List;          // +0x00
    int32_t m_nHead;           // +0x30
    int32_t m_nCount;          // +0x34
    int32_t m_nReserved38;     // +0x38
    int16_t m_nTail;           // +0x3C
    void* m_pReserved40;       // +0x40
    void* m_pReserved48;       // +0x48
    PooledRegistry_t* m_pPrev; // +0x50
    PooledRegistry_t* m_pNext; // +0x58
    void* m_pReserved60;       // +0x60
    void* m_pReserved68;       // +0x68
    void* m_pReserved70;       // +0x70

    // src: guess - container default ctor (client.dll:0xa4a570 / server.dll:0xb1bf70)
    PooledRegistry_t();
};
static_assert(offsetof(PooledRegistry_t, m_nCount) == 0x34, "m_nCount offset");
static_assert(offsetof(PooledRegistry_t, m_nTail) == 0x3C, "m_nTail offset");
static_assert(offsetof(PooledRegistry_t, m_pPrev) == 0x50, "m_pPrev offset");
static_assert(offsetof(PooledRegistry_t, m_pNext) == 0x58, "m_pNext offset");
static_assert(offsetof(PooledRegistry_t, m_pReserved70) == 0x70, "m_pReserved70 offset");

PooledRegistry_t::PooledRegistry_t()
    : m_List(),
      m_nHead(0),
      m_nCount(0),
      m_nReserved38(0),
      m_nTail(-1),
      m_pReserved40(nullptr),
      m_pReserved48(nullptr),
      m_pPrev(this),
      m_pNext(this),
      m_pReserved60(nullptr),
      m_pReserved68(nullptr),
      m_pReserved70(nullptr) {
    if (m_List.m_nNumElements != -1) {
        SetPoolGrowMode(this, 0x14, -1, 0xffff);
        m_List.m_nNumElements = -1;
    }
    m_nCount = 0;
}
