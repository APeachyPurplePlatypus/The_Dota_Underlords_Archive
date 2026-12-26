// src: RTTI .?AVCBaseEntity@@ slot 29; public Source SDK baseentity.cpp CBaseEntity::TakeDamage, whose two warnings name it.
#include "source2/server_entities.h"


bool operator==(const Vector& a, const Vector& b); // src: server.dll:0x0a3960
__declspec(dllimport) void DevWarning(const char* pMsg, ...); // tier0/dbg.h

#define DMG_GENERIC 0 // public Source SDK shareddefs.h

// server.dll:0x7d0f30 (278 B)
bool CBaseEntity::ShouldIgnoreDamage(const CTakeDamageInfo& inputInfo) {
    if (!g_pGameRules)
        return true;

    bool bHasPhysicsForceDamage = !g_pGameRules->Damage_NoPhysicsForce(inputInfo.m_bitsDamageType);
    if (bHasPhysicsForceDamage && inputInfo.m_bitsDamageType != DMG_GENERIC) {
        // This damage type requires a physics damage force and position.
        if (inputInfo.m_vecDamageForce == vec3_origin || inputInfo.m_vecDamagePosition == vec3_origin) {
            static int warningCount = 0;
            if (++warningCount < 10) {
                if (inputInfo.m_vecDamageForce == vec3_origin)
                    DevWarning("CBaseEntity::TakeDamage:  with inputInfo.GetDamageForce() == vec3_origin\n");
                if (inputInfo.m_vecDamagePosition == vec3_origin)
                    DevWarning("CBaseEntity::TakeDamage:  with inputInfo.GetDamagePosition() == vec3_origin\n");
            }
        }
    }

    // Make sure our damage filter allows the damage.
    if (!PassesDamageFilter(inputInfo))
        return true;

    if (!g_pGameRules->AllowDamage(this, inputInfo))
        return true;

    return false;
}
