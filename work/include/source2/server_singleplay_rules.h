#pragma once
#include "server_entities.h"

// src: RTTI .?AVCSingleplayRules@@; the base class of CDACGameRules (RTTI class hierarchy of server.dll). No vtable of its own is left.
class CSingleplayRules : public CGameRules, public CMemZeroOnNew {
public:
    // slot 33 of the CDACGameRules vtable, server.dll:0x94b140 (473 B); public Source SDK singleplay_gamerules.h
    CBaseCombatWeapon* GetNextBestWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pCurrentWeapon) override;
};
