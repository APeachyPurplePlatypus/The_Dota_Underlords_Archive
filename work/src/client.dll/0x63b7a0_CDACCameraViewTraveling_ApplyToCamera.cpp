// src: RTTI .?AVCDACCameraViewTraveling@@ (vtable client.dll:0xe2f7c0, slot 3)
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_dac_camera_manager.h"
#include "source2/client_simple_camera.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/tier1/convar.h"

extern "C" __declspec(dllimport) double Plat_FloatTime(); // src: imp:tier0.dll!Plat_FloatTime

extern ConVar dac_traveling_camera_pos_x;      // src: client.dll:0x1155d50
extern ConVar dac_traveling_camera_pos_y;      // src: client.dll:0x1155de0
extern ConVar dac_traveling_camera_pos_z;      // src: client.dll:0x1155e70
extern ConVar dac_traveling_camera_blend_time; // src: client.dll:0x1155f00

const int k_nDACCameraViewGame = 1; // guess: name

// client.dll:0x63b7a0
void CDACCameraViewTraveling::ApplyToCamera(CSimpleCamera* pCamera) {
    CDACCameraViewGame* pGameView = dynamic_cast<CDACCameraViewGame*>(GetDACCameraManager(-1)->GetView(k_nDACCameraViewGame));
    pGameView->ApplyToCamera(pCamera);

    if (pCamera) {
        const Vector vecOffset(dac_traveling_camera_pos_x.GetFloat(), dac_traveling_camera_pos_y.GetFloat(),
                               dac_traveling_camera_pos_z.GetFloat());
        pCamera->m_vecOrigin = pCamera->GetCameraPosition() + vecOffset;
        pCamera->m_angAngles = pCamera->GetCameraAngles();
    }
    if (Plat_FloatTime() - m_flStartTime > m_flDuration)
        GetDACCameraManager(-1)->SetCurrentView(k_nDACCameraViewGame, dac_traveling_camera_blend_time.GetFloat());
}
