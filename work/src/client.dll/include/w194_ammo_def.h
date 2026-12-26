#pragma once
// src: RTTI .?AVCAmmoDef@@ (client.dll), disasm client.dll:0x7a9c90 (C_BaseCombatWeapon::HasPrimaryAmmo reads the table
//      count at 0x10b23f8 and Ammo_t[i].pMaxCarry / pMaxCarryCVar at 0x10b23f0 + 0x10 + i * 0x48 + 0x28 / + 0x40) and
//      client.dll:0x5df350 (CAmmoDef scalar deleting destructor, vtable 0xe213e0: frees m_AmmoType[1..31].pName starting
//      at +0x58 and deletes 0x910 bytes, i.e. Ammo_t[32] starts at +0x10).
// Source game/shared/ammodef.h as built into client.dll. Member names and order follow the Source SDK Ammo_t / CAmmoDef;
// the shared work/include/source2/ammo_def.h keeps Ammo_t opaque and starts m_AmmoType at +0x58 (entry 1), and
// client_game_rules.h declares the same global as an opaque CAmmoDefTable, so neither can express MaxCarry.
// ConVar: the tier1 layout already used in work/src/client.dll/include/w182_gamemovement.h and server_entities.h.

#include <stddef.h>
#include <stdint.h>

class ConVar {
public:
    float GetFloat() const { return m_pParent->m_fValue; }
    int GetInt() const { return m_pParent->m_nValue; }

    void* m_pVTable;               // +0x00
    ConVar* m_pNext;               // +0x08
    bool m_bRegistered;            // +0x10
    const char* m_pszName;         // +0x18
    const char* m_pszHelpString;   // +0x20
    uint64_t m_nFlags;             // +0x28
    void* m_pChangeCallback;       // +0x30
    ConVar* m_pParent;             // +0x38
    const char* m_pszDefaultValue; // +0x40
    const char* m_pszString;       // +0x48
    uint32_t m_StringLength;       // +0x50
    float m_fValue;                // +0x54
    int32_t m_nValue;              // +0x58
};
static_assert(offsetof(ConVar, m_pParent) == 0x38, "ConVar::m_pParent");
static_assert(offsetof(ConVar, m_nValue) == 0x58, "ConVar::m_nValue");

#define USE_CVAR -1
#define INFINITE_AMMO -2
#define MAX_AMMO_TYPES 32

struct Ammo_t {
    char* pName;              // +0x00
    int nDamageType;          // +0x08
    int eTracerType;          // +0x0c
    float physicsForceImpulse; // +0x10
    int nMinSplashSize;       // +0x14
    int nMaxSplashSize;       // +0x18
    int nFlags;               // +0x1c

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
    virtual ~CAmmoDef(); // src: client.dll:0x5df350

    // Maximum carry count of an ammo type; a USE_CVAR entry without a cvar keeps the USE_CVAR value (shipped behaviour,
    // client.dll:0x7a9d68..0x7a9d80).
    int MaxCarry(int nAmmoIndex)
    {
        if (nAmmoIndex < 1 || nAmmoIndex >= m_nAmmoIndex)
            return 0;
        if (m_AmmoType[nAmmoIndex].pMaxCarry == USE_CVAR)
        {
            if (m_AmmoType[nAmmoIndex].pMaxCarryCVar)
                return m_AmmoType[nAmmoIndex].pMaxCarryCVar->GetInt();
        }
        return m_AmmoType[nAmmoIndex].pMaxCarry;
    }

    int m_nAmmoIndex;                  // +0x08
    Ammo_t m_AmmoType[MAX_AMMO_TYPES]; // +0x10
};
static_assert(offsetof(CAmmoDef, m_nAmmoIndex) == 0x08, "CAmmoDef::m_nAmmoIndex");
static_assert(offsetof(CAmmoDef, m_AmmoType) == 0x10, "CAmmoDef::m_AmmoType");
static_assert(sizeof(CAmmoDef) == 0x910, "CAmmoDef size");

extern CAmmoDef g_AmmoDef; // src: client.dll:0x10b23f0 (the ammo table read by the weapon code, 25 references)

inline CAmmoDef* GetAmmoDef()
{
    return &g_AmmoDef;
}
