// src: disasm (server.dll:0xa1c910, 133 B)
#include <cstdint>

struct CTreeNode_a1c910 {
    uint64_t m_pParent;
    uint64_t m_nFlags;
    const void* m_pPrimary;
    const CTreeNode_a1c910* m_apChildren[10];
    const void* m_apSecondary[2];
};
static_assert(__builtin_offsetof(CTreeNode_a1c910, m_pPrimary) == 0x10, "primary");
static_assert(__builtin_offsetof(CTreeNode_a1c910, m_apChildren) == 0x18, "children");
static_assert(__builtin_offsetof(CTreeNode_a1c910, m_apSecondary) == 0x68, "secondary");

class CTreeSearch_a1c910 {
public:
    bool ContainsTarget(const CTreeNode_a1c910* pNode, const void* pTarget);
};

bool CTreeSearch_a1c910::ContainsTarget(const CTreeNode_a1c910* pNode, const void* pTarget) {
    if (pNode->m_pPrimary == pTarget) {
        return true;
    }
    for (intptr_t i = 0; i < 2; ++i) {
        if (pNode->m_apSecondary[i] == pTarget) {
            return true;
        }
    }
    for (intptr_t i = 0; i < 10; ++i) {
        if (pNode->m_apChildren[i] && ContainsTarget(pNode->m_apChildren[i], pTarget)) {
            return true;
        }
    }
    return false;
}
