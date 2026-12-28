// src: RTTI (.?AVCTrackedControllerManager@@, IGameSystem slot 3 at server.dll:0xf91c90, 0x96ddc0, 53 B);
//      str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\tracked_controller_manager.cpp" line 93 (0x5d).
#include "source2/tracked_controller_manager.h"

// server.dll:0x96ddc0 (53 B, slot 3)
void CTrackedControllerManager::GameInit(const EventGameInit_t& msg) {
    m_Mutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\tracked_controller_manager.cpp", 93);
    m_Mutex.Unlock(nullptr, -1);
}
