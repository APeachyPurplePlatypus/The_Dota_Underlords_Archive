// src: RTTI (.?AVCTrackedControllerManager@@ in client.dll, vtable 0xe9cba8);
//      str "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\tracked_controller_manager.cpp" (0xe9a070)
//   GameInit (0x8a0810, 134 B; vtable slot 3), OnFrame (0x8a1330, 210 B; vtable slot 22; guess: name)
#define CLIENT_DLL
#include "../../include/source2/client_prop_vr_hand.h"
#include "../../include/source2/tracked_controller_manager.h"

#define TRACKED_CONTROLLER_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\tracked_controller_manager.cpp"

// client.dll:0x8a0810 (134 B)
void CTrackedControllerManager::GameInit(const EventGameInit_t& msg) {
    m_Mutex.Lock(TRACKED_CONTROLLER_FILE, 0x5d);
    for (int i = 0; i < sizeof(m_Controllers) / sizeof(m_Controllers[0]); ++i) {
        m_Controllers[i].m_nSampleCount = 0;
    }
    m_nHardwareType = 0;
    AssignControllers();
    m_flScale = 1.0f;
    m_Mutex.Unlock(nullptr, -1);
}

// client.dll:0x8a1330 (210 B)
void CTrackedControllerManager::OnFrame(const TrackedControllerFrameEvent_t& event) {
    m_Mutex.Lock(TRACKED_CONTROLLER_FILE, 0x282);
    if (g_pVRSystemB && g_pVRSystemB->IsActive() && g_pVRSystemB->v15()) {
        if (!m_bStandby && g_pVRSystemB->v18()) {
            m_bStandby = true;
        } else if (m_bStandby && !g_pVRSystemB->v18()) {
            m_bStandby = false;
        }
        UpdateHardwareType();
        if (event.m_bUpdatePoses) {
            UpdatePoses();
        }
    }
    m_Mutex.Unlock(nullptr, -1);
}
