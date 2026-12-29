// src: RTTI (.?AVCEnvSoundscape@@ in server.dll, vtable slot 13);
//      str ("UTIL_GetListenServerHost() called from a dedicated server or single-player game.");
//      imp (tier0.dll!Warning);
//      public Source SDK game/server/soundscape.cpp CEnvSoundscape::DrawDebugGeometryOverlays,
//      game/server/util.cpp UTIL_GetListenServerHost, game/shared/debugoverlay_shared.h NDebugOverlay::Line.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_env_soundscape.h"
#include "source2/server_game_clients.h"
#include "source2/interfaces/idebugoverlay.h"

constexpr uint64_t OVERLAY_BBOX_BIT = 0x04;   // public Source SDK baseentity.h
constexpr uint64_t OVERLAY_PIVOT_BIT = 0x08;  // public Source SDK baseentity.h
constexpr uint64_t OVERLAY_ABSBOX_BIT = 0x20; // public Source SDK baseentity.h

namespace NDebugOverlay { // src: public Source SDK game/shared/debugoverlay_shared.h
inline void Line(const Vector& origin, const Vector& target, int r, int g, int b, bool noDepthTest, float flDuration) {
    if (g_pDebugOverlay)
        g_pDebugOverlay->AddLineOverlayRGB(origin, target, r, g, b, noDepthTest, flDuration);
}
} // namespace NDebugOverlay

// src: public Source SDK game/server/util.cpp UTIL_PlayerByIndex
static inline CBasePlayer* UTIL_PlayerByIndex(int nPlayer) {
    if (nPlayer <= 0 || !gpGlobals || nPlayer > gpGlobals->m_nMaxClients)
        return nullptr;
    CBaseEntity* pEntity = FindWorldEntityByIndex(g_pWorldEntitySystem, nPlayer);
    CBasePlayer* pPlayer;
    if (pEntity)
        pPlayer = pEntity->IsPlayer() ? static_cast<CBasePlayer*>(pEntity) : nullptr;
    else
        pPlayer = nullptr;
    return pPlayer;
}

// src: public Source SDK game/server/util.cpp UTIL_GetListenServerHost
static CBasePlayer* UTIL_GetListenServerHost() {
    if (IsDedicatedServer()) {
        Warning("UTIL_GetListenServerHost() called from a dedicated server or single-player game.\n");
        return nullptr;
    }
    return UTIL_PlayerByIndex(1);
}

// server.dll:0x95ebb0 (331 B, 5 chunks)
void CEnvSoundscape::DrawDebugGeometryOverlays(uint64_t nDebugBits) {
    if (nDebugBits & (OVERLAY_BBOX_BIT | OVERLAY_PIVOT_BIT | OVERLAY_ABSBOX_BIT)) {
        CBasePlayer* pPlayer = UTIL_GetListenServerHost();
        if (pPlayer) {
            if (pPlayer->m_Local.m_audio.soundscapeEntityListIndex != m_soundscapeEntityListId) {
                CBaseEntity* pListener = pPlayer->GetSoundscapeListener();
                if (pListener) {
                    NDebugOverlay::Line(m_pGameSceneNode->GetAbsOrigin(), pListener->WorldSpaceCenter(), 255, 0, 255, false, 0.0f);
                }
            }
        }
    }
    CBaseEntity::DrawDebugGeometryOverlays(nDebugBits);
}
