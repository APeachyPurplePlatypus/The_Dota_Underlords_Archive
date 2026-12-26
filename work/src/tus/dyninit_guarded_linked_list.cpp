// Dynamic initialiser of a mutex with a linked list behind it
// src: server.dll:0x051f20 (object 0x11f1c38, destructor 0xc3ccd0), client.dll:0x022190
#include "source2/tier0_threadtools.h"
#include "source2/tier1/utllinkedlist.h"

struct GuardedPointerList_t { // guess: names and the element type (8 bytes: the list elements have 16)
    CThreadMutex m_Mutex;             // +0x00
    uint64_t m_nUnreferenced30;       // +0x30 guess: not written here; perhaps the tail of the mutex (0x38 bytes in entity_common.h)
    CUtlLinkedList<void*> m_List;     // +0x38
};
static_assert(offsetof(GuardedPointerList_t, m_List) == 0x38, "m_List offset");

GuardedPointerList_t g_GuardedPointerList;
