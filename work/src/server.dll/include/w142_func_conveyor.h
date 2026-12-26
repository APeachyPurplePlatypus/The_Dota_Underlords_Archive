#pragma once
// src: RTTI CFuncConveyor; schema (work/schemas/server.dll.json: CFuncConveyor 0x650, base CFuncWall 0x640)
#include "../../../include/source2/server_func_wall_toggle.h"

class CFuncConveyor : public CFuncWall {
public:
    Vector m_vecMoveDir;        // +0x640
    float m_flConveyorSpeed;    // +0x64c

    void FUN_7f6980();          // server.dll:0x7f6980 (flips m_flSpeed, publishes it as the conveyor speed)
};
static_assert(offsetof(CFuncConveyor, m_vecMoveDir) == 0x640, "m_vecMoveDir");
static_assert(offsetof(CFuncConveyor, m_flConveyorSpeed) == 0x64c, "m_flConveyorSpeed");
static_assert(sizeof(CFuncConveyor) == 0x650, "CFuncConveyor size");
