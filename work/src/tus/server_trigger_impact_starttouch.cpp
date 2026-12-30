// src: RTTI (.?AVCTriggerImpact@@ in server.dll, vtable 0xf88f28 slot 117);
//      public Source SDK 2013 game/server/triggers.cpp CTriggerImpact::Impact wired as StartTouch;
//      callees: 0xb88db0 AngleVectors, 0xb8e200 RandomVector, 0x7edb30 CBasePlayer::ViewPunch (inlined via LTCG).
#include <math.h>
#include "source2/server_trigger_impact.h"
#include "source2/server_physics_object.h"
#include "source2/mathlib/vector_inlines.h"

void AngleVectors(const QAngle& angles, Vector* forward, Vector* right, Vector* up); // src: server.dll:0xb88db0
void RandomVector(Vector& v, float minVal, float maxVal);                            // src: server.dll:0xb8e200

// src: public Source SDK mathlib/vector.h RandomVector returning by value
static inline Vector RandomVector(float minVal, float maxVal) {
    Vector v;
    RandomVector(v, minVal, maxVal);
    return v;
}

static inline CBasePlayer* ToBasePlayer(CBaseEntity* pEntity) {
    if (!pEntity || !pEntity->IsPlayer()) {
        return nullptr;
    }
    return static_cast<CBasePlayer*>(pEntity);
}

// server.dll:0x9814e0 (744 B)
void CTriggerImpact::StartTouch(CBaseEntity* pOther) {
    if (pOther && VPhysicsGetObject(pOther)) {
        Vector vecDir;
        AngleVectors(GetLocalAngles(), &vecDir, nullptr, nullptr);
        vecDir += RandomVector(-m_flNoise, m_flNoise);
        VPhysicsGetObject(pOther)->ApplyForceCenter(m_flMagnitude * vecDir);
    }

    if (pOther->IsPlayer()) {
        if (fabsf(m_flMagnitude) > 0.0f) {
            Vector vecDir;
            AngleVectors(GetLocalAngles(), &vecDir, nullptr, nullptr);
            float flScale = static_cast<float>(-(m_flViewkick * m_flMagnitude) * 0.1);
            QAngle viewPunch(vecDir.y * flScale, 0.0f, vecDir.x * flScale);
            CBasePlayer* pPlayer = ToBasePlayer(pOther);
            if (pPlayer) {
                pPlayer->CBasePlayer::ViewPunch(viewPunch);
            }
        }
    }
}
