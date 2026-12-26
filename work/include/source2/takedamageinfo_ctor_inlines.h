#pragma once
// Inline constructors, copy and destructor of CTakeDamageInfo, for the sources that build or copy one and call Init (server.dll:
// 0x96ac70), which the public SDK defines in takedamageinfo.cpp. takedamageinfo_inlines.h adds the bodies of Init and of the
// default constructor for the functions that expand them. Include a header with CBaseEntity and vec3_origin (server.dll:0x12557a0) first.
// src: public Source SDK 2013 game/shared/takedamageinfo.h / .cpp.
#include <stddef.h>
#include <string.h>

#include "entity_handle_parts.h"
#include "takedamageinfo.h"
#include "vscript/script_scope.h"

// src: server.dll:0x8eabee..0x8eac37
inline CTakeDamageInfo::CTakeDamageInfo(CBaseEntity* pInflictor, CBaseEntity* pAttacker, float flDamage, int bitsDamageType, int iKillType) {
    Set(pInflictor, pAttacker, flDamage, bitsDamageType, iKillType);
}

// src: server.dll:0x7c1247, 0x842e2a, 0x843078; copies vec3_origin when no reported position is given
inline CTakeDamageInfo::CTakeDamageInfo(CBaseEntity* pInflictor, CBaseEntity* pAttacker, const Vector& damageForce, const Vector& damagePosition,
                                        float flDamage, int bitsDamageType, int iKillType, Vector* reportedPosition) {
    Vector vecReported = vec3_origin;
    if (reportedPosition)
        vecReported = *reportedPosition;
    Init(pInflictor, pAttacker, nullptr, damageForce, damagePosition, vecReported, flDamage, bitsDamageType, iKillType);
}

// src: server.dll:0x2b7850, 0x2b87f0, 0x1223b0
inline CTakeDamageInfo::CTakeDamageInfo(CBaseEntity* pInflictor, CBaseEntity* pAttacker, CBaseEntity* pWeapon, const Vector& damageForce,
                                        const Vector& damagePosition, float flDamage, int bitsDamageType, int iKillType, Vector* reportedPosition) {
    Vector vecReported = vec3_origin;
    if (reportedPosition)
        vecReported = *reportedPosition;
    Init(pInflictor, pAttacker, pWeapon, damageForce, damagePosition, vecReported, flDamage, bitsDamageType, iKillType);
}

// src: server.dll:0x8c1fe9..0x8c206a (block copy, the script scope stays with the original)
inline CTakeDamageInfo::CTakeDamageInfo(const CTakeDamageInfo& other) {
    memcpy(static_cast<void*>(this), &other, sizeof(*this));
    m_hScriptInstance = nullptr;
}

// src: server.dll:0x7c1bd1..0x7c1be4
inline CTakeDamageInfo::~CTakeDamageInfo() {
    if (m_hScriptInstance) {
        g_pScriptVM->ReleaseScope(static_cast<HSCRIPT>(m_hScriptInstance));
        m_hScriptInstance = nullptr;
    }
}

// src: server.dll:0x2b7a04..0x2b7a66 (block copy, the script scope stays with the original)
inline CTakeDamageInfo& CTakeDamageInfo::operator=(const CTakeDamageInfo& other) {
    if (this != &other) {
        memcpy(static_cast<void*>(this), &other, offsetof(CTakeDamageInfo, m_hScriptInstance));
        m_hScriptInstance = nullptr;
    }
    return *this;
}
