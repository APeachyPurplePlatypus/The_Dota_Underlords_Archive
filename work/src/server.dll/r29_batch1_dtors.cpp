// src: RTTI (CWeaponList); guess - pointer-owned CUtlVector release helpers (2-DLL twins with client.dll)

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utllinkedlist.h"

// src: RTTI .?AVCWeaponList@@ (server.dll:0x7cdb30)
struct WeaponListEntry_t {
    uint64_t m_Data;
};

class CWeaponList {
public:
    uint64_t m_PrefixFields[3];
    CUtlLinkedList<WeaponListEntry_t, unsigned short> m_List;

    void PurgeList();
};

void CWeaponList::PurgeList() {
    m_List.RemoveAll();
    m_List.m_Memory.Purge();
    m_List.ResetDbgInfo();
    m_List.m_FirstFree = m_List.InvalidIndex();
    m_List.m_NumAlloced = 0;
    m_List.m_LastAlloc = m_List.m_Memory.InvalidIterator();
}

// src: guess - deletes owned CUtlVector at +0x40 and resets count at +0x08 (server.dll:0xb0f880)
class COwnedVectorResetState {
public:
    uint64_t m_pVTable;
    int m_nCount;
    int m_nFlags;
    uint64_t m_StateFields[6];
    CUtlVector<uint32_t>* m_pEntries;

    void ClearEntries();
};

void COwnedVectorResetState::ClearEntries() {
    m_nCount = 0;
    delete m_pEntries;
    m_pEntries = nullptr;
}

// src: guess - deletes owned CUtlVector at +0x40 (server.dll:0xb105f0)
class COwnedVectorState {
public:
    uint64_t m_StateFields[8];
    CUtlVector<uint32_t>* m_pEntries;

    void ClearEntries();
};

void COwnedVectorState::ClearEntries() {
    delete m_pEntries;
    m_pEntries = nullptr;
}

// src: guess - compile-time layout guards matching server.dll disassembly
static_assert(sizeof(WeaponListEntry_t) == 0x08, "WeaponListEntry_t size");
static_assert(sizeof(UtlLinkedListElem_t<WeaponListEntry_t, unsigned short>) == 0x10, "list elem size");
static_assert(offsetof(CWeaponList, m_List) == 0x18, "m_List");
static_assert(offsetof(COwnedVectorResetState, m_nCount) == 0x08, "m_nCount");
static_assert(offsetof(COwnedVectorResetState, m_pEntries) == 0x40, "m_pEntries");
static_assert(offsetof(COwnedVectorState, m_pEntries) == 0x40, "m_pEntries");
