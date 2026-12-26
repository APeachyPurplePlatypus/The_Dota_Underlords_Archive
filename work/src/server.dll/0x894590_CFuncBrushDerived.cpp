// src: RTTI (.?AVCFuncCombineBarrier@@, .?AVCFuncBrush@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_func_brush.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CFuncCombineBarrier methods (3 RVAs / 385 B):
//   UpdateOnRemove (0x894590, 104 B), TurnOn (0x894600, 145 B), TurnOff (0x8946a0, 136 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_func_brush.h"

// server.dll:0x894590 (104 B, slot 10)
void CFuncCombineBarrier::UpdateOnRemove() {
    if (m_pPhysicsBody) {
        uint32_t nFlagsHigh = m_pEntity ? m_pEntity->m_nFlagsHigh : 0u;
        CBarrierPhysicsWorldHandle* pWorldHandle = g_pBarrierPhysicsSystem->GetWorld(m_worldGroupId, nFlagsHigh);
        pWorldHandle->m_pWorld->DestroyBody(m_pPhysicsBody);
        m_pPhysicsBody = nullptr;
    }
    Server_FuncBarrierRebuildVisuals(this);
    Server_FuncBrushBaseUpdateOnRemove(this);
}

// server.dll:0x894600 (145 B, slot 216)
void CFuncCombineBarrier::TurnOn() {
    Server_FuncBrushTurnOn(this);
    if (m_pPhysicsBody) {
        bool bNoDraw = (m_fEffects & 0x20u) != 0;
        CBarrierCollisionFilter filter;
        filter.m_nInteractsAs = 0;
        filter.m_nInteractsWith = 0;
        filter.m_nInteractsExclude = 0;
        filter.m_nEntityId = 0;
        filter.m_nHierarchyId = 0;
        filter.m_nCollisionGroup = 3;
        filter.m_nCollisionFunctionMask = 7;

        if (!bNoDraw) {
            if (m_eBarrierState == 0) {
                filter.m_nInteractsAs = 0x10u;
            } else if (m_eBarrierState == 1) {
                filter.m_nInteractsAs = 0x20u;
            }
        }
        m_pPhysicsBody->SetCollisionFilter(filter);
    }
}

// server.dll:0x8946a0 (136 B, slot 215)
void CFuncCombineBarrier::TurnOff() {
    Server_FuncBrushTurnOff(this);
    IBarrierPhysicsBody* pBody = m_pPhysicsBody;
    if (pBody) {
        bool bNoDraw = (m_fEffects & 0x20u) != 0;
        CBarrierCollisionFilter filter;
        filter.m_nInteractsAs = 0;
        filter.m_nInteractsWith = 0;
        filter.m_nInteractsExclude = 0;
        filter.m_nEntityId = 0;
        filter.m_nHierarchyId = 0;
        filter.m_nCollisionGroup = 3;
        filter.m_nCollisionFunctionMask = 7;

        if (!bNoDraw) {
            if (m_eBarrierState == 0) {
                filter.m_nInteractsAs = 0x10u;
            } else if (m_eBarrierState == 1) {
                filter.m_nInteractsAs = 0x20u;
            }
        }
        pBody->SetCollisionFilter(filter);
    }
    Server_FuncBarrierRebuildVisuals(this);
}
