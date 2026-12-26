// src: Source SDK basecombatcharacter.cpp CBaseCombatCharacter::IsInFieldOfView(const Vector&) (slot 302 of the
//      CBasePlayer vtable server.dll:0xdf6588, next to IsLookingTowards slots 300 / 301).
#include <math.h>
#include "source2/server_entities.h"

// src: public SDK util_shared.h / player.h
inline CBasePlayer* ToBasePlayer(CBaseEntity* pEntity) {
    if (!pEntity || !pEntity->IsPlayer()) {
        return nullptr;
    }
    return static_cast<CBasePlayer*>(pEntity);
}

// src: public SDK mathlib.h
#define DEG2RAD(x) ((float)(x) * (float)(3.14159265358979323846f / 180.f))

// server.dll:0x7c4180 (111 B)
bool CBaseCombatCharacter::IsInFieldOfView(const Vector& pos) {
    if (ToBasePlayer(this)) {
        const float flCosHalfFOV = cosf(ToBasePlayer(this)->GetFOV() * DEG2RAD(0.5f));
        return IsLookingTowards(pos, flCosHalfFOV);
    }
    return IsLookingTowards(pos, 0.9f); // SDK default cosTolerance
}
