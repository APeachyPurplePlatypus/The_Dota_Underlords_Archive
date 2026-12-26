// src: RTTI .?AVCSaveRestoreBlockSet@@;
//      server.dll:0x735e80 (116 B), twin client.dll:0x6f6c30 (116 B).
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

class ISaveRestoreBlockHandler;

class CSaveRestoreBlockSet {
public:
    virtual ~CSaveRestoreBlockSet();

    void RemoveBlockHandler(ISaveRestoreBlockHandler* pHandler);

    int Find(ISaveRestoreBlockHandler* pHandler) const {
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pMemory[i] == pHandler) {
                return i;
            }
        }
        return -1;
    }

    void Remove(int elem) {
        if (elem != -1) {
            int num = m_nCount - elem - 1;
            if (num > 0) {
                memmove(&m_pMemory[elem], &m_pMemory[elem + 1], static_cast<size_t>(num) * sizeof(ISaveRestoreBlockHandler*));
            }
            --m_nCount;
        }
    }

    const char* m_pszName;                           // +0x08
    ISaveRestoreBlockHandler* m_pHandler10;          // +0x10
    int32_t m_nCount;                                // +0x18
    ISaveRestoreBlockHandler** m_pMemory;            // +0x20
};
static_assert(offsetof(CSaveRestoreBlockSet, m_nCount) == 0x18, "m_nCount");
static_assert(offsetof(CSaveRestoreBlockSet, m_pMemory) == 0x20, "m_pMemory");

void CSaveRestoreBlockSet::RemoveBlockHandler(ISaveRestoreBlockHandler* pHandler) {
    int i = Find(pHandler);
    if (i == -1) {
        return;
    }
    Remove(i);
}
