// src: RTTI CTrackedControllerManager, IGameSystem slot 25 at server.dll 0xf91d40.
// src: str tracked_controller_manager.cpp, nested lock sites 603 and 899.
#include "source2/tracked_controller_manager.h"

void CTrackedControllerManager::v25()
{
    constexpr const char* file = "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\tracked_controller_manager.cpp";
    m_Mutex.Lock(file, 603);
    m_Mutex.Lock(file, 899);
    UpdateTrackedControllers();
    m_Mutex.Unlock(nullptr, -1);
    m_Mutex.Unlock(nullptr, -1);
}
