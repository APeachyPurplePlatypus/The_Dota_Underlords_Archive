// src: str "C:\buildworker\dac_rel_win64\build\src\game\client\c_baseentity.cpp" (line 0x13d0);
//      client.dll:0x7cdc60 (357 B)
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include <stdint.h>
#include "source2/client_entities.h"
#include "source2/tier0_fastmutex.h"
#include "source2/tier1/utllinkedlist.h"

static const char* const kBaseEntityCpp = "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_baseentity.cpp";
static const int kNumClientEntityLists = 10; // src: client.dll:0x7d0a08 (`cmp ebp, 0xa`)

// src: guess - 16-byte entry yielding 0x18-byte UtlLinkedListElem_t in client.dll:0x7cdc60 and 0x7d08a0
struct ClientEntityListEntry_t {
    C_BaseEntity* m_pEntity; // +0x00
    uint64_t m_nReserved;    // +0x08
};
static_assert(sizeof(UtlLinkedListElem_t<ClientEntityListEntry_t, unsigned short>) == 0x18, "list elem stride");

// src: guess - 0x38-byte per-list slot at client.dll:0x1164bd0 (stride 0x38 verified at 0x7cdc88, 0x7d0a00)
struct ClientEntityList_t {
    CUtlLinkedList<ClientEntityListEntry_t, unsigned short> m_List; // +0x00
    CThreadFastMutex m_Mutex;                                       // +0x28
};
static_assert(offsetof(ClientEntityList_t, m_Mutex) == 0x28, "ClientEntityList_t::m_Mutex offset");
static_assert(sizeof(ClientEntityList_t) == 0x38, "ClientEntityList_t size");

extern ClientEntityList_t g_ClientEntityLists[kNumClientEntityLists]; // src: client.dll:0x1164bd0

class C_BaseEntity_ListOps : public C_BaseEntity {
public:
    // src: guess - unlink entity from g_ClientEntityLists[nList] (client.dll:0x7cdc60, 357 B)
    void RemoveFromClientEntityList(int nList);
};

void C_BaseEntity_ListOps::RemoveFromClientEntityList(int nList) { // src: client.dll:0x7cdc60 (357 B)
    CAutoLockT<CThreadFastMutex> lock(g_ClientEntityLists[nList].m_Mutex, kBaseEntityCpp, 0x13d0);
    unsigned short* pListEntries = reinterpret_cast<unsigned short*>(&m_ListEntry);
    unsigned short idx = pListEntries[nList];
    if (idx != g_ClientEntityLists[nList].m_List.InvalidIndex()) {
        g_ClientEntityLists[nList].m_List.Remove(idx);
        pListEntries[nList] = g_ClientEntityLists[nList].m_List.InvalidIndex();
    }
}
