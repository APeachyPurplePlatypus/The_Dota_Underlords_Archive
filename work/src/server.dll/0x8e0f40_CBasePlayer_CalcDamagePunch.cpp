// src: RTTI (.?AVCBasePlayer@@ in server.dll:0x8e0f40, 211 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"

extern "C" __declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal);

struct CServerPunchConVarView {
    uint64_t m_aConVarHeader[0x58 / sizeof(uint64_t)];
    int32_t m_nValue; // +0x58
};
static_assert(offsetof(CServerPunchConVarView, m_nValue) == 0x58, "m_nValue");

extern CServerPunchConVarView* g_pPlayerDamagePunchConVar;

struct CServerDamagePunchInfo {
    Vector m_vecDamageForce;      // +0x00
    Vector m_vecDamagePosition;   // +0x0c
    Vector m_vecReportedPosition; // +0x18
    Vector m_vecDamageDirection;  // +0x24
    uint64_t m_pInflictorLink;    // +0x30
    CBaseHandle m_hInflictor;     // +0x38
    CBaseHandle m_hAttacker;      // +0x3c
    CBaseHandle m_hAbility;       // +0x40
    float m_flDamage;             // +0x44
};
static_assert(offsetof(CServerDamagePunchInfo, m_hAttacker) == 0x3c, "m_hAttacker");
static_assert(offsetof(CServerDamagePunchInfo, m_flDamage) == 0x44, "m_flDamage");

class CServerPlayerDamagePunch : public CBaseEntity {
public:
    float CalcDamageViewPunch(const CServerDamagePunchInfo& info); // server.dll:0x8e0f40 (211 B)

    bool CallIsFriendlyAttacker(CBaseEntity* pAttacker) {
        typedef bool (*Fn)(CServerPlayerDamagePunch*, CBaseEntity*);
        return (*reinterpret_cast<Fn* const*>(this))[0x8b8 / 8](this, pAttacker);
    }
};

float CServerPlayerDamagePunch::CalcDamageViewPunch(const CServerDamagePunchInfo& info) {
    float flPunch = -2.0f;
    if (g_pPlayerDamagePunchConVar->m_nValue != 0) {
        CBaseEntity* pAttacker = EntityFromHandle(info.m_hAttacker);
        if (pAttacker && !CallIsFriendlyAttacker(pAttacker)) {
            if (info.m_flDamage > 10.0f) {
                flPunch = -10.0f;
            } else {
                flPunch = RandomFloat(-5.0f, -7.0f);
            }
        }
    }
    return flPunch;
}
