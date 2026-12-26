// src: RTTI CPoseController; str "RandomizeFMod" (datadesc at server.dll:0x8fffe5); Source SDK point_posecontroller.cpp
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w165_pose_controller.h"

// server.dll:0x9014c0
void CPoseController::InputRandomizeFMod(CEntityInputData& inputdata) {
    float flExtremeness = clamp(InputValueFloat(inputdata.m_Value), 0.0f, 1.0f);

    SetFModType(RandomInt(1, POSECONTROLLER_FMODTYPE_TOTAL - 1));
    SetFModTimeOffset(RandomFloat(-1.0f, 1.0f));
    SetFModRate(RandomFloat(flExtremeness * -10.0f, flExtremeness * 10.0f));
    SetFModAmplitude(RandomFloat(0.0f, flExtremeness * 10.0f));
}
