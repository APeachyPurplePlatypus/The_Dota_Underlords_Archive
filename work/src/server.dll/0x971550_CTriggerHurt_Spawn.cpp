// src: RTTI .?AVCTriggerHurt@@ slot 7; public Source SDK game/server/triggers.cpp CTriggerHurt::Spawn.
#include "source2/server_trigger_hurt.h"
#include "source2/vstdlib_random.h"
#include "source2/server_entity_think.h"

class CNavMesh;
extern CNavMesh* TheNavMesh; // src: server.dll:0x1259f68

void Server_BaseTriggerSpawn(CBaseTrigger* pSelf, CEntityKeyValues* pKV);       // src: server.dll:0x96f220
void Server_BaseTriggerInitTrigger(CBaseTrigger* pSelf, CEntityKeyValues* pKV); // src: server.dll:0x96f7c0
void Server_CollisionSetSolidBounds(CCollisionProperty* pProp, CEntityKeyValues* pKV, int32_t nSolidType, const Vector& mins, const Vector& maxs); // src: server.dll:0x804110

enum { DMG_RADIATION = 1 << 18 }; // public Source SDK shareddefs.h

inline float CurTime() {
    if (!gpGlobals)
        return 0.0f;
    return gpGlobals->GetCurTime();
}

// server.dll:0x971550 (348 B)
void CTriggerHurt::Spawn(CEntityKeyValues* pKeyValues) {
    Server_BaseTriggerSpawn(this, pKeyValues);
    Server_BaseTriggerInitTrigger(this, pKeyValues);

    m_flOriginalDamage = m_flDamage;

    Entity_SetNextThink(this, TICK_NEVER_THINK, ThinkContextToken());
    Entity_SetThink(this, nullptr, 0.0f, ThinkContextToken(), nullptr);
    if (m_bitsDamageInflict & DMG_RADIATION) {
        Entity_SetThink(this, static_cast<BASEPTR>(&CTriggerHurt::RadiationThink), 0.0f, ThinkContextToken(), nullptr);
        Entity_SetNextThink(this, CurTime() + random->RandomFloat(0.0f, 0.5f), ThinkContextToken());
    }

    if (TheNavMesh)
        Entity_SetThink(this, static_cast<BASEPTR>(&CTriggerHurt::NavThink), CurTime(), ThinkContextToken(0xc72d8f8fu), nullptr);
}

static inline Vector NegateExtent(const Vector& v) {
    Vector r;
    r.x = -v.x;
    r.y = -v.y;
    r.z = -v.z;
    return r;
}

// server.dll:0x971380 (438 B)
void CScriptTriggerHurt::Spawn(CEntityKeyValues* pKeyValues) {
    Vector vMins = NegateExtent(m_vExtent);
    Server_CollisionSetSolidBounds(&m_Collision, pKeyValues, 2, vMins, m_vExtent);
    CTriggerHurt::Spawn(pKeyValues);
}
