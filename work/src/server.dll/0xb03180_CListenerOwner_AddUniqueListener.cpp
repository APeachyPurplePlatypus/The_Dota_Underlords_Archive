// src: disasm (server.dll:0xb03180, 98 B)
#include <cstdint>

struct CUtlPtrVector_b03180 {
    int32_t m_nSize;
    uint32_t m_nReserved;
    void** m_pElements;

    void AddToTail(void* const& elem);

    int32_t Find(void* elem) const {
        for (int32_t i = 0; i < m_nSize; ++i) {
            if (m_pElements[i] == elem) {
                return i;
            }
        }
        return -1;
    }
};

class CListenerOwner_b03180 {
public:
    uint64_t m_aOwnerFields[0x33];
    CUtlPtrVector_b03180 m_vecListeners;

    void AddUniqueListener(void* pListener);
};
static_assert(__builtin_offsetof(CListenerOwner_b03180, m_vecListeners) == 0x198, "vec");

void CListenerOwner_b03180::AddUniqueListener(void* pListener) {
    if (m_vecListeners.Find(pListener) == -1) {
        m_vecListeners.AddToTail(pListener);
    }
}
