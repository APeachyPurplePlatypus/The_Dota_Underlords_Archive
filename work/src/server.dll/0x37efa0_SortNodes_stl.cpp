// src: disasm (server.dll:0x37fc00 std::_Med3_unchecked & 0x37efa0 std::_Pop_heap_hole_by_index)
#include <algorithm>
#include <stdint.h>

struct SortNodePayload {
    uint8_t m_fields00[0x18];
    int32_t m_nBaseScore;
    uint8_t m_fields1c[0x17c];
    int32_t m_nOverrideScore;
};

struct SortNode {
    uint8_t m_fields00[0x0c];
    int32_t m_nKind;
    uint8_t m_fields10[0x30];
    SortNodePayload* m_pPayload;
};

// src: guess - computes effective sort priority from override or base score plus kind bonus
static int ComputeNodePriority(const SortNode* pNode) {
    const SortNodePayload* p = pNode->m_pPayload;
    if (p->m_nOverrideScore) {
        return p->m_nOverrideScore;
    }
    int s = p->m_nBaseScore;
    if (pNode->m_nKind >= 3) {
        s += 4;
    } else if (pNode->m_nKind == 2) {
        s += 2;
    }
    return s;
}

struct SortNodeGreater {
    bool operator()(const SortNode* pA, const SortNode* pB) const {
        return ComputeNodePriority(pA) > ComputeNodePriority(pB);
    }
};

// src: guess - instantiates std::_Med3_unchecked and std::_Pop_heap_hole_by_index
void SortNodesByPriorityDesc(SortNode** pFirst, SortNode** pLast) {
    std::sort(pFirst, pLast, SortNodeGreater());
}
