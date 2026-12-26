#pragma once
// src: RTTI (.?AVCMultiplayRules@@ in server.dll);
//      reads frozen server_entities.h read-only.
// Standalone Source 2 server MultiplayRules operations header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"

namespace ServerGCRulesDetail {

extern ConVar* g_pConVar_RespawnImmediate; // src: server.dll:0x12827e8

} // namespace ServerGCRulesDetail

class CMultiplayRulesOps : public CMultiplayRules {
public:
    float FlWeaponRespawnTime(CBaseCombatWeapon* pWeapon); // server.dll:0x89a9d0 (171 B)
};
static_assert(sizeof(CMultiplayRulesOps) == sizeof(CMultiplayRules), "CMultiplayRulesOps size");
