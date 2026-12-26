#pragma once
// src: RTTI (.?AVCDAC_Modifier_Legion_Commander_Duel_AllyForceAttack@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("partner");
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

namespace DACLCDuelAllyDetail {

void ModifierDestroy(CDAC_Modifier* pSelf, bool bImmediate); // src: server.dll:0x2a2d00

// Slot 89 (+0x2c8) is CDAC_Modifier::GetForceAttackTarget (dac_modifier.h; overridden by 8 force-attack classes).

} // namespace DACLCDuelAllyDetail

// ---- CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x142570 (114 B)
    CModifierFunctionResult GetModifierForceAttackTarget(const CModifierParams& params); // server.dll:0x142650 MODIFIER_PROPERTY_FORCE_ATTACK_TARGET (DeclareFunctions 0x142800); guess: name after the enum

    CBaseHandle m_hPartner; // +0x840
};
static_assert(offsetof(CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack, m_hPartner) == 0x840, "m_hPartner");
static_assert(sizeof(CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack) == 0x848, "size");
