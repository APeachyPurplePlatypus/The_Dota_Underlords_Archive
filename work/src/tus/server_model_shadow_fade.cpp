// Link group: the shipped code loads gpGlobals again before the store of the new strength; only linked code does that here.
// src: function table entries "SUB_PerformShadowFadeOut", "SUB_StartShadowFadeIn", "SUB_PerformShadowFadeIn" and "SUB_StopShadowFade"
// of the data description of CBaseModelEntity (server.dll:0x7062c0); EF_NOSHADOW, AddEffects and RemoveEffects: public Source SDK;
// schema m_flShadowStrength. The last function is expanded into the others. SUB_StartShadowFadeOut (0x705a00) is parked.
#include "source2/mathlib/approach.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_entity_think.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseModelEntity, m_flShadowStrength)

enum { EF_NOSHADOW = 0x10 };                              // public Source SDK
constexpr uint32_t THINK_CONTEXT_SHADOW_FADE = 0x7574958c; // hash of a context name that is not in the binary
constexpr float SHADOW_NOT_FADING = -1.0f;

static float GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

inline bool IsShadowHidden(const CBaseModelEntity* pEntity) { return static_cast<bool>((pEntity->m_fEffects >> 4) & 1u); }
inline void AddEffects(CBaseModelEntity* pEntity, int nEffects) { pEntity->SetEffects(pEntity->m_fEffects | nEffects); }
inline void RemoveEffects(CBaseModelEntity* pEntity, int nEffects) { pEntity->SetEffects(pEntity->m_fEffects & ~nEffects); }
inline void SetShadowStrength(CBaseModelEntity* pEntity, float flStrength) {
    SetNetworkVar<CBaseModelEntity_NetworkVar_m_flShadowStrength>(pEntity->m_flShadowStrength, flStrength);
}
inline void SetShadowThink(CBaseModelEntity* pEntity, void (CBaseModelEntity::*pfnThink)(), float flNextThink) {
    Entity_SetThink(pEntity, static_cast<BASEPTR>(pfnThink), flNextThink, ThinkContextToken(THINK_CONTEXT_SHADOW_FADE), nullptr);
}
inline float ShadowFadeStep() {
    constexpr float MAX_FRAME_TIME = 0.1f;
    return gpGlobals->m_flFrameTime < MAX_FRAME_TIME ? gpGlobals->m_flFrameTime : MAX_FRAME_TIME;
}

// server.dll:0x705b50 (459 B)
void CBaseModelEntity::SUB_PerformShadowFadeOut() {
    if (IsShadowHidden(this)) {
        SUB_StopShadowFade();
        return;
    }
    SetShadowStrength(this, UTIL_Approach(0.0f, m_flShadowStrength, ShadowFadeStep()));
    if (m_flShadowStrength <= 0.0f)
        SetShadowThink(this, &CBaseModelEntity::SUB_StopShadowFade, GetCurTime() + 0.5f);
    else
        SetShadowThink(this, &CBaseModelEntity::SUB_PerformShadowFadeOut, GetCurTime());
}

// server.dll:0x705d20 (270 B)
void CBaseModelEntity::SUB_StartShadowFadeIn(float flDelay) {
    if (IsShadowHidden(this)) {
        SetShadowStrength(this, 0.0f);
        RemoveEffects(this, EF_NOSHADOW);
    }
    if (m_flShadowStrength <= SHADOW_NOT_FADING)
        SetShadowStrength(this, 0.0f);
    SetShadowThink(this, &CBaseModelEntity::SUB_PerformShadowFadeIn, GetCurTime() + flDelay);
}

// server.dll:0x705e30 (529 B)
void CBaseModelEntity::SUB_PerformShadowFadeIn() {
    if (IsShadowHidden(this)) {
        SetShadowStrength(this, 0.0f);
        SUB_StopShadowFade();
        return;
    }
    SetShadowStrength(this, UTIL_Approach(1.0f, m_flShadowStrength, ShadowFadeStep()));
    if (m_flShadowStrength >= 1.0f)
        SetShadowThink(this, &CBaseModelEntity::SUB_StopShadowFade, GetCurTime() + 0.5f);
    else
        SetShadowThink(this, &CBaseModelEntity::SUB_PerformShadowFadeIn, GetCurTime());
}

// server.dll:0x706050 (143 B)
void CBaseModelEntity::SUB_StopShadowFade() {
    SetShadowThink(this, nullptr, 0.0f);
    if (m_flShadowStrength >= 1.0f)
        RemoveEffects(this, EF_NOSHADOW);
    else
        AddEffects(this, EF_NOSHADOW);
    SetShadowStrength(this, SHADOW_NOT_FADING);
}
