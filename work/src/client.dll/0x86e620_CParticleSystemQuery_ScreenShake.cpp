// src: RTTI .?AVCParticleSystemQuery@@ (client.dll vtable 0xe92620, slots 32 and 33);
//      str "C:\buildworker\dac_rel_win64\build\src\game\shared\particlesystemquery.cpp" (lines 0x5d5 and 0x608)
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_particlequery.h"
#include "../../include/source2/client_vieweffects.h"
#include "../../include/source2/mathlib/vector_inlines.h"
#include "../../include/source2/tier0_fastmutex.h"

#define PARTICLESYSTEMQUERY_CPP "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\particlesystemquery.cpp"

extern Vector vec3_invalid;                          // src: client.dll:0x104a860
bool operator==(const Vector& v1, const Vector& v2); // src: client.dll:0x8f040
extern CThreadFastMutex g_ScreenShakeMutex;          // src: client.dll:0x1175010 guess: name

// guess: name. A control point keeps the handle of its entity as a 64-bit number.
static inline C_BaseEntity* EntityFromControlPointObject(uint64_t nObject) {
    C_BaseEntity* pEntity = nullptr;
    if (nObject) {
        pEntity = EntityFromHandle(CBaseHandle(static_cast<uint32_t>(nObject)));
    }
    return pEntity;
}

// guess: name; expanded in all functions with a control point
static inline C_BaseEntity* GetControlPointEntity(IPsqParticleCollection* pParticles, int nControlPointNumber) {
    if (nControlPointNumber < 0 || !pParticles->HasControlPointObject(nControlPointNumber)) {
        return nullptr;
    }
    return EntityFromControlPointObject(pParticles->GetControlPointObject(nControlPointNumber));
}

// client.dll:0x86e620 (593 B). The distance is that of the position to itself (shipped takes the root of a constant 0); the public SDK
// (UTIL_ScreenShake, ComputeShakeAmplitude) has the same falloff with the distance to the player.
void CParticleSystemQuery::ShakeScreenAtPosition(const Vector& vecPosition, float flAmplitude, float flFrequency, float flDuration, float flRadius) {
    if (m_nMode != 0) {
        return;
    }
    Vector vecCenter;
    vecCenter = vecPosition;
    if (vecCenter == vec3_invalid) {
        return;
    }
    Vector vecDelta = vecCenter - vecCenter;
    float flDistance = vecDelta.Length();
    if (flDistance > flRadius) {
        return;
    }
    float flFalloff = 1.0f - (flDistance / flRadius);
    float flLocalAmplitude = flAmplitude * flFalloff;
    if (flLocalAmplitude > 0) {
        CAutoLockT<CThreadFastMutex> lock(g_ScreenShakeMutex, PARTICLESYSTEMQUERY_CPP, 0x5d5);
        ScreenShake_t shake;
        shake.amplitude = flLocalAmplitude;
        shake.frequency = flFrequency;
        shake.duration = flDuration;
        shake.direction = Vector(0, 0, 0);
        shake.command = SHAKE_START;
        GetViewEffects()->Shake(shake);
    }
}

// client.dll:0x86e880 (580 B). Shipped asks whether the entity is a player and does nothing with the answer.
void CParticleSystemQuery::ShakeScreenOfControlPoint(const Vector& vecPosition, float flAmplitude, float flFrequency, float flDuration,
                                                     IPsqParticleCollection* pParticles, int nControlPointNumber) {
    if (m_nMode != 0) {
        return;
    }
    ToBasePlayer(GetControlPointEntity(pParticles, nControlPointNumber));
    CAutoLockT<CThreadFastMutex> lock(g_ScreenShakeMutex, PARTICLESYSTEMQUERY_CPP, 0x608);
    ScreenShake_t shake;
    shake.amplitude = flAmplitude;
    shake.frequency = flFrequency;
    shake.duration = flDuration;
    shake.direction = Vector(0, 0, 0);
    shake.command = SHAKE_START;
    GetViewEffects()->Shake(shake);
}
