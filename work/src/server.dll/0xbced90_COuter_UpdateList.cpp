// src: FUN_bced90 (server.dll @ 0xbced90, 89 B chain; twin client.dll 0xbe5260)
#include <stdint.h>
#include <stddef.h>

#define SLOT(n) virtual void Slot##n();
class Node {
public:
    SLOT(0) SLOT(1) SLOT(2)
    virtual void Update(void* p);   // vtable +0x18
    Node* m_next;     // +0x08
    uint64_t unk10;   // +0x10
    int m_18;         // +0x18
};
static_assert(offsetof(Node, m_next) == 0x08, "next");
static_assert(offsetof(Node, m_18) == 0x18, "m_18");
extern Node* g_pListHead;           // rva 0x125a578

class COuter {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5)
    virtual int GetValue();         // +0x30
    void UpdateList();
};

void COuter::UpdateList()
{
    for (Node* n = g_pListHead; n; n = n->m_next) {
        int val = GetValue();
        if (n->m_18 != val) {
            n->Update(this);
            n->m_18 = val;
        }
    }
}