// src: RTTI (.?AVC_FogController@@, vtable client.dll:0xd6bd28 slot 9 -> 0x28a5e0, 218 B, 3 chunks);
//      public Source SDK game/client/c_env_fog_controller.cpp (computes negated AngleVectors into m_fog.dirPrimary
//      when m_bUseAngles is set).
//      guess - C_FogController::OnSpawned
// Canonical recipe: game (14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/client_fog_controller.h"
#include "source2/client_gamemovement.h"

// client.dll:0x28a5e0 (218 B, 3 chunks)
void C_FogController::OnSpawned() {
    FogController_BaseEntityOnSpawned(this);
    if (m_bUseAngles && IsEntityInterpolating()) {
        const QAngle& angAbs = m_pGameSceneNode->GetAbsAngles();
        Vector& dirPrimary = *reinterpret_cast<Vector*>(m_fog.dirPrimary);
        AngleVectors(angAbs, &dirPrimary, nullptr, nullptr);
        float flX = -dirPrimary.x;
        float flY = -dirPrimary.y;
        float flZ = -dirPrimary.z;
        Vector vNeg(flX, flY, flZ);
        if (dirPrimary != vNeg) {
            dirPrimary.x = flX;
            dirPrimary.y = flY;
            dirPrimary.z = flZ;
        }
    }
}
