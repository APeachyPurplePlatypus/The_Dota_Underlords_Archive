// src: disasm client.dll:0x0468d0 (97 B), 0xc7dba0 (atexit dtor), 0x81c820 (24 B element struct)
//      dynamic initializer for a file-scope CUtlLinkedList<ClientListEntry_t, unsigned short> with non-zero initial capacity

#include "source2/tier1/utllinkedlist.h"

// src: guess - 24-byte linked list entry (client.dll:0x81c84e..0x81c85c)
struct ClientListEntry_t {
    void* m_pObject;   // +0x00
    int* m_pHandle;    // +0x08
    int m_nFlags;      // +0x10
};
static_assert(sizeof(ClientListEntry_t) == 24, "ClientListEntry_t size");
static_assert(sizeof(UtlLinkedListElem_t<ClientListEntry_t, unsigned short>) == 32, "ListElem_t size");

static CUtlLinkedList<ClientListEntry_t, unsigned short> s_ClientEntryList(0, 64);
