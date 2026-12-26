// src: str "Failed to create camera of type '%u'\n" (client.dll:0xe7d550); RTTI .?AVCBaseCameraManager@@ slots 9, 10, 35
#include "../../include/source2/client_dac_camera_manager.h"
#include "usermessages.pb.h"

__declspec(dllimport) void DevMsg(const char* pszFormat, ...);

// guess: name; makes a camera from the factory of the type (a static table of the factories). src: client.dll:0x817cd0
CBaseCamera* CreateCameraOfType(uint32_t nCameraType);

// client.dll:0x816de0 (167 B)
void CBaseCameraManager::OnCameraTransition(const CUserMessageCameraTransition& msg) {
    uint32_t nCameraType = msg.camera_type();
    float flDuration = msg.duration();
    CBaseCamera* pCamera = CreateCameraOfType(nCameraType);
    if (!pCamera) {
        DevMsg("Failed to create camera of type '%u'\n", nCameraType);
        return;
    }
    if (!InitCamera(pCamera, nCameraType, msg)) {
        DevMsg("Failed to init camera of type '%u'\n", nCameraType);
        return;
    }
    if (flDuration == 0.0f)
        SetCamera(pCamera);
    else
        TransitionToCamera(pCamera, flDuration);
}
