#pragma once
// src: RTTI CFuncConveyor; schema (work/schemas/server.dll.json: CFuncConveyor 0x650, base CFuncWall 0x640)
// Own declaration with the networked conveyor speed as a CNetworkVarBase wrapper (w145_netvar.h).
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_func_wall_toggle.h"
#include "w145_netvar.h"
#include "pose_controller_inputs.h"

class CFuncConveyor : public CFuncWall {
public:
    Vector m_vecMoveDir;                                             // +0x640
    CNetworkVarBase<float, CFuncConveyor, 0x64c> m_flConveyorSpeed;  // +0x64c

    void Spawn(const CEntityKeyValues* pKeyValues) override;         // slot 7 (server.dll:0x7f67a0)
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) override; // slot 114 (server.dll:0x7f6980)
    void InputSetSpeed(const CEntityInputData& inputdata);           // datadesc handler (server.dll:0x7f6a10)
    void UpdateSpeed(float flNewSpeed) { m_flConveyorSpeed.Set(flNewSpeed); } // guess: name (Source 1 func_conveyor lineage)
};
static_assert(offsetof(CFuncConveyor, m_vecMoveDir) == 0x640, "m_vecMoveDir");
static_assert(offsetof(CFuncConveyor, m_flConveyorSpeed) == 0x64c, "m_flConveyorSpeed");
static_assert(sizeof(CFuncConveyor) == 0x650, "CFuncConveyor size");
