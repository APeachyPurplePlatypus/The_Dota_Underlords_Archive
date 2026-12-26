// src: RTTI .?AVCSource2Client@@ (client.dll vtable 0xe82b28, slot 11), .?AVC_PhysPropClientside@@ (vtable 0xe918b0, slot 273);
//      str "-curtimeasserts" @ 0xd6de38; public Source 2 SDK ISource2Client::SetGlobals, Source SDK physpropclientside.cpp
//      .?AVCDCGGameMovement@@ (base class CGameMovement), public Source SDK 2013 game/shared/gamemovement.cpp
//   CSource2Client::SetGlobals (0x819bc0, 241 B), CGameMovement::PerformFlyCollisionResolution (0x861280, 573 B),
//   C_PhysPropClientside::StartFadeOut (0x876630, 223 B), CRagdoll (0x88d790, 0x88da50, 0x88dc00),
//   C_EnvVolumetricFogController::InputSetToDefaults (0x288800, 387 B), C_FogController::SetLerpValues (0x28b080, 271 B),
//   C_BaseExplosionEffect::CreateLight (0x84ea80, 169 B), C_Sprite::AnimateThink (0x89d550, 317 B)
// Build scope: /GL LTCG group. g_pClientGlobalVars (client.dll:0x105fa28) is a module-internal global whose address is not
// taken; SetGlobals is its only writer, so StartFadeOut keeps the pointer across the
// m_fDeathTime store and PerformFlyCollisionResolution reads it before the velocity store.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_props.h"
#include "source2/client_dac_wearable.h"
#include "source2/tier0_commandline.h"
#include "source2/client_gamemovement.h"
#include "source2/client_move_helper.h"
#include "source2/client_dynamic_light.h"
#include "source2/client_env_volumetric_fog.h"
#include "source2/client_fog_controller.h"
#include "source2/client_sprite.h"
#include "source2/variant.h"
#include <math.h>

extern void InitClientInterpolatedGlobals(int); // src: client.dll:0x79fb80 guess: name

inline CGlobalVarsClient::CGlobalVarsClient(bool bIsClient) : m_pfnInit(nullptr), m_bInitialized(bIsClient)
{
    m_flRealTime = 0.0f;
    m_nFrameCount = 0;
    m_flAbsFrameTime = 0.0f;
    m_flFrameTime = 0.0f;
    m_flCurTime = 0.0f;
    m_nMaxClients = 0;
    m_flTickInterval = 0.0f;
    m_flInterpolatedFrameTime = 0.0f;
    m_nTickCount = 0;
    m_nSimTicksThisFrame = 0;
    m_bOverride = CommandLine()->FindParm("-curtimeasserts") != 0;
}

// The initial value is a static default object (client.dll:0x10aac10).
extern CGlobalVarsClient g_DefaultClientGlobalVars; // src: client.dll:0x10aac10 guess: name
CGlobalVarsClient* g_pClientGlobalVars = &g_DefaultClientGlobalVars;

constexpr float DEFAULT_TICK_INTERVAL = 1.0f / 60.0f; // guess: name

// client.dll:0x819bc0 (241 B)
void CSource2Client::SetGlobals(CGlobalVarsClient* pGlobals)
{
    g_pClientGlobalVars = pGlobals;
    if (!g_pClientGlobalVars) {
        static CGlobalVarsClient s_ClientGlobalVars(true);
        s_ClientGlobalVars.m_flTickInterval = DEFAULT_TICK_INTERVAL;
        g_pClientGlobalVars = &s_ClientGlobalVars;
    }
    g_pClientGlobalVars->m_pfnInit = &InitClientInterpolatedGlobals;
}

// Public Source SDK 2013 gamemovement.cpp. An inline SDK member, not a group member: the module has no separate copy, the
// shipped callers expand it (FullTossMove 0x8617ce, PerformFlyCollisionResolution 0x8613d4). Nothing here takes its address
// or calls it apart from the reconstructed caller below.
inline void CGameMovement::PushEntity(Vector& push, trace_t* pTrace)
{
    Vector end;
    VectorAdd(mv->GetAbsOrigin(), push, end);
    TracePlayerBBox(mv->GetAbsOrigin(), end, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, *pTrace);
    mv->SetAbsOrigin(pTrace->m_vEndPos);

    // So we can run impact function afterwards.
    if (pTrace->m_flFraction < 1.0f && !pTrace->m_bStartInSolid) {
        MoveHelper()->AddToTouched(pTrace, &mv->m_vecVelocity);
    }
}

