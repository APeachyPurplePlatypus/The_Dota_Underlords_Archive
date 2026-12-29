// src: server.dll:0x7b2430 (CResponseQueueManager vtable 0xf014d8 slot 3; RTTI .?AVCResponseQueueManager@@)
#include "../../include/source2/server_response_queue_manager.h"

void CResponseQueueManager::GameInit(const EventGameInit_t& /*msg*/)
{
    if (!m_pQueue)
    {
        m_pQueue = new CResponseQueue(8);
    }
}
