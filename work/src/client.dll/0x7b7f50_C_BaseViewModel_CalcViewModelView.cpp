// src: str "viewmodel_offset_x" (dyninit client.dll:0x3f820); RTTI .?AVC_BaseViewModel@@ vtable 0xe65c38 slot 264;
//      public SDK baseviewmodel_shared.cpp CBaseViewModel::CalcViewModelView
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_vieweffects.h"
#include "../../include/source2/mathlib/vector_inlines.h"
#include "../../include/source2/tier1/convar.h"

extern ConVar viewmodel_offset_x; // src: client.dll:0x1164180
extern ConVar viewmodel_offset_y; // src: client.dll:0x1164210
extern ConVar viewmodel_offset_z; // src: client.dll:0x11642a0
extern bool g_bInPrediction;      // guess: name; client.dll:0x10aeb04
void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // src: client.dll:0xad5b70

// client.dll:0x7b7f50 (569 B)
void C_BaseViewModel::CalcViewModelView(C_BasePlayer* pOwner, const Vector& eyePosition, const QAngle& eyeAngles) {
    QAngle vmangoriginal = eyeAngles;
    QAngle vmangles = eyeAngles;
    Vector vmorigin = eyePosition;

    Vector vecForward, vecRight, vecUp;
    AngleVectors(vmangoriginal, &vecForward, &vecRight, &vecUp);
    vmorigin += (vecForward * viewmodel_offset_y.GetFloat()) + (vecUp * viewmodel_offset_z.GetFloat()) + (vecRight * viewmodel_offset_x.GetFloat());

    if (!g_bInPrediction) {
        GetOwnerEntity();
        // Let the viewmodel shake at about 10% of the amplitude of the player's view
        GetViewEffects()->ApplyShake(vmorigin, vmangles, 0.1f);
    }
    m_pGameSceneNode->SetAbsOrigin(vmorigin);
    m_pGameSceneNode->SetAbsAngles(vmangles);
}
