#pragma once
// src: schema sSpiritInfo (server.dll class binding 0x114ee50, sizeof 0x58, 9 fields), sGlaiveInfo (0x1142f30, sizeof
//      0x20, 3 fields); str "CDAC_NPC", "CUtlVector", "CHandle"; schema class ops server.dll:0x315450, 0x1833a0.
// Per-projectile records kept by two DAC abilities: the spirits of an exorcism-style ability (sSpiritInfo) and the
// bounces of a moon-glaive attack (sGlaiveInfo). Same struct names as the Dota 2 modifiers they come from.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "tier1/utlvector.h"

class ISchemaSystemTypeScope; // schemasystem/schemasystem.h
class CDAC_NPC;

struct sSpiritInfo {
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops 0x315450 (op 0)

    Vector vPosition;                // +0x00
    Vector vDirection;               // +0x0c
    QAngle qAngles;                  // +0x18
    Vector vVelocity;                // +0x24
    Vector vTargetLoc = vec3_origin; // +0x30
    CDAC_NPC* pTarget = nullptr;     // +0x40
    bool bHit = false;               // +0x48
    int32_t nHealAmount = 0;         // +0x4c
    CDAC_NPC* pSpirit = nullptr;     // +0x50
};
static_assert(offsetof(sSpiritInfo, pTarget) == 0x40, "sSpiritInfo::pTarget");
static_assert(sizeof(sSpiritInfo) == 0x58, "sSpiritInfo size");

struct sGlaiveInfo {
    int32_t iAttackIndex;                               // +0x00
    int32_t iBounceCount;                               // +0x04
    CUtlVector<CHandle<CBaseEntity>> hAlreadyHitList;   // +0x08
};
static_assert(sizeof(sGlaiveInfo) == 0x20, "sGlaiveInfo size");
