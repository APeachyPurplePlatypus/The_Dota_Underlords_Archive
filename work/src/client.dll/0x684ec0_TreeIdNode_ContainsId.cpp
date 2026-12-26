// src: guess - recursive tree search for matching integer ID in entries and children (client.dll:0x684ec0)
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

struct TreeIdEntry {
    int32_t m_nId;       // +0x00
    uint8_t m_Data[0x1c]; // +0x04..+0x20 // RULE-EXCEPTION: filler-member, opaque entry payload
};
static_assert(sizeof(TreeIdEntry) == 0x20, "TreeIdEntry size");

struct TreeIdNode {
    uint8_t m_Header[0x18];  // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque node header
    int32_t m_nEntryCount;   // +0x18
    uint32_t m_nPad1c;       // +0x1c
    TreeIdEntry* m_pEntries; // +0x20
    uint64_t m_nPad28;       // +0x28
    int32_t m_nChildCount;   // +0x30
    uint32_t m_nPad34;       // +0x34
    TreeIdNode* m_pChildren; // +0x38
    uint64_t m_nPad40;       // +0x40

    bool ContainsId(int nId) const;
};
static_assert(sizeof(TreeIdNode) == 0x48, "TreeIdNode size");
static_assert(offsetof(TreeIdNode, m_nEntryCount) == 0x18, "m_nEntryCount offset");
static_assert(offsetof(TreeIdNode, m_pEntries) == 0x20, "m_pEntries offset");
static_assert(offsetof(TreeIdNode, m_nChildCount) == 0x30, "m_nChildCount offset");
static_assert(offsetof(TreeIdNode, m_pChildren) == 0x38, "m_pChildren offset");

bool TreeIdNode::ContainsId(int nId) const {
    const TreeIdEntry* pEnd = m_pEntries + m_nEntryCount;
    for (const TreeIdEntry* p = m_pEntries; p != pEnd; ++p) {
        if (p->m_nId == nId) {
            return true;
        }
    }
    const TreeIdNode* pChildEnd = m_pChildren + m_nChildCount;
    for (const TreeIdNode* pChild = m_pChildren; pChild != pChildEnd; ++pChild) {
        if (pChild->ContainsId(nId)) {
            return true;
        }
    }
    return false;
}
