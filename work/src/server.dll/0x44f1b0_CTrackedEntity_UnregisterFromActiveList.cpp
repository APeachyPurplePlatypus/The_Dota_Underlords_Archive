// src: schema (CUtlVector<void*>::FindAndRemove), server.dll:0x44f1b0 (153 B)
#include <cstdint>
#include <cstring>

struct CUtlVectorPtr_44f1b0 {
    int32_t m_nCount;
    int32_t m_nReserved;
    void** m_pElements;

    void Remove(int32_t nElem) {
        int32_t nMove = m_nCount - nElem - 1;
        if (nMove > 0) {
            std::memmove(&m_pElements[nElem], &m_pElements[nElem + 1], static_cast<size_t>(nMove) * sizeof(void*));
        }
        --m_nCount;
    }

    int32_t Find(void* pItem) const {
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == pItem) {
                return i;
            }
        }
        return -1;
    }

    bool FindAndRemove(void* pItem) {
        int32_t nElem = Find(pItem);
        if (nElem != -1) {
            Remove(nElem);
            return true;
        }
        return false;
    }
};

extern CUtlVectorPtr_44f1b0 g_ActiveList_44f1b0;

struct CTrackedEntity_44f1b0 {
    uint8_t m_aPrefix[0x65c];
    bool m_bPendingRemoval; // +0x65c
    bool m_bRegistered;     // +0x65d

    void UnregisterFromActiveList();
};

void CTrackedEntity_44f1b0::UnregisterFromActiveList() {
    m_bPendingRemoval = true;
    if (m_bRegistered) {
        g_ActiveList_44f1b0.FindAndRemove(this);
        m_bRegistered = false;
    }
}
