// src: RTTI .?AVC_HLTVCamera@@ in client.dll, view dispatch at 0x865120.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_hltv_camera.h"
#include "source2/client_entity_index_lookup.h"

void C_HLTVCamera::CalcView(CHLTVViewSetup* pSetup) {
    float& fov = pSetup->m_flFov;
    QAngle& angles = pSetup->m_angAngles;
    Vector& origin = pSetup->m_vecOrigin;

    if (m_iCameraMan > 0 && m_iCameraMan <= g_pClientGlobalVars->m_nMaxClients) {
        C_BaseEntity* entity = ClientEntityByIndex(m_iCameraMan);
        if (entity && entity->IsPlayer()) {
            C_BasePlayer* cameraMan = static_cast<C_BasePlayer*>(entity);
            float zNear, zFar;
            cameraMan->CalcView(origin, angles, zNear, zFar, fov);
            cameraMan->CalcViewModelView(origin, angles);
            return;
        }
    }

    enum CameraMode { Fixed = 3, InEye = 4, Chase = 5, Roaming = 6 };
    switch (m_nCameraMode) {
    case Fixed:
        CalcFixedView(origin, angles, fov);
        break;
    case InEye:
        CalcInEyeCamView(origin, angles, fov);
        break;
    case Chase:
        CalcChaseCamView(origin, angles);
        break;
    case Roaming:
        CalcRoamingView(origin, angles, fov);
        break;
    }
}
