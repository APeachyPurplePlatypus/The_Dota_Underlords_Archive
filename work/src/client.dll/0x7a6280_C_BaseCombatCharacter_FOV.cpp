// src: RTTI (.?AVC_BaseCombatCharacter@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseCombatCharacter visibility & FOV methods (2 RVAs in client.dll):
//   FVisibleEntity (0x7a6690, 115 B), IsInFieldOfViewCone (0x7a6330, 195 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct CFovMathHelpers {
    static float VectorNormalize(Vector& vec);                                                   // src: client.dll:0xadd1d0
    static void AngleVectors(const QAngle& angles, Vector* pForward, Vector* pRight, Vector* pUp); // src: client.dll:0xad5b70
};

// client.dll:0x7a6690 (115 B)
bool C_BaseCombatCharacter::FVisibleEntity(C_BaseEntity* pEnt, int traceMask) {
    if (pEnt->IsVisiblePointTarget()) {
        return FVisiblePos(pEnt->GetRenderOrigin(), traceMask, pEnt);
    }
    return FVisiblePos(pEnt->WorldSpaceCenterV(), traceMask, pEnt);
}

// client.dll:0x7a6330 (195 B)
bool C_BaseCombatCharacter::IsInFieldOfViewCone(const Vector& pos, float flCosHalfFov) {
    Vector vecOrigin = GetRenderOrigin();
    Vector vecDir;
    vecDir.x = pos.x - vecOrigin.x;
    vecDir.y = pos.y - vecOrigin.y;
    vecDir.z = pos.z - vecOrigin.z;
    CFovMathHelpers::VectorNormalize(vecDir);
    Vector vecForward;
    CFovMathHelpers::AngleVectors(EyeAngles(), &vecForward, nullptr, nullptr);
    float flDot = vecForward.x * vecDir.x + vecForward.y * vecDir.y + vecForward.z * vecDir.z;
    return flDot >= flCosHalfFov;
}
