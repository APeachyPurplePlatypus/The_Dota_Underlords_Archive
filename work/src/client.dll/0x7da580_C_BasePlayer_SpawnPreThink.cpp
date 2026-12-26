// src: RTTI .?AVC_BasePlayer@@ (client.dll vtable) slots 35, 82, 352; public Source SDK game/client/c_baseplayer.cpp
#include "../../include/source2/client_entities.h"
#include "../../include/source2/interfaces/igameeventsystem.h"
#include "../../include/source2/tier1/convar.h"
#include "../../include/source2/tier1/utldelegate.h"

enum {
    LIFE_DYING = 1,       // public SDK const.h
    FL_ONGROUND = 1 << 0,
    FL_INWATER = 1 << 9,
    WL_Eyes = 3           // public SDK const.h WaterLevel_t
};

inline void C_BasePlayer::UpdateUnderwaterState() {
    if (GetWaterLevel() == WL_Eyes) {
        if (m_bPlayerUnderwater == false)
            SetPlayerUnderwater(true);
        return;
    }
    if (m_bPlayerUnderwater)
        SetPlayerUnderwater(false);

    if (GetWaterLevel() == 0) {
        if (GetFlags() & FL_INWATER)
            RemoveFlag(FL_INWATER);
        return;
    }
    if (!(GetFlags() & FL_INWATER))
        AddFlag(FL_INWATER);
}

// client.dll:0x7df110 (215 B)
void C_BasePlayer::PreThink() {
    ItemPreFrame();
    WaterMove();
    UpdateUnderwaterState();
    RefreshLocalPlayer();

    if (m_lifeState >= LIFE_DYING)
        return;

    // If we're not on the ground, we're falling. Update our falling velocity.
    if (!(GetFlags() & FL_ONGROUND)) {
        float flFallVelocity = -GetAbsVelocity().z;
        if (m_Local.m_flFallVelocity != flFallVelocity)
            m_Local.m_flFallVelocity = flFallVelocity;
    }
}

extern C_BasePlayer* g_pLocalPlayer; // src: client.dll:0x11622d8
extern bool g_bThirdPersonActive;    // src: client.dll:0x1158ad9
enum { OBS_MODE_DEATHCAM = 1 };       // public SDK shareddefs.h

inline bool C_BasePlayer::ShouldDrawThisPlayer() {
    static ConVarRef vr_hmd_tracking_passthrough("vr_hmd_tracking_passthrough", true);
    if (vr_hmd_tracking_passthrough.IsValid() && vr_hmd_tracking_passthrough.GetBool())
        return false;
    if (this != g_pLocalPlayer)
        return true;
    if (g_bThirdPersonActive)
        return true;
    if (GetObserverMode() == OBS_MODE_DEATHCAM)
        return true;
    return false;
}

// client.dll:0x7dd070 (203 B)
bool C_BasePlayer::ShouldDraw() {
    return ShouldDrawThisPlayer() && C_BaseModelEntity::ShouldDraw();
}

// g_pGameEventSystem (interfaces/igameeventsystem.h) is client.dll:0x118f6e0 in this module.
class CEntityMessageFixAngle; // usermessages.proto, message id 141 (RTTI of the binding client.dll:0xe53480)
extern INetworkMessageInternal* g_pEntityMessageFixAngleBinding; // src: client.dll:0x118d888 guess: name

// src: client.dll:0x25ba60 (public SDK ThinkSet: function, time, context token; the fifth argument is unread here)
extern void EntityThinkSet(C_BaseEntity* pEntity, void* pfnThink, float flNextThinkTime, int nContextToken, void* pUnk);

enum { FL_CLIENT = 1 << 7, EF_NOSHADOW = 0x10 }; // public SDK const.h

// client.dll:0x7da580 (207 B)
void C_BasePlayer::OnFirstReceived() {
    CUtlDelegate<bool(const CEntityMessageFixAngle&)> handler(this, &C_BasePlayer::OnFixAngle);
    g_pGameEventSystem->RegisterGameEventHandlerAbstract(nullptr, handler.GetAbstractDelegate(), g_pEntityMessageFixAngleBinding, 0);

    // Clear all flags except for the client flag
    ClearFlags();
    AddFlag(FL_CLIENT);

    uint32_t nEffects = m_fEffects & EF_NOSHADOW;
    if (nEffects != m_fEffects) {
        SetEffects(nEffects);
        OnShadowEffectChanged();
    }

    if (m_iFOV != 0)
        m_iFOV = 0;
    EntityThinkSet(this, nullptr, 0.0f, 0, nullptr);
    SharedSpawn();

    m_bStartedFreezeFraming = false;
    m_bFinishedFreezeFraming = false;
}
