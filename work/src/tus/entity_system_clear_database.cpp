// entity2/entitysystem.cpp: server.dll:0xb21720 (144 B), every entity of the system is deleted
// src: public Source 2 SDK entity2/entitysystem.h (ClearEntityDatabase); disassembly for the body
#include <string.h>
#include "source2/entity_common.h"

void CEntitySystem::ClearEntityDatabase(ClearEntityDatabaseMode_t eMode) {
    ExecuteQueuedDeletionAndCreation(false);

    int nSelection = eMode == CLEAR_DATABASE_NETWORKED_ONLY ? ENTITY_SELECT_NETWORKED : ENTITY_SELECT_ALL;
    do {
        QueueDestroyEntities(nSelection);
        ExecuteQueuedDeletionAndCreation(true);
    } while (m_vecPendingCreation.m_Size > 0 || HasEntities(nSelection));

    ClearEventQueue();
    if (eMode == CLEAR_DATABASE_ALL)
        ClearStringPool();
    ExecuteDeferredDeletes();
    memset(&m_EntityList.m_PVSBits, 0, sizeof(m_EntityList.m_PVSBits));
}
