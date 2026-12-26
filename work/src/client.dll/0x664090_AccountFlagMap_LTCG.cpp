// src: str (`public/tier1/utlhashmaplarge.h`, "Tutorial Flags", "Update Popup Flags") - CUtlHashMapLarge<uint16_t, ClientAccountFlagDef_t> LTCG TU (client.dll:0x664090 RehashNodesInBucket 325B, 0x032a90 RegisterTutorialFlags 59B, 0x032ad0 RegisterUpdatePopupFlags 64B)
#include "source2/tier1/utlhashmaplarge.h"

// guess: struct name and field names from static initializers client.dll:0x032a90 ("Tutorial Flags") and 0x032ad0 ("Update Popup Flags")
struct ClientAccountFlagDef_t {
    uint16_t m_unFlagId;      // +0x00
    const char* m_pszName;    // +0x08
    uint32_t m_unType;        // +0x10
    bool m_bSynced;           // +0x14
};
static_assert(sizeof(ClientAccountFlagDef_t) == 0x18, "ClientAccountFlagDef_t size");

typedef CUtlHashMapLarge<uint16_t, ClientAccountFlagDef_t> AccountFlagDefMap_t;

extern template void CVarBitVecBase<int>::Resize(int, bool);

template <>
inline int CUtlVector<AccountFlagDefMap_t::HashBucket_t>::AddMultipleToTail(int num)
{
    int iFirst = m_Size;
    if (num == 0)
        return iFirst;
    GrowVector(num);
    for (int i = 0; i < num; ++i)
        Construct(&Element(iFirst + i));
    return iFirst;
}

template <>
inline void CUtlMemory<AccountFlagDefMap_t::HashBucket_t, int>::Grow(int num)
{
    if (!CanGrow())
        return;
    int nNewAllocationCount = 0;
    int nAllocationRequested = m_nAllocationCount + num;
    nNewAllocationCount = UtlMemory_CalcNewAllocationCount(
        m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(AccountFlagDefMap_t::HashBucket_t));

    if (nNewAllocationCount < nAllocationRequested) {
        if (nNewAllocationCount == 0 && (nNewAllocationCount - 1) >= nAllocationRequested) {
            --nNewAllocationCount;
        } else {
            while (nNewAllocationCount < nAllocationRequested) {
                nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
            }
        }
    }

    m_pMemory = (AccountFlagDefMap_t::HashBucket_t*)UtlMemory_Realloc(
        m_pMemory, (m_nGrowSize & EXTERNAL_FLAGS) == 0,
        (int64_t)nNewAllocationCount * sizeof(AccountFlagDefMap_t::HashBucket_t),
        (int64_t)m_nAllocationCount * sizeof(AccountFlagDefMap_t::HashBucket_t));
    if (m_nGrowSize & EXTERNAL_FLAGS) {
        m_nGrowSize &= GROW_MASK;
    }
    m_nAllocationCount = nNewAllocationCount;
}

static AccountFlagDefMap_t g_mapAccountFlagDefs;

void RegisterTutorialFlags_032a90()
{
    uint16_t key = 1;
    ClientAccountFlagDef_t def;
    def.m_unFlagId = 1;
    def.m_pszName = "Tutorial Flags";
    def.m_unType = 1;
    def.m_bSynced = true;
    g_mapAccountFlagDefs.Insert(key, def);
}

void RegisterUpdatePopupFlags_032ad0()
{
    uint16_t key = 2;
    ClientAccountFlagDef_t def;
    def.m_unFlagId = 2;
    def.m_pszName = "Update Popup Flags";
    def.m_unType = 1;
    def.m_bSynced = true;
    g_mapAccountFlagDefs.Insert(key, def);
}
