// The queue of the entities whose data changed in this packet.
// src: public Source SDK (Alien Swarm) game/client/cdll_client_int.cpp (CDataChangedEvent, AddDataChangeEvent)
#include <new>

#include "source2/client_entities.h" // C_BaseEntity, DataUpdateType_t
#include "source2/tier1/utllinkedlist.h"

class CDataChangedEvent {
public:
    CDataChangedEvent(C_BaseEntity* ent, DataUpdateType_t updateType, int* pStoredEvent) {
        m_pEntity = ent;
        m_UpdateType = updateType;
        m_pStoredEvent = pStoredEvent;
    }

    C_BaseEntity* m_pEntity;       // +0x00
    int* m_pStoredEvent;           // +0x08
    DataUpdateType_t m_UpdateType; // +0x10
};

extern CUtlLinkedList<CDataChangedEvent, unsigned short> g_DataChangedEvents; // src: client.dll:0x10b9c70

// client.dll:0x81c820 (372 B)
bool AddDataChangeEvent(C_BaseEntity* ent, DataUpdateType_t updateType, int* pStoredEvent) {
    // Make sure we don't already have an event queued for this guy.
    if (*pStoredEvent >= 0) {
        // DATA_UPDATE_CREATED always overrides DATA_UPDATE_CHANGED.
        if (updateType == DATA_UPDATE_CREATED)
            g_DataChangedEvents[*pStoredEvent].m_UpdateType = updateType;
        return false;
    }

    *pStoredEvent = g_DataChangedEvents.AddToTail(CDataChangedEvent(ent, updateType, pStoredEvent));
    return true;
}
