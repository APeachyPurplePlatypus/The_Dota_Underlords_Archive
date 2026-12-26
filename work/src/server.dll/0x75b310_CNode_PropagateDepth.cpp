// src: FUN_75b310 (server.dll @ 0x75b310, 62 B chain; twin client.dll 0x71b420)
// Recursive depth propagation over a child/sibling node list. Member names are guesses; offsets come from the shipped code.
#include <stdint.h>
#include <stddef.h>

class CNode {
public:
    void PropagateDepth(int value);
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48;
    CNode* m_pFirstChild;   // guess: +0x50
    CNode* m_pNextSibling;  // guess: +0x58
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint32_t unk120; uint8_t unk124; uint8_t unk125; uint8_t unk126; uint8_t unk127; uint8_t unk128; uint8_t unk129; uint8_t unk12a;
    uint8_t m_nDepth;       // guess: +0x12b
};
static_assert(offsetof(CNode, m_pFirstChild) == 0x50, "layout");
static_assert(offsetof(CNode, m_pNextSibling) == 0x58, "layout");
static_assert(offsetof(CNode, m_nDepth) == 0x12b, "layout");

void CNode::PropagateDepth(int value)
{
    CNode* p = m_pFirstChild;
    m_nDepth = (uint8_t)value;
    if (p) {
        int next = value + 1;
        do {
            p->PropagateDepth(next);
            p = p->m_pNextSibling;
        } while (p);
    }
}
