// src: RTTI CTrackedControllerManager, IGameSystem slot 4 at server.dll 0xf91c98.
// src: str tracked_controller_manager.cpp, line 115. Only the lock scope remains on the server.
#include "source2/tracked_controller_manager.h"

void CTrackedControllerManager::GameShutdown(const EventGameShutdown_t& msg)
{
    m_Mutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\tracked_controller_manager.cpp", 115);
    m_Mutex.Unlock(nullptr, -1);
}
