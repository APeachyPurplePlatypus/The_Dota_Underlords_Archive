#pragma once
// src: public Source SDK game/server/effects.cpp (CEffectsServer) and particle_parse.h. The module has no RTTI of an effects class any more, and
//      server.dll:0x790730 stands in no vtable: the class is not polymorphic here. Every call leaves `this` unset, so the link removed it.
// Do not include together with pvs_filter.h (another CPVSFilter).
#include "server_particle_parse.h" // first: the entity headers and the define for kv3.h
#include "server_broadcast_recipient_filter.h"
#include "server_tempents.h"

// The clients that may see a place. src: RTTI .?AVCPVSFilter@@ (vtable server.dll:0xef9dd0)
class CPVSFilter : public CRecipientFilter {
public:
    explicit CPVSFilter(const Vector& vecOrigin); // src: server.dll:0x7a8d90
    ~CPVSFilter() override {}
};

extern CTempEntsSystem g_TempEntsSystem; // src: server.dll:0x11faf98
static CTempEntsSystem* const te = &g_TempEntsSystem; // public Source SDK itempents.h; calls through it stay virtual

class CEffectsServer {
public:
    void Sparks(const Vector& position, int nMagnitude = 1, int nTrailLength = 1, const Vector* pvecDir = nullptr); // server.dll:0x790730

    // Expanded in server.dll:0x842ab0.
    void Ricochet(const Vector& position, const Vector& direction) {
        CPVSFilter filter(position);
        te->ArmorRicochet(filter, 0.0f, &position, &direction);
    }
};

extern CEffectsServer* g_pEffects; // guess: the public SDK name; its address is not in the shipped code because `this` is not read

// src: public Source SDK particle_parse.cpp, the form with a name
inline void DispatchParticleEffect(const char* pszParticleName, const Vector& vecOrigin, const QAngle& vecAngles) {
    DispatchParticleEffect(GetParticleSystemIndex(pszParticleName), vecOrigin, vecAngles);
}
