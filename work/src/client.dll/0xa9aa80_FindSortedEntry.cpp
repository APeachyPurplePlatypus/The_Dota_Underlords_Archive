// src: guess - binary search sorted 48-byte entry array with debug assertion
#include <stdint.h>

extern "C" __declspec(dllimport) bool AssertMsg_ConditionFailed(const char* pMsg, ...);

struct SortedEntry {
    int32_t m_nKey;
    uint32_t m_Reserved04;
    uint64_t m_Fields[5];
};
static_assert(sizeof(SortedEntry) == 0x30, "SortedEntry size");

struct SortedTable {
    int32_t m_nCount;
    int32_t m_nPad;
    SortedEntry* m_pEntries;
};

extern SortedTable g_SortedTable;
extern bool g_bTableDirty;
extern const char g_AssertTableClean[];

const SortedEntry* FindSortedEntry(int32_t nKey) {
    if (g_bTableDirty) {
        if (AssertMsg_ConditionFailed(g_AssertTableClean, nullptr)) {
            __debugbreak();
        }
    }
    int nLow = 0;
    int nHigh = g_SortedTable.m_nCount - 1;
    while (nLow <= nHigh) {
        int nMid = (nLow + nHigh) >> 1;
        int32_t nCur = g_SortedTable.m_pEntries[nMid].m_nKey;
        if (nCur < nKey) {
            nLow = nMid + 1;
        } else if (nCur > nKey) {
            nHigh = nMid - 1;
        } else {
            if (nMid == -1) {
                return nullptr;
            }
            return &g_SortedTable.m_pEntries[nMid];
        }
    }
    return nullptr;
}
