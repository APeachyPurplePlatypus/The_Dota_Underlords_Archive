#pragma once
// src: RTTI (.?AVCDAC_Modifier_Poison@@, .?AVCDAC_Ability@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x29d550, 0x29d820);
//      reads server_entities.h read-only.
// Standalone Source 2 server CDAC_Modifier_Poison game header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern void* g_pPoisonGameRules; // src: server.dll:0x12b5fc0

class CDAC_Modifier_Poison;
void Server_PoisonApplyDamage(
    CBaseEntity* pCaster,
    CBaseEntity* pTarget,
    CDAC_Ability* pAbility,
    float flDamage,
    int32_t nDamageType,
    int32_t nDamageFlags,
    int32_t nExtra);                                                               // src: server.dll:0x2b65f0
void Server_PoisonNotifyStackChanged(void* pGameRules, CDAC_Modifier_Poison* pMod); // src: server.dll:0x1b48b0
void Server_PoisonUpdateEffect(CDAC_Modifier_Poison* pMod);                         // src: server.dll:0x29d880

// ---- CDAC_Modifier_Poison (server.dll game modifier) ----
class CDAC_Modifier_Poison {
public:
    virtual void P00(); virtual void P01(); virtual void P02(); virtual void P03(); virtual void P04();
    virtual bool IsTracked(); // slot 5 (+0x28)
    virtual void P06(); virtual void P07(); virtual void P08(); virtual void P09(); virtual void P10();
    virtual void P11(); virtual void P12(); virtual void P13(); virtual void P14(); virtual void P15();
    virtual void P16(); virtual void P17(); virtual void P18(); virtual void P19(); virtual void P20();
    virtual void P21(); virtual void P22(); virtual void P23(); virtual void P24(); virtual void P25();
    virtual void P26(); virtual void P27(); virtual void P28();
    virtual int32_t GetStackCount();             // slot 29 (+0xe8)
    virtual void P30();
    virtual void OnStackCountChanged(int32_t nOldCount); // slot 31 (+0xf8)

    void OnIntervalThink();                      // server.dll:0x29d550 (357 B)
    void SetStackCount(int32_t nStackCount);     // server.dll:0x29d820 (89 B)

    uint8_t m_OpaqueBase08[0x50]; // +0x08..+0x58 // RULE-EXCEPTION: filler-member, opaque CDAC_Modifier base prefix before m_hCaster (+0x58)
    CBaseHandle m_hCaster;        // +0x58
    CBaseHandle m_hAbility;       // +0x5c
    CBaseHandle m_hParent;        // +0x60
    uint32_t m_nReserved64;       // +0x64
    int32_t m_iStackCount;        // +0x68
};
static_assert(offsetof(CDAC_Modifier_Poison, m_hCaster) == 0x58, "Poison::m_hCaster");
static_assert(offsetof(CDAC_Modifier_Poison, m_hAbility) == 0x5c, "Poison::m_hAbility");
static_assert(offsetof(CDAC_Modifier_Poison, m_hParent) == 0x60, "Poison::m_hParent");
static_assert(offsetof(CDAC_Modifier_Poison, m_iStackCount) == 0x68, "Poison::m_iStackCount");
