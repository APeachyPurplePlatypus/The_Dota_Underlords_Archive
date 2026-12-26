#pragma once
// src: RTTI (.?AVCDAC_Modifier_Jull_HappyHour@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("creationtime", "stack_count", "duration");
//      reads dac_modifier.h & server_entities.h read-only.
// Standalone Source 2 server CDAC_Modifier_Jull_HappyHour header.

#include <stddef.h>
#include <stdint.h>

#include "dac_modifier.h"
#include "server_entities.h"

class KeyValues;

namespace DACJullHappyHourDetail {

float KVGetFloat(KeyValues* pKV, const char* pszKey, float flDefault); // src: server.dll:0xbe0910
int32_t KVGetInt(KeyValues* pKV, const char* pszKey, int32_t nDefault); // src: server.dll:0xbe0a50
void* KVGetPtr(KeyValues* pKV, const char* pszKey, void* pDefault);     // src: server.dll:0xbe0bd0
const char* KVGetString(KeyValues* pKV, const char* pszKey, const char* pszDefault, char* pBuf, size_t nBufLen); // src: server.dll:0xbe0c60
int32_t ParseSynergyKeyword(const char* pszKeyword);                    // src: server.dll:0x230640

void ModifierSceneNodeUpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0
void ApplyModifierDamage(CDAC_NPC* pAttacker, CDAC_NPC* pVictim, CDAC_Ability* pAbility, float flDamage, int32_t nDamageType, int32_t nDamageFlags, int32_t nExtra); // src: server.dll:0x2b65f0

inline CEntityIdentity* LookupModifierIdentity(uint32_t nIdx) {
    uint32_t nChunk = nIdx >> 9;
    if (nChunk >= 64u) {
        return nullptr;
    }
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nChunk];
    if (!pChunk) {
        return nullptr;
    }
    return &pChunk[nIdx & 0x1FFu];
}

// forceinline: Source 2 CHandle::Get() FORCEINLINE inlined at modifier handle dereferences
__forceinline CBaseEntity* LookupModifierEntity(uint32_t nHandle) {
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* pId = LookupModifierIdentity(nEntry);
    if (pId && pId->m_EHandle == nHandle) {
        return pId->m_pInstance;
    }
    return nullptr;
}

// forceinline: CDAC_NPC* cast check via CHandle<CDAC_NPC>::Get() and CBaseEntity::m_bIsDACNPC (+0x20b)
__forceinline CDAC_NPC* LookupModifierDACNPC(uint32_t nHandle) {
    CBaseEntity* pEnt = LookupModifierEntity(nHandle);
    if (pEnt) {
        return pEnt->m_bIsDACNPC ? static_cast<CDAC_NPC*>(pEnt) : nullptr;
    }
    return nullptr;
}

// forceinline: CEntityInstance::GetRefEHandle serial adjustment for CHandle assignment
__forceinline uint32_t MakeModifierRefHandle(const CBaseEntity* pEnt) {
    if (!pEnt || !pEnt->m_pEntity) {
        return CBaseHandle::INVALID_EHANDLE_INDEX;
    }
    CEntityIdentity* pId = pEnt->m_pEntity;
    uint32_t nHandle = pId->m_EHandle;
    int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                      static_cast<int32_t>(pId->m_flags & 1u);
    uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
        ? CBaseHandle::ENT_ENTRY_MASK
        : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
    return (static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry;
}

// The CDAC_Modifier virtual slots are declared on the real class in dac_modifier.h (vtable 0xdba700, 93 slots).
// This alias keeps the derived-class headers that named the former slot stand-in compiling unchanged.
using CDACModifierVirtualBase = CDAC_Modifier;

// CDAC_Modifier keeps its handles as CHandle (schema type id 0x2d); same lookups by handle object.
// forceinline: Source 2 CHandle::Get() FORCEINLINE inlined at modifier handle dereferences
__forceinline CBaseEntity* LookupModifierEntity(const CBaseHandle& hEnt) {
    return LookupModifierEntity(hEnt.m_Index);
}

// forceinline: CDAC_NPC* cast check via CHandle<CDAC_NPC>::Get() and CBaseEntity::m_bIsDACNPC (+0x20b)
__forceinline CDAC_NPC* LookupModifierDACNPC(const CBaseHandle& hEnt) {
    return LookupModifierDACNPC(hEnt.m_Index);
}

} // namespace DACJullHappyHourDetail

// ---- CDAC_Modifier_Jull_HappyHour (base CDAC_Modifier 0x840) ----
// The six functions formerly declared here (0x0c85a0, 0x0c85c0, 0x0c86c0, 0x0c86e0, 0x2a3260, 0x2a3ba0) are
// CDAC_Modifier base slot bodies (slots 5, 10, 64, 65, 36, 51 of vtable 0xdba700); they are defined as
// CDAC_Modifier members in work/src/server.dll/0x0c85a0_CDAC_Modifier_Jull_HappyHour.cpp.
class CDAC_Modifier_Jull_HappyHour : public CDAC_Modifier {
public:
    // guess: one queued damage tick. ON_TAKEDAMAGE (FUN_39cc80) appends "damage_distributed_ticks" entries
    // {due time, damage share, attacker handle}; the think (FUN_39d070) applies the due ones.
    struct DistributedDamageTick_t {
        float m_flTime;          // +0x0 guess
        float m_flDamage;        // +0x4 guess
        CBaseHandle m_hAttacker; // +0x8 guess
    };
    CUtlVector<DistributedDamageTick_t> m_vecDamageTicks; // +0x840 guess
    float m_flDamageSuppressionEndTime;   // +0x858 guess: OnCreated FUN_39c6c0 stores curtime + "damage_suppression_duration"
    int32_t m_nDamageDistributedPct;      // +0x85c str "damage_distributed_pct"
    float m_flDamageDistributedDuration;  // +0x860 str "damage_distributed_duration"
    float m_flDamageSuppressionDuration;  // +0x864 str "damage_suppression_duration"
    int32_t m_nDamageDistributedTicks;    // +0x868 str "damage_distributed_ticks"
    int32_t m_nDamageIncreasePct;         // +0x86c str "damage_increase_pct"

    // src: schema enum modifierfunction MODIFIER_PROPERTY_INCOMING_DAMAGE_PERCENTAGE; registered at +0x240 by FUN_39cc50
    CModifierFunctionResult GetModifierIncomingDamage_Percentage(const CModifierParams& params); // server.dll:0x39cfc0 (115 B)
};
static_assert(offsetof(CDAC_Modifier_Jull_HappyHour, m_flDamageSuppressionEndTime) == 0x858, "m_flDamageSuppressionEndTime");
static_assert(sizeof(CDAC_Modifier_Jull_HappyHour) == 0x870, "CDAC_Modifier_Jull_HappyHour size");
