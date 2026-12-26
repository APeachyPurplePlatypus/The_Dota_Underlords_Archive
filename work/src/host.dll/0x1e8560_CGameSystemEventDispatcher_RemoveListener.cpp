// src: RTTI CGameSystemEventDispatcher (host.dll:0x1e8560, remove a listener from every event list)
#include <string.h>
struct CListenerList {
    int m_Size;
    void** m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
    int Find(void* p) const {
        for (int i = 0; i < m_Size; i++)
            if (m_pMemory[i] == p) return i;
        return -1;
    }
    void Remove(int i) {
        int n = m_Size - i - 1;
        if (n > 0) memmove(&m_pMemory[i], &m_pMemory[i + 1], n * sizeof(void*));
        m_Size--;
    }
};
struct CListenerTable {
    int m_Size;
    CListenerList* m_pMemory;
};
class CGameSystemEventDispatcher {
public:
    void* pad;
    CListenerTable* m_pTable;
    void RemoveListener(void* pListener);
};
void CGameSystemEventDispatcher::RemoveListener(void* pListener) {
    int n = m_pTable->m_Size;
    for (int i = 0; i < n; i++) {
        CListenerList& l = m_pTable->m_pMemory[i];
        int idx = l.Find(pListener);
        if (idx != -1) l.Remove(idx);
    }
}
