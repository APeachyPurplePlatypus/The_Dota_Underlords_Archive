// src: guess - compare two indexed table entries lexicographically by Vec3 at +0x38 (server.dll:0xbc22e0)
#include <stdint.h>

struct SortVec3 {
    float x;
    float y;
    float z;
};

struct SortEntry {
    void* m_pSlots[7];
    SortVec3 m_Pos;
};

struct SortTable {
    void* m_pField00;
    void* m_pField08;
    SortEntry** m_ppEntries;
};

extern SortTable* g_pSortTable; // src: server.dll:0x1259f68

// src: guess - qsort-style comparator ordering entries by x, y, then z
int CompareSortEntries(const int* pA, const int* pB) {
    SortVec3 a = g_pSortTable->m_ppEntries[*pA]->m_Pos;
    SortVec3 b = g_pSortTable->m_ppEntries[*pB]->m_Pos;
    if (a.x < b.x) return -1;
    if (a.x > b.x) return 1;
    if (a.y < b.y) return -1;
    if (a.y > b.y) return 1;
    if (a.z < b.z) return -1;
    if (a.z > b.z) return 1;
    return 0;
}