enum MoveCollide_t { // public SDK const.h
    MOVECOLLIDE_DEFAULT = 0,
    MOVECOLLIDE_FLY_BOUNCE,
    MOVECOLLIDE_FLY_CUSTOM,
};

// client.dll:0x861280 (573 B)
void CGameMovement::PerformFlyCollisionResolution(trace_t& pm, Vector& move)
{
    Vector base;
    float vel;
    float backoff;

    switch (player->m_MoveCollide) {
    case MOVECOLLIDE_FLY_CUSTOM:
        break;

    case MOVECOLLIDE_FLY_BOUNCE:
    case MOVECOLLIDE_DEFAULT:
        if (player->m_MoveCollide == MOVECOLLIDE_FLY_BOUNCE)
            backoff = 2.0f - player->m_surfaceFriction;
        else
            backoff = 1;

        ClipVelocity(mv->m_vecVelocity, pm.m_vHitNormal, mv->m_vecVelocity, backoff);
        break;

    default:
        // Invalid collide type!
        break;
    }

    // stop if on ground
    if (pm.m_vHitNormal[2] > GetStandableNormalZ()) {
        base.Init();
        if (mv->m_vecVelocity[2] < sv_gravity.GetFloat() * g_pClientGlobalVars->m_flFrameTime) {
            // we're rolling on the ground, add static friction.
            SetGroundEntity(&pm);
            mv->m_vecVelocity[2] = 0;
        }

        vel = DotProduct(mv->m_vecVelocity, mv->m_vecVelocity);

        if (vel < (30 * 30) || (player->m_MoveCollide != MOVECOLLIDE_FLY_BOUNCE)) {
            SetGroundEntity(&pm);
            mv->m_vecVelocity.Init();
        } else {
            VectorScale(mv->m_vecVelocity, (1.0f - pm.m_flFraction) * g_pClientGlobalVars->m_flFrameTime * 0.9, move);
            PushEntity(move, &pm);
        }
        VectorSubtract(mv->m_vecVelocity, base, mv->m_vecVelocity);
    }
}

constexpr float FADEOUT_TIME = 1.0f; // Source SDK physpropclientside.cpp

// client.dll:0x876630 (223 B)
void C_PhysPropClientside::StartFadeOut(float flDelay)
{
    m_fDeathTime = ReadClientCurTime() + flDelay + FADEOUT_TIME;
    g_DacWearableThinkList.SetNextClientThink(GetEntityHandle(), 0, &DacWearable_ClientThinkThunk, ReadClientFrameTime() + flDelay);
}

// CRagdoll, client.dll:0x88d790 (702 B), 0x88da50 (418 B), 0x88dc00 (162 B). SetGlobals must be in the link: without a writer the
// linker takes g_pClientGlobalVars for a constant and drops the null tests.
static inline float CurTime() { return ReadClientCurTime(); }
static inline float RenderTime() { return ReadClientFrameTime(); }

#include "include/ragdoll_update.h"

static inline void AssignNetworkFloat(float& field, float value) {
    if (field != value) {
        field = value;
    }
}

// src: datadesc str "InputSetToDefaults" (client.dll:0x286ff0)
// client.dll:0x288800 (387 B)
void C_EnvVolumetricFogController::InputSetToDefaults(inputdata_t& inputdata) {
    (void)inputdata;
    AssignNetworkFloat(m_flStartScatterTime, ReadClientCurTime());
    AssignNetworkFloat(m_flStartScattering, m_flScattering);
    AssignNetworkFloat(m_flScattering, m_flDefaultScattering);
    AssignNetworkFloat(m_flStartAnisoTime, ReadClientCurTime());
    AssignNetworkFloat(m_flStartAnisotropy, m_flAnisotropy);
    AssignNetworkFloat(m_flAnisotropy, m_flDefaultAnisotropy);
    AssignNetworkFloat(m_flStartDrawDistanceTime, ReadClientCurTime());
    AssignNetworkFloat(m_flStartDrawDistance, m_flDrawDistance);
    AssignNetworkFloat(m_flDrawDistance, m_flDefaultDrawDistance);
}

static inline float& FogFloat(uint32_t& rawField) {
    return *reinterpret_cast<float*>(&rawField);
}

static inline const float& FogFloat(const uint32_t& rawField) {
    return *reinterpret_cast<const float*>(&rawField);
}

