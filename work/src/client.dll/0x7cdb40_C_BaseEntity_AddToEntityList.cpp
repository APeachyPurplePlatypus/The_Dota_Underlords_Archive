// src: str "C:\buildworker\dac_rel_win64\build\src\game\client\c_baseentity.cpp" (line 0x13b8); public Source SDK
//      game/client/c_baseentity.cpp C_BaseEntity::AddToEntityList and tier1/utllinkedlist.h InsertBefore.
// InsertBefore (client.dll:0x7e4100) calls AllocInternal without its argument, a link-time shape: both functions are one /GL group.
#include "source2/client_entity_lists.h"

#define EF_DELETE_IN_PROGRESS (1 << 9) // public Source 2 SDK entityidentity.h

// client.dll:0x7cdb40 (274 B)
void C_BaseEntity::AddToEntityList(int nList, int nValue) {
    bool bDeleteInProgress = (m_pEntity->m_flags & EF_DELETE_IN_PROGRESS) != 0;
    if (bDeleteInProgress)
        return;

    CAutoLockT<CThreadFastMutex> lock(g_ClientEntityLists[nList].m_Mutex,
                                      "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_baseentity.cpp", 0x13b8);
    unsigned short* pListEntries = reinterpret_cast<unsigned short*>(m_ListEntry);
    unsigned short hEntry = pListEntries[nList];
    if (hEntry == g_ClientEntityLists[nList].m_Entities.InvalidIndex()) {
        hEntry = g_ClientEntityLists[nList].m_Entities.AddToTail();
        pListEntries[nList] = hEntry;
        EntityListEntityEntry_t& newEntry = g_ClientEntityLists[nList].m_Entities[hEntry];
        newEntry.m_pEntity = this;
        newEntry.m_nValue = nValue;
    } else {
        EntityListEntityEntry_t& entry = g_ClientEntityLists[nList].m_Entities[hEntry];
        if (entry.m_nValue != nValue)
            entry.m_nValue = nValue;
    }
}
