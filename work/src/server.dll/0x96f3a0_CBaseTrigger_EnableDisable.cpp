// src: vtable slots 215 and 216 of CBaseTrigger; public SDK text triggers.cpp CBaseTrigger::Enable / Disable
#define GAME_DLL
#include "source2/server_trigger.h"
#include "source2/server_collision_attribute_change.h"

NETWORK_VAR_CHANGER(CBaseTrigger, m_bDisabled)

// server.dll:0x96f3a0 (236 B)
void CBaseTrigger::Enable() {
    SetNetworkVar<CBaseTrigger_NetworkVar_m_bDisabled>(m_bDisabled, false);
    CollisionProp_AddFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
}

// server.dll:0x96f580 (230 B)
void CBaseTrigger::Disable() {
    SetNetworkVar<CBaseTrigger_NetworkVar_m_bDisabled>(m_bDisabled, true);
    CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
}
