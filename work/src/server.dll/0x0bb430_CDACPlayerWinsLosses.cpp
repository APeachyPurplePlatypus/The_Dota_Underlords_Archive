// src: RTTI CDACPlayerWinsLosses
#include <cstdint>

struct KeyInfo {
    uint32_t    hash;
    const char* name;
};

struct KeyTable;

struct UnserializeCtx {
    void*     m_pVTable;
    void*     m_pStream;
    void*     m_pAllocator;
    void*     m_pErrors;
    void*     m_pUser;
    void*     m_pParent;
    void*     m_pClassInfo;
    void*     m_pStack;
    void*     m_pCursor;
    void*     m_pStrings;
    uint64_t  m_nFlags;
    uint64_t  m_nDepth;
    KeyTable* m_pKeyTable;
};

template <typename T>
struct CUtlVectorLike {
    T*      m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    int32_t m_nSize;
};

struct StreakTriple {
    int32_t m_nCurrent;
    int32_t m_nBest;
    int32_t m_nPrevious;
};

void* FindKey(KeyTable* table, KeyInfo* key, int* def);
void  InitKey(KeyInfo* key, bool owned);
void  DestroyKey(KeyInfo* key);
void  ReadField(UnserializeCtx* ctx, void* src, void* dest);
void  ReadValue(UnserializeCtx* ctx, KeyInfo* key, void* dest, int* def);

class CDACPlayerLinkableComponent {
public:
    virtual ~CDACPlayerLinkableComponent() {}
    CUtlVectorLike<int32_t> m_vecParentPlayerSlots;
};

class CDACPlayerWinsLosses : public CDACPlayerLinkableComponent {
public:
    int32_t      m_nWins;
    int32_t      m_nLosses;
    int32_t      m_nWinStreak;
    StreakTriple m_nLossStreak;

    void Unserialize(UnserializeCtx* ctx);
};

void CDACPlayerWinsLosses::Unserialize(UnserializeCtx* ctx)
{
    int    unused = 0;
    KeyInfo key;
    key.hash = 0x78f69c34;
    key.name = "m_vecParentPlayerSlots";

    void* found = FindKey(ctx->m_pKeyTable, &key, &unused);
    if (found) {
        ReadField(ctx, found, &m_vecParentPlayerSlots);
    } else {
        InitKey(&key, true);
        ReadField(ctx, &key, &m_vecParentPlayerSlots);
        DestroyKey(&key);
    }

    int def = 0;

    key.name = "m_nWins";
    key.hash = 0x4029e262;
    ReadValue(ctx, &key, &m_nWins, &def);

    key.hash = 0xdeb78a16;
    key.name = "m_nLosses";
    ReadValue(ctx, &key, &m_nLosses, &def);

    key.name = "m_nWinStreak";
    key.hash = 0xb6a11b4f;
    ReadValue(ctx, &key, &m_nWinStreak, &def);

    key.hash = 0x9f4ea778;
    key.name = "m_nLossStreak";
    ReadValue(ctx, &key, &m_nLossStreak, &def);
}
