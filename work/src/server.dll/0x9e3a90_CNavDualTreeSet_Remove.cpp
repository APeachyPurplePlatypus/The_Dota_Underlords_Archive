// src: disasm (server.dll:0x9e3a90; removes a 16-byte element from two adjacent CUtlRBTree<T, unsigned int> members at +0x00 and +0x30, calling Unlink at 0xa4a160)
// src: guess - CNavDualTreeSet and NavTreeEntry16_t names inferred from two 0x30-byte CUtlRBTree<NavTreeEntry16_t, unsigned int> members with 32-byte nodes
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier1/utlrbtree.h"

#include <stddef.h>
#include <stdint.h>

struct NavTreeEntry16_t {
    uint64_t m_nKey;
    uint64_t m_nValue;
};

static_assert(sizeof(NavTreeEntry16_t) == 0x10, "NavTreeEntry16_t size");
static_assert(sizeof(UtlRBTreeNode_t<NavTreeEntry16_t, unsigned int>) == 0x20, "RBTree Node_t size");

class CNavDualTreeSet {
public:
    void Remove(const NavTreeEntry16_t& entry);

    CUtlRBTree<NavTreeEntry16_t, unsigned int> m_TreeA; // +0x00
    CUtlRBTree<NavTreeEntry16_t, unsigned int> m_TreeB; // +0x30
};

static_assert(offsetof(CNavDualTreeSet, m_TreeB) == 0x30, "m_TreeB");

void CNavDualTreeSet::Remove(const NavTreeEntry16_t& entry) {
    m_TreeA.Remove(entry);
    m_TreeB.Remove(entry);
}
