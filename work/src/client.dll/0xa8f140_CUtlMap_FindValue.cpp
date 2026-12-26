// src: guess - CUtlRBTree/CUtlMap LookupKey12 find returning entry payload pointer (client.dll:0xa8f140, 133 B)
// Area recipe: tier1 (14.29.30148 valve /Ob3 /fp:fast).

#include <stdint.h>

struct LookupKey12 {
    uint64_t m_nLow;   // +0x00
    uint32_t m_nHigh;  // +0x08
};

struct MapValueHeader {
    uint64_t m_nHeader;  // +0x00
    uint8_t m_Payload;   // +0x08
};

struct MapNode {
    int32_t m_Left;           // +0x00
    int32_t m_Right;          // +0x04
    int32_t m_Parent;         // +0x08
    int32_t m_Tag;            // +0x0c
    LookupKey12 m_Key;        // +0x10
    MapValueHeader* m_pValue; // +0x20
};
static_assert(sizeof(MapNode) == 0x28, "MapNode size");

static inline bool KeyLess(const LookupKey12& a, const LookupKey12& b) {
    if (a.m_nHigh != b.m_nHigh) {
        return a.m_nHigh < b.m_nHigh;
    }
    return a.m_nLow < b.m_nLow;
}

class CLookupTable {
public:
    void* FindValue(const LookupKey12& key) const;

private:
    int32_t FindNode(const LookupKey12& key) const {
        int32_t i = m_Root;
        while (i != -1) {
            const MapNode& node = m_pElements[i];
            if (KeyLess(key, node.m_Key)) {
                i = node.m_Left;
            } else if (KeyLess(node.m_Key, key)) {
                i = node.m_Right;
            } else {
                break;
            }
        }
        return i;
    }

    uint8_t m_aReserved[0x210];  // +0x000..+0x20f
    MapNode* m_pElements;        // +0x210
    uint32_t m_nAlloc;           // +0x218
    uint32_t m_nGrow;            // +0x21c
    int32_t m_Root;              // +0x220
};

// client.dll:0xa8f140 (133 B)
void* CLookupTable::FindValue(const LookupKey12& key) const {
    int32_t i = FindNode(key);
    if (i == -1) {
        return nullptr;
    }
    return &m_pElements[i].m_pValue->m_Payload;
}
