// src: RTTI (.?AVC_SoundscapeSystem@@ in client.dll:0x8083e0); public Source SDK 2013
//      c_soundscape.cpp C_SoundscapeSystem::GenerateRandomSoundPosition (client.dll:0x80b2a0, 382 B).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata- /Iwork/include

#include "source2/client_soundscape_system.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/mathlib_vecmat.h"

class IRandomStreamLocal {
public:
    virtual void SetSeed(int iSeed);
    virtual float RandomFloat(float flMinVal, float flMaxVal);
};

extern IRandomStreamLocal g_RandomStream; // src: client.dll:0x1169b00
extern C_BasePlayer* g_pLocalPlayer;      // src: client.dll:0x11622d8

extern void EyePositionAndVectors(C_BasePlayer* pPlayer, Vector* pOrigin, Vector* pForward, Vector* pRight, Vector* pUp); // src: client.dll:0x7b1e10

class C_SoundscapeSystem_RandomPos : public C_SoundscapeSystem {
public:
    Vector GenerateRandomSoundPosition();
};

// client.dll:0x80b2a0 (382 B)
Vector C_SoundscapeSystem_RandomPos::GenerateRandomSoundPosition() {
    float angle = (&g_RandomStream)->RandomFloat(-180.0f, 180.0f);
    float sinAngle, cosAngle;
    V_sincosf(angle, &sinAngle, &cosAngle);

    Vector origin, forward, right;
    if (g_pLocalPlayer) {
        EyePositionAndVectors(g_pLocalPlayer, &origin, &forward, &right, nullptr);
        return origin + ((right * cosAngle) + (forward * sinAngle)) * 36.0f;
    }

    return vec3_origin + ((vec3_origin * cosAngle) + (vec3_origin * sinAngle)) * 36.0f;
}
