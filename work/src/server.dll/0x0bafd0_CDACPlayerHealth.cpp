// src: RTTI CDACPlayerHealth
#include <cstdint>

struct FieldTable;

struct FieldKey {
    uint32_t    hash;
    const char* name;
};

struct SerializeCtx {
    void*       m_pVTable;
    void*       m_pOwner;
    void*       m_pUnused0;
    void*       m_pUnused1;
    void*       m_pUnused2;
    void*       m_pUnused3;
    void*       m_pUnused4;
    void*       m_pUnused5;
    void*       m_pUnused6;
    void*       m_pUnused7;
    void*       m_pUnused8;
    void*       m_pUnused9;
    FieldTable* m_pFieldTable;  // +0x60
};

template <typename T>
struct CUtlVectorSlots {
    T*      m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;
    int32_t m_Size;
};

struct CDACPlayerLinkableComponent {
    virtual ~CDACPlayerLinkableComponent();
    CUtlVectorSlots<int32_t> m_vecParentPlayerSlots;
};

struct CDACPlayerHealth : CDACPlayerLinkableComponent {
    int32_t m_nHealth;
    int32_t m_nHealableDamage;
    int64_t m_nMaximumHealth;

    void Unserialize(SerializeCtx* ctx);
};

void*  FindField(FieldTable* table, FieldKey* key, int* pIndex);
void   KeyInit(FieldKey* key, bool bFlag);
void   KeyDestroy(FieldKey* key);
void   ReadVector(SerializeCtx* ctx, void* src, void* dst);
void   ReadValue(SerializeCtx* ctx, FieldKey* key, void* dst, int* pDefault);

void CDACPlayerHealth::Unserialize(SerializeCtx* ctx)
{
    int index = 0;
    FieldKey key;
    key.hash = 0x78f69c34;
    key.name = "m_vecParentPlayerSlots";

    void* found = FindField(ctx->m_pFieldTable, &key, &index);
    if (found) {
        ReadVector(ctx, found, &m_vecParentPlayerSlots);
    } else {
        KeyInit(&key, true);
        ReadVector(ctx, &key, &m_vecParentPlayerSlots);
        KeyDestroy(&key);
    }

    int defVal = 0;

    key.hash = 0x0626db87;
    key.name = "m_nHealth";
    ReadValue(ctx, &key, &m_nHealth, &defVal);

    key.hash = 0xb9465f71;
    key.name = "m_nHealableDamage";
    ReadValue(ctx, &key, &m_nHealableDamage, &defVal);

    key.hash = 0x80acf892;
    key.name = "m_nMaximumHealth";
    ReadValue(ctx, &key, &m_nMaximumHealth, &defVal);
}
