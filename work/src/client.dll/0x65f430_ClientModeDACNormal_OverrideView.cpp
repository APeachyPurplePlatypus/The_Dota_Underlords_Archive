// src: RTTI .?AVClientModeDACNormal@@ (vtable client.dll:0xe2e2b8, slot 17)
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_vieweffects.h"
#include "source2/client_dac_camera_manager.h"
#include "source2/client_hltv_camera.h"
#include "source2/clientmode_shared.h"

// client.dll:0x65f430
void ClientModeDACNormal::OverrideView(CHLTVViewSetup* pSetup) {
    pSetup->m_nField470 = 1;
    ClientModeShared::OverrideView(pSetup);

    Vector vecOrigin = GetDACCameraManager(-1)->GetCameraPosition();
    QAngle angAngles = GetDACCameraManager(-1)->GetCameraAngles();
    GetViewEffects()->ApplyShake(vecOrigin, angAngles, 1.0f);

    pSetup->m_vecOrigin = vecOrigin;
    pSetup->m_angAngles = angAngles;
    pSetup->m_flFov = GetDACCameraManager(-1)->GetActiveCamera() ? GetDACCameraManager(-1)->GetCameraFOV() : 60.0f;
    GetDACCameraManager(-1)->GetDepthOfFieldParams(pSetup->m_flDofParams);
}
