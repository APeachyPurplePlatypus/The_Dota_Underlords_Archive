// src: public Source SDK game/server/player.cpp CBasePlayer::DrawDebugGeometryOverlays;
//      RTTI .?AVCBasePlayer@@ slot 13 (+0x68); ConVar "buddha" @ server.dll:0x12897a0.
#include "source2/server_entities.h"
#include "source2/interfaces/idebugoverlay.h"
#include "source2/mathlib/vector_inlines.h"

static constexpr uint64_t OVERLAY_BUDDHA_MODE = 0x40000000ULL; // public Source SDK baseentity.h

static inline void DebugOverlayLine(const Vector& origin, const Vector& target, int r, int g, int b, bool noDepthTest, float flDuration) {
    if (g_pDebugOverlay) {
        g_pDebugOverlay->AddLineOverlayRGB(origin, target, r, g, b, noDepthTest, flDuration);
    }
}

// server.dll:0x8dfc20 (743 B)
void CBasePlayer::DrawDebugGeometryOverlays(uint64_t nDebugBits) {
    if (nDebugBits & OVERLAY_BUDDHA_MODE) {
        if (buddha.GetBool()) {
            Vector forward, right, up;
            GetVectors(&forward, &right, &up);

            Vector center = EyePosition() + forward * 64.0f;
            right *= 25.0f;
            up *= 25.0f;

            DebugOverlayLine(center + right + up, center - right - up, 255, 0, 0, true, 0.0f);
            DebugOverlayLine(center + right - up, center - right + up, 255, 0, 0, true, 0.0f);
        }
    }

    CBaseEntity::DrawDebugGeometryOverlays(nDebugBits);
}
