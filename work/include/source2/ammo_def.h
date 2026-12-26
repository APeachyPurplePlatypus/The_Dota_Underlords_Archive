#pragma once
// src: RTTI (.?AVCAmmoDef@@ in server.dll & client.dll); game/shared/ammodef.h of the public Source SDK (Ammo_t / CAmmoDef
//      member names and order). Layout evidence: client.dll:0x7a9c90 (C_BaseCombatWeapon::HasPrimaryAmmo reads the type
//      count at g_AmmoDef+0x08 and Ammo_t[i].pMaxCarry / pMaxCarryCVar at +0x10 + i*0x48 + 0x28 / +0x40),
//      server.dll:0x6ec560 & client.dll:0x5df350 (scalar deleting destructor: frees m_AmmoType[1..31].pName, first at
//      +0x58, and deletes 0x910 bytes).
// 2026-11-28 (leg1): real layout (was an opaque prefix + 31 opaque entries); merged from
//      work/src/client.dll/include/w194_ammo_def.h.

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_SERVER_CONVAR_DEFINED
#include "tier1/convar.h"
#endif

class CBaseCombatCharacter;
extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*); // src: imp:tier0.dll!V_stricmp_fast

#define USE_CVAR -1
#define INFINITE_AMMO -2
#define MAX_AMMO_TYPES 32

struct Ammo_t {
    char* pName;               // +0x00
    int nDamageType;           // +0x08
    int eTracerType;           // +0x0c
    float physicsForceImpulse; // +0x10
    int nMinSplashSize;        // +0x14
    int nMaxSplashSize;        // +0x18
    int nFlags;                // +0x1c

    // Values for player/NPC damage and carrying capability; if the integers are set, they override the CVars.
    int pPlrDmg;                 // +0x20
    int pNPCDmg;                 // +0x24
    int pMaxCarry;               // +0x28
    const ConVar* pPlrDmgCVar;   // +0x30
    const ConVar* pNPCDmgCVar;   // +0x38
    const ConVar* pMaxCarryCVar; // +0x40
};
static_assert(offsetof(Ammo_t, pMaxCarry) == 0x28, "Ammo_t::pMaxCarry");
static_assert(offsetof(Ammo_t, pMaxCarryCVar) == 0x40, "Ammo_t::pMaxCarryCVar");
static_assert(sizeof(Ammo_t) == 0x48, "Ammo_t size");

class CAmmoDef {
public:
    int m_nAmmoIndex;                  // +0x08
    Ammo_t m_AmmoType[MAX_AMMO_TYPES]; // +0x10

    CAmmoDef();
    // src: server.dll vtable 0xee1b78, slot 0 (0x6ec530), called at 0x85cd54.
    virtual int MaxCarry(int nAmmoIndex, CBaseCombatCharacter* pPlayer);
    virtual ~CAmmoDef() { // src: server.dll:0x6ec560, client.dll:0x5df350
        for (int i = 1; i < MAX_AMMO_TYPES; i++) {
            g_pMemAlloc->Free(m_AmmoType[i].pName);
        }
    }

    // src: guess - Source SDK CAmmoDef::Index, inlined at server.dll:0x85cdee.
    int Index(const char* pszName) {
        if (!pszName)
            return -1;
        for (int i = 1; i < m_nAmmoIndex; ++i) {
            if (V_stricmp_fast(pszName, m_AmmoType[i].pName) == 0)
                return i;
        }
        return -1;
    }

    // Maximum carry count of an ammo type; a USE_CVAR entry without a cvar keeps the USE_CVAR value (shipped behaviour,
    // client.dll:0x7a9d68..0x7a9d80).
    int MaxCarry(int nAmmoIndex) {
        if (nAmmoIndex < 1 || nAmmoIndex >= m_nAmmoIndex)
            return 0;
        if (m_AmmoType[nAmmoIndex].pMaxCarry == USE_CVAR) {
            if (m_AmmoType[nAmmoIndex].pMaxCarryCVar)
                return m_AmmoType[nAmmoIndex].pMaxCarryCVar->GetInt();
        }
        return m_AmmoType[nAmmoIndex].pMaxCarry;
    }
};
static_assert(offsetof(CAmmoDef, m_nAmmoIndex) == 0x08, "CAmmoDef::m_nAmmoIndex");
static_assert(offsetof(CAmmoDef, m_AmmoType) == 0x10, "CAmmoDef::m_AmmoType");
static_assert(sizeof(CAmmoDef) == 0x910, "CAmmoDef size");

extern CAmmoDef g_AmmoDef; // src: server.dll:0x11f2680, client.dll:0x10b23f0 (the ammo table read by the weapon code, 25 references)

inline CAmmoDef* GetAmmoDef() {
    return &g_AmmoDef;
}
