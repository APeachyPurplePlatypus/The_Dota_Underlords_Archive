// src: RTTI .?AVCEnvDOFController@@ slot 9; Source SDK game/server/env_dof_controller.cpp CEnvDOFController::Activate.
#include "include/w164_env_dof_controller.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_iteration.h" // IdentityFromHandle
#include "source2/server_entity_name_search.h"
#include "source2/server_think_context.h"

void BaseEntityActivate(CBaseEntity* pSelf, int nActivateType); // src: server.dll:0x7d06f0
void CEnvDOFController_UpdateParamBlend(); // src: server.dll:0x81d270; guess: name (Source SDK UpdateParamBlend, the think set here)

// server.dll:0x81cdd0 (409 B)
void CEnvDOFController::Activate(int nActivateType) {
    BaseEntityActivate(this, nActivateType);
    SetHandlePartsFromEntity(m_hFocusTarget, FindEntityByName(nullptr, m_strFocusTargetName, this));
    if (IdentityFromHandle(m_hFocusTarget)) {
        EntitySetThink(this, &CEnvDOFController_UpdateParamBlend, 0.0f, ThinkContextHash_t(), nullptr);
        EntitySetNextThink(this, (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 0.1f, ThinkContextHash_t());
    }
}
