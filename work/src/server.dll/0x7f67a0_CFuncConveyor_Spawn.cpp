// src: RTTI .?AVCFuncConveyor@@ slot 7; public Source SDK game/server/func_movelinear / bmodels.cpp CFuncConveyor::Spawn.
#define GAME_DLL
#include "include/w164_func_conveyor.h"
#include "source2/server_collision_attribute_change.h"
#include "include/entity_flag_setters.h"

// src: public Source SDK bmodels.cpp / const.h
enum { SF_CONVEYOR_VISUAL = 1, SF_CONVEYOR_NOTSOLID = 2 };
enum { FL_CONVEYOR = 1 << 12 };

// server.dll:0x7f67a0 (475 B)
void CFuncConveyor::Spawn(const CEntityKeyValues* pKeyValues) {
    AngleVectors(QAngle(m_vecMoveDir.x, m_vecMoveDir.y, m_vecMoveDir.z), &m_vecMoveDir, nullptr, nullptr);
    FuncWallToggleDetail::FuncWallSpawn(this, const_cast<CEntityKeyValues*>(pKeyValues));

    if (!HasSpawnFlags(this, SF_CONVEYOR_VISUAL))
        AddFlag(this, FL_CONVEYOR);
    if (HasSpawnFlags(this, SF_CONVEYOR_NOTSOLID))
        CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);

    if (m_flSpeed == 0)
        m_flSpeed = 100;
    UpdateSpeed(m_flSpeed);
}
