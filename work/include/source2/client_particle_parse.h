#pragma once
// Dispatch of a particle system by its name. src: public Source SDK game/shared/particle_parse.h (DispatchParticleEffect with a
//      position), game/client/particle_system.cpp ParticleEffectCallback; str "ParticleEffect" (client effect table client.dll:0x10b36a0),
//      "Attempted to find unknown particle system \"%s\"\n".
#include "effect_dispatch_data.h"
#include "tier1/splitscreenslot.h"

class IRecipientFilter;

// Public SDK QAngle::operator!= (a member there; free here, because mathlib/vector.h does not have it). The same code as Vector's.
bool operator!=(const QAngle& a, const QAngle& b); // client.dll:0x90880

enum EParticleDispatchFlags { // public SDK particle_parse.h; the value 4 is a guess for the second name (2 there)
    PARTICLE_DISPATCH_FROM_ENTITY = 1 << 0,     // client.dll:0x86881a
    PARTICLE_DISPATCH_RESET_PARTICLES = 1 << 2, // client.dll:0x868a88
};

enum { PATTACH_CUSTOMORIGIN = 2 }; // public SDK ParticleAttachment_t; client.dll:0x868d5b

// client.dll:0x868850. Eight parameters: every caller keeps two unused places behind the sixth (8 bytes each), and the fourth is
// never set; pEntity, pFilter and bAllowDormantSpawn (names of the public SDK) are not read. guess: their types.
// The slot is a CSplitScreenSlot: all 28 calls pass -1, and a link folds an int that is the same in every call, but not a class.
void DispatchParticleEffect(const char* pszParticleName, Vector vecOrigin, QAngle vecAngles, C_BaseEntity* pEntity = nullptr,
                            bool bResetAllParticlesOnEntity = false, CSplitScreenSlot nSplitScreenPlayerSlot = CSplitScreenSlot(-1), IRecipientFilter* pFilter = nullptr,
                            bool bAllowDormantSpawn = false);

void ParticleEffectCallback(const CEffectData& data, CSplitScreenSlot nSplitScreenPlayerSlot); // client.dll:0x73f6f0
