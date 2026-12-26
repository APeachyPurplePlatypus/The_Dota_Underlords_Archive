// src: FUN_bfe420 (server.dll @ 0xbfe420, 81 B chain; twin client.dll 0xc22a20)
#include <stdint.h>

class IManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Notify(void* p);   // +0x18
};
extern IManager* g_pManager;        // rva 0x1254370

struct Node {
    Node* next;                     // +0x00
    void* pData;                    // +0x08
};
extern Node* g_pListHead;           // rva 0x125ba58

void FlushDirtyList()
{
    for (Node* n = g_pListHead; n; n = n->next) {
        char* d = (char*)n->pData;
        if (*(uint8_t*)(d + 0x24)) {
            g_pManager->Notify(d);
            *(uint8_t*)(d + 0x24) = 0;
        }
    }
}