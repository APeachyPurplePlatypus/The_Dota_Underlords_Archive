// src: FUN_bef1f0 (client.dll @ 0xbef1f0, 94 B chain)
// Recursive tree clear: zero this node's flag, then recurse into each child.
// The child array base and count are reloaded every iteration (the recursive
// call may alias *this), so the loop keeps a counter and a separate byte offset.
#include <stdint.h>
#include <stddef.h>

struct Node {
    uint64_t unk000;   // +0x000
    uint64_t unk008;   // +0x008
    uint64_t unk010;   // +0x010
    uint64_t unk018;   // +0x018
    uint64_t unk020;   // +0x020
    uint64_t unk028;   // +0x028
    uint64_t unk030;   // +0x030
    uint64_t unk038;   // +0x038
    uint64_t unk040;   // +0x040
    uint64_t unk048;   // +0x048
    uint64_t unk050;   // +0x050
    uint64_t unk058;   // +0x058
    uint64_t unk060;   // +0x060
    uint64_t unk068;   // +0x068
    uint64_t unk070;   // +0x070
    uint64_t unk078;   // +0x078
    uint64_t unk080;   // +0x080
    uint64_t unk088;   // +0x088
    uint64_t unk090;   // +0x090
    uint64_t unk098;   // +0x098
    uint64_t unk0a0;   // +0x0a0
    uint64_t unk0a8;   // +0x0a8
    uint64_t unk0b0;   // +0x0b0
    uint64_t unk0b8;   // +0x0b8
    uint64_t unk0c0;   // +0x0c0
    uint64_t unk0c8;   // +0x0c8
    uint64_t unk0d0;   // +0x0d0
    uint64_t unk0d8;   // +0x0d8
    uint64_t unk0e0;   // +0x0e0
    uint64_t unk0e8;   // +0x0e8
    uint64_t unk0f0;   // +0x0f0
    uint64_t unk0f8;   // +0x0f8
    uint64_t unk100;   // +0x100
    uint8_t m_flag;     // +0x108
    uint64_t unk110;   // +0x110
    uint64_t unk118;   // +0x118
    uint64_t unk120;   // +0x120
    uint64_t unk128;   // +0x128
    uint64_t unk130;   // +0x130
    uint64_t unk138;   // +0x138
    int m_count;        // +0x140
    Node** m_children;  // +0x148
    void ClearFlag();
};
static_assert(offsetof(Node, m_flag) == 0x108, "flag");
static_assert(offsetof(Node, m_count) == 0x140, "count");
static_assert(offsetof(Node, m_children) == 0x148, "children");

void Node::ClearFlag() {
    m_flag = 0;
    for (int i = 0; i < m_count; i++) {
        m_children[i]->ClearFlag();
    }
}
