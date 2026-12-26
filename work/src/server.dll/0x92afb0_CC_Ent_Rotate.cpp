// src: str "ent_rotate", "Rotates an entity by a specified # of degrees" (command registration, server.dll:0x7f0c7);
//      public Source SDK game/server/baseentity.cpp CC_Ent_Rotate, player.cpp FindPickerEntity
#include <stdlib.h>
#include "source2/server_entity_index_lookup.h"
#include "source2/client_command_args.h"
#include "source2/mathlib_vmatrix.h"

// public Source SDK mathlib/vmatrix.h
void MatrixBuildRotateZ(VMatrix& dst, float angleDegrees);                      // src: server.dll:0xb90b50
void MatrixFromAngles(const QAngle& vAngles, VMatrix& dst);                     // src: server.dll:0xb90c50
void MatrixMultiply(const VMatrix& src1, const VMatrix& src2, VMatrix& dst);    // src: server.dll:0xb91010
void MatrixToAngles(const VMatrix& src, QAngle& vAngles);                       // src: server.dll:0xb8c030

// server.dll:0x92afb0
void CC_Ent_Rotate(const CCommandContext& context, const CCommand& args) {
    CBasePlayer* pPlayer = UTIL_GetCommandClient();
    if (!pPlayer)
        return;

    CBaseEntity* pEntity = pPlayer->FindPickerEntity();
    if (pEntity) {
        QAngle angles = pEntity->GetLocalAngles();
        float flAngle = (args.ArgC() == 2) ? atof(args[1]) : 7.5f;

        VMatrix rot, entToWorld, newToWorld;
        MatrixBuildRotateZ(rot, flAngle);
        MatrixFromAngles(angles, entToWorld);
        MatrixMultiply(entToWorld, rot, newToWorld);
        MatrixToAngles(newToWorld, angles);
        pEntity->SetLocalAngles(angles);
    }
}
