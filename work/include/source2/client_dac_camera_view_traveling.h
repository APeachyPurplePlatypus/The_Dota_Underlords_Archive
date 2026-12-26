#pragma once
// src: RTTI (.?AVCDACCameraViewTraveling@@ in client.dll:0x63b720, 74 B)
//      imp:tier0.dll!Plat_FloatTime; str "FadeOut" @ client.dll:0xd111c0.

#include <stddef.h>
#include <stdint.h>

#include "client_dac_camera_view_two_combatants.h"
#include "panorama/iuipanel.h"

extern "C" __declspec(dllimport) double Plat_FloatTime();

struct DACCameraFadeHud_t {
    void* m_pVTable;             // +0x00
    panorama::IUIPanel* m_pPanel; // +0x08
};

extern DACCameraFadeHud_t* g_pDACHudFadeRoot; // src: client.dll:0x1131c08

class CDACCameraViewTraveling : public CDACCameraView {
public:
    uint32_t m_nFlags08; // +0x08
    float m_flStartTime; // +0x0c

    void Start(); // src: guess - records start time and adds "FadeOut" class (client.dll:0x63b720)
};
static_assert(offsetof(CDACCameraViewTraveling, m_flStartTime) == 0x0c, "CDACCameraViewTraveling::m_flStartTime");
