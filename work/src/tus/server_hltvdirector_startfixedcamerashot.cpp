// game/server/hltvdirector.cpp
// src: public Source SDK 2013 CHLTVDirector::StartFixedCameraShot; RTTI .?AVCHLTVDirector@@ (vtable server.dll:0xf45898).
// Compiled with /GL (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include): the load of the
// event manager moves above the member stores.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_hltvdirector.h"

extern "C" __declspec(dllimport) float RandomFloat(float flMinVal = 0.0f, float flMaxVal = 1.0f); // src: imp:vstdlib.dll!RandomFloat

// server.dll:0x86b590 (431 B)
void CHLTVDirector::StartFixedCameraShot(int iCamera, int iTarget) {
    CBaseEntity* pCamera = m_pFixedCameras[iCamera];

    Vector vCamPos = pCamera->m_pGameSceneNode->GetAbsOrigin();
    QAngle aViewAngle = pCamera->m_pGameSceneNode->GetAbsAngles();

    m_iPVSEntity = 0; // don't use camera entity, since it may not been transmitted
    m_vPVSOrigin = vCamPos;

    IGameEvent* shot = g_pGameEventManager->CreateEvent("hltv_fixed", true);

    if (shot) {
        shot->SetInt("posx", vCamPos.x);
        shot->SetInt("posy", vCamPos.y);
        shot->SetInt("posz", vCamPos.z);
        shot->SetInt("theta", aViewAngle.x);
        shot->SetInt("phi", aViewAngle.y);
        shot->SetInt("target", iTarget);
        shot->SetFloat("fov", RandomFloat(50, 110));

        BroadcastEvent(shot);
        g_pGameEventManager->FreeEvent(shot);
    }
}
