// src: guess - RBTree lookup returning entry pointer (server.dll:0xb46680, 129 B, 2-DLL twin)
#include <stddef.h>
#include <stdint.h>

struct KeyedEntryKey_t {
    uint64_t m_nLow;
    uint32_t m_nHigh;

    bool operator<(const KeyedEntryKey_t& other) const {
        if (m_nHigh != other.m_nHigh)
            return m_nHigh < other.m_nHigh;
        return m_nLow < other.m_nLow;
    }
};

struct KeyedEntryNode_t {
    int m_Left;
    int m_Right;
    int m_Parent;
    int m_Tag;
    KeyedEntryKey_t m_Key;
    void* m_pValue;
};
static_assert(sizeof(KeyedEntryNode_t) == 0x28, "KeyedEntryNode_t size");

class CKeyedEntryMap {
public:
    uint64_t m_Reserved00[60];
    KeyedEntryNode_t* m_pElements; // +0x1e0
    uint64_t m_Reserved1e8;        // +0x1e8
    int m_Root;                    // +0x1f0

    void* FindValue(const KeyedEntryKey_t& key) const;
};

void* CKeyedEntryMap::FindValue(const KeyedEntryKey_t& key) const {
    int i = m_Root;
    while (i != -1) {
        if (key < m_pElements[i].m_Key) {
            i = m_pElements[i].m_Left;
        } else if (m_pElements[i].m_Key < key) {
            i = m_pElements[i].m_Right;
        } else {
            break;
        }
    }
    if (i == -1)
        return nullptr;
    return m_pElements[i].m_pValue;
}
