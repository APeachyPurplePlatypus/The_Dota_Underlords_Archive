// src: guess - CUtlMap lookup with virtual rebuild fallback (client.dll:0x0766c0)
#include <stdint.h>

#define SOURCE2_UTLRBTREE_LEGACY_TRIVIAL
#include "source2/tier1/utlrbtree.h"

struct MapNodePair_t {
    uint32_t m_Key;        // +0x00 (node +0x08)
    uint32_t m_aValue[5];  // +0x04..+0x18 (node +0x0c..+0x20)
};
static_assert(sizeof(UtlRBTreeNode_t<MapNodePair_t, unsigned short>) == 0x20, "node stride must be 0x20");

static inline bool MapKeyLess(const uint32_t& a, const uint32_t& b) {
    return a < b;
}

class CRebuildingLookupMap {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Rebuild(uint32_t nKey); // +0x80

    void* LookupValue(uint32_t nKey);

    uint8_t m_aFields[0x78]; // +0x08..+0x80
    CUtlRBTree<MapNodePair_t, unsigned short, bool(*)(const MapNodePair_t&, const MapNodePair_t&)> m_Map; // +0x80
};

void* CRebuildingLookupMap::LookupValue(uint32_t nKey) {
    int idx = m_Map.Find(reinterpret_cast<const MapNodePair_t&>(nKey));
    if (idx == m_Map.InvalidIndex()) {
        Rebuild(nKey);
        idx = m_Map.Find(reinterpret_cast<const MapNodePair_t&>(nKey));
    }
    return &m_Map.Element(static_cast<unsigned short>(idx)).m_aValue;
}