// public Source SDK C_FogController::SetLerpValues
// client.dll:0x28b080 (271 B)
void C_FogController::SetLerpValues() {
    if (m_iChangedVariables & 1) {
        m_fog.colorPrimary = m_fog.colorPrimaryLerpTo;
    }
    if (m_iChangedVariables & 2) {
        m_fog.colorSecondary = m_fog.colorSecondaryLerpTo;
    }
    if (m_iChangedVariables & 4) {
        AssignNetworkFloat(FogFloat(m_fog.start), FogFloat(m_fog.startLerpTo));
    }
    if (m_iChangedVariables & 8) {
        AssignNetworkFloat(FogFloat(m_fog.end), FogFloat(m_fog.endLerpTo));
    }
    if (m_iChangedVariables & 16) {
        AssignNetworkFloat(FogFloat(m_fog.maxdensity), FogFloat(m_fog.maxdensityLerpTo));
    }
    if (m_iChangedVariables & 32) {
        m_fog.skyboxFogFactor = m_fog.skyboxFogFactorLerpTo;
    }
    m_iChangedVariables = 0;
    AssignNetworkFloat(FogFloat(m_fog.lerptime), ReadClientCurTime());
}

// src: RTTI .?AVC_BaseExplosionEffect@@
struct dlight_t {
    int m_nKey;          // +0x00
    Vector origin;       // +0x04
    float flColorScale;  // +0x10
    uint8_t r, g, b;     // +0x14
    uint8_t m_nFlags;    // +0x17
    float flDieTime;     // +0x18
    float flRadius;      // +0x1c
};
static_assert(offsetof(dlight_t, origin) == 0x04, "dlight_t::origin");
static_assert(offsetof(dlight_t, flColorScale) == 0x10, "dlight_t::flColorScale");
static_assert(offsetof(dlight_t, flDieTime) == 0x18, "dlight_t::flDieTime");
static_assert(offsetof(dlight_t, flRadius) == 0x1c, "dlight_t::flRadius");

class IDLightManager {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual dlight_t* AllocLight(int nKey); // slot 15 (+0x78)
};
extern IDLightManager* g_pDLightManager; // src: client.dll:0x118e7b0

class C_BaseExplosionEffect {
public:
    void CreateLight(); // src: client.dll:0x84ea80 (169 B, chained)

    void* m_pOwner;           // +0x00
    Vector m_vecOrigin;       // +0x08
    uint32_t m_nReserved14;   // +0x14
    uint32_t m_nReserved18;   // +0x18
    uint32_t m_nReserved1c;   // +0x1c
    uint32_t m_nReserved20;   // +0x20
    float m_flScale;          // +0x24
    uint32_t m_fFlags;        // +0x28
};
static_assert(offsetof(C_BaseExplosionEffect, m_vecOrigin) == 0x08, "m_vecOrigin");
static_assert(offsetof(C_BaseExplosionEffect, m_flScale) == 0x24, "m_flScale");
static_assert(offsetof(C_BaseExplosionEffect, m_fFlags) == 0x28, "m_fFlags");

// client.dll:0x84ea80 (169 B, chained)
void C_BaseExplosionEffect::CreateLight() {
    if (m_fFlags & 2) {
        dlight_t* dl = g_pDLightManager->AllocLight(0);
        const Vector& o = m_vecOrigin;
        dl->origin.x = o.x;
        dl->origin.y = o.y;
        dl->origin.z = o.z;
        dl->flRadius = 200.0f;
        dl->flColorScale = m_flScale * 255.0f;
        dl->r = 255;
        dl->g = 220;
        dl->b = 128;
        dl->flDieTime = ReadClientCurTime() + 0.1f;
    }
}

// src: client.dll:0x25bd40 (guess - client entity SetNextThink helper taking time and optional context)
extern void ClientEntity_SetNextThink(C_BaseEntity* pEnt, float flNextThinkTime, const char* pszContext);

// client.dll:0x89d550 (317 B)
void C_Sprite::AnimateThink() {
    float flFrame = m_flFrame + (ReadClientCurTime() - m_flLastTime) * m_flSpriteFramerate;
    AssignNetworkFloat(m_flFrame, flFrame);
    if (m_flFrame > m_flMaxFrame && m_flMaxFrame > 0.0f) {
        AssignNetworkFloat(m_flFrame, fmodf(m_flFrame, m_flMaxFrame));
    }
    ClientEntity_SetNextThink(this, ReadClientCurTime(), nullptr);
    m_flLastTime = ReadClientCurTime();
}
