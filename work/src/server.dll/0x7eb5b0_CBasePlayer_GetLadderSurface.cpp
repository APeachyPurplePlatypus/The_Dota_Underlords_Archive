// src: public Source SDK game/shared/baseplayer_shared.cpp CBasePlayer::GetLadderSurface.
#include "source2/interfaces/ivphysics2.h"
#include "source2/server_entities.h"

enum : uint32_t { SURFACE_LADDER = 0xe2a5b837 }; // the string token of "ladder"

// server.dll:0x7eb5b0 (42 B)
surfacedata_t* CBasePlayer::GetLadderSurface(const Vector& origin) {
    return g_pPhysics2->GetSurfaceProperties()->GetSurfaceData(SURFACE_LADDER, 0);
}
