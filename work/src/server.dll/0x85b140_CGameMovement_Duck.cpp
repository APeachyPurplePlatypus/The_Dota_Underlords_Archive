// src: RTTI .?AVCDCGGameMovement@@ slot 65 = CGameMovement::Duck (server.dll:0x85b140, 1883 B, 7 chunks);
//      client.dll twin: 0x860760 (1646 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp, with this build's integer millisecond timers.
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include <math.h>
#include "../../include/source2/server_gamemovement.h"
#include "../../include/source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBaseEntity, m_fFlags)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_bDucked)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_bDucking)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_bInDuckJump)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_nDuckTimeMsecs)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_nDuckJumpTimeMsecs)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_nJumpTimeMsecs)

#define FL_DUCKING (1 << 1)
#define PFLAG_OBSERVER (1u << 3) // public SDK shareddefs.h

extern void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600

static inline void AddFlag(CBaseEntity* pEntity, uint32_t nFlags)
{
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags | nFlags);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

static inline const CConcreteEntityListView* GameEntityList()
{
    return reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList);
}

static inline int EntitySystemEntryIndex(const CBaseHandle& h)
{
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// forceinline: Source 2 CHandle::Get identity-then-instance lookup expanded inline in CGameMovement::Duck (server.dll:0x85b140)
static __forceinline CEntityIdentity* EntityListIdentity(const CConcreteEntityListView* pList, const CBaseHandle& hEnt)
{
    if (hEnt.m_Index == 0xFFFFFFFFu || hEnt.m_Index == 0xFFFFFFFEu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity;
}

// forceinline: Source 2 CHandle::Get identity-then-instance lookup expanded inline in CGameMovement::Duck (server.dll:0x85b140)
static __forceinline CBaseEntity* GameEntityFromHandle(const CBaseHandle& h)
{
    CBaseHandle hEnt(EntitySystemEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS));
    CEntityIdentity* pIdentity = EntityListIdentity(GameEntityList(), hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// public SDK mathlib/mathlib.h
static inline float fpmin(float a, float b) { return (a < b) ? a : b; }
static inline float fpmax(float a, float b) { return (a > b) ? a : b; }

static inline float FractionDucked(int msecs)
{
    return fpmin(fpmax((float)msecs / (float)TIME_TO_DUCK_MSECS, 0.0f), 1.0f);
}

static inline float FractionUnDucked(int msecs)
{
    return fpmin(fpmax((float)msecs / (float)TIME_TO_UNDUCK_MSECS, 0.0f), 1.0f);
}

template <class Changer, class Type>
// forceinline: CNetworkVarBase::Set expanded inline at all 10 assignment sites in CGameMovement::Duck (server.dll:0x85b140)
static __forceinline const Type& SetNetVarInlined(Type& var, const Type val)
{
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
    return var;
}

// public SDK CBasePlayer::IsObserver (m_afPhysicsFlags & PFLAG_OBSERVER)
static inline bool IsPlayerObserverFlag(const CBasePlayer* p)
{
    return (p->m_afPhysicsFlags & PFLAG_OBSERVER) ? true : false;
}

void CGameMovement::Duck()
{
    int buttonsChanged = (mv->m_nOldButtons ^ mv->m_nButtons);
    int buttonsPressed = buttonsChanged & mv->m_nButtons;
    int buttonsReleased = buttonsChanged & mv->m_nOldButtons;

    bool bInAir = (GameEntityFromHandle(player->m_hGroundEntity) == NULL);
    bool bInDuck = (player->m_fFlags & FL_DUCKING) ? true : false;
    bool bDuckJump = (player->m_Local.m_nJumpTimeMsecs > 0);
    bool bDuckJumpTime = (player->m_Local.m_nDuckJumpTimeMsecs > 0);

    if (mv->m_nButtons & IN_DUCK) {
        mv->m_nOldButtons |= IN_DUCK;
    } else {
        mv->m_nOldButtons &= ~IN_DUCK;
    }

    if (player->m_iHealth <= 0)
        return;

    HandleDuckingSpeedCrop();

    if ((mv->m_nButtons & IN_DUCK) || player->m_Local.m_bDucking || bInDuck || bDuckJump) {
        if ((mv->m_nButtons & IN_DUCK) || bDuckJump) {
            if ((buttonsPressed & IN_DUCK) && !bInDuck && !bDuckJump && !bDuckJumpTime) {
                SetNetVarInlined<CPlayerLocalData_NetworkVar_m_nDuckTimeMsecs>(player->m_Local.m_nDuckTimeMsecs, (uint32_t)GAMEMOVEMENT_DUCK_TIME);
                SetNetVarInlined<CPlayerLocalData_NetworkVar_m_bDucking>(player->m_Local.m_bDucking, true);
            }

            if (player->m_Local.m_bDucking && !bDuckJump && !bDuckJumpTime) {
                int nDuckMilliseconds = MAX(0, GAMEMOVEMENT_DUCK_TIME - (int)player->m_Local.m_nDuckTimeMsecs);

                if ((nDuckMilliseconds > TIME_TO_DUCK_MSECS) || bInDuck || bInAir) {
                    FinishDuck();
                } else {
                    float flDuckFraction = SimpleSpline(FractionDucked(nDuckMilliseconds));
                    SetDuckedEyeOffset(flDuckFraction);
                }
            }

            if (bDuckJump) {
                if (!bInDuck) {
                    StartUnDuckJump();
                } else {
                    if (!(mv->m_nButtons & IN_DUCK)) {
                        trace_t trace;
                        if (CanUnDuckJump(trace)) {
                            FinishUnDuckJump(trace);
                            SetNetVarInlined<CPlayerLocalData_NetworkVar_m_nDuckJumpTimeMsecs>(
                                player->m_Local.m_nDuckJumpTimeMsecs,
                                (uint32_t)(int)(((float)TIME_TO_UNDUCK_MSECS * (1.0f - trace.m_flFraction)) + (float)(GAMEMOVEMENT_DUCK_TIME - TIME_TO_UNDUCK_MSECS)));
                        }
                    }
                }
            }
        } else {
            if (player->m_Local.m_bInDuckJump) {
                if (!(mv->m_nButtons & IN_DUCK)) {
                    trace_t trace;
                    if (CanUnDuckJump(trace)) {
                        FinishUnDuckJump(trace);

                        if (trace.m_flFraction < 1.0f) {
                            SetNetVarInlined<CPlayerLocalData_NetworkVar_m_nDuckJumpTimeMsecs>(
                                player->m_Local.m_nDuckJumpTimeMsecs,
                                (uint32_t)(int)(((float)TIME_TO_UNDUCK_MSECS * (1.0f - trace.m_flFraction)) + (float)(GAMEMOVEMENT_DUCK_TIME - TIME_TO_UNDUCK_MSECS)));
                        }
                    }
                } else {
                    SetNetVarInlined<CPlayerLocalData_NetworkVar_m_bInDuckJump>(player->m_Local.m_bInDuckJump, false);
                }
            }

            if (bDuckJumpTime)
                return;

            if (player->m_Local.m_bAllowAutoMovement || bInAir || player->m_Local.m_bDucking) {
                if ((buttonsReleased & IN_DUCK)) {
                    if (bInDuck && !bDuckJump) {
                        SetNetVarInlined<CPlayerLocalData_NetworkVar_m_nDuckTimeMsecs>(player->m_Local.m_nDuckTimeMsecs, (uint32_t)GAMEMOVEMENT_DUCK_TIME);
                    } else if (player->m_Local.m_bDucking && !player->m_Local.m_bDucked) {
                        int elapsedMilliseconds = GAMEMOVEMENT_DUCK_TIME - player->m_Local.m_nDuckTimeMsecs;

                        float fracDucked = FractionDucked(elapsedMilliseconds);
                        int remainingUnduckMilliseconds = (int)(fracDucked * TIME_TO_UNDUCK_MSECS);

                        SetNetVarInlined<CPlayerLocalData_NetworkVar_m_nDuckTimeMsecs>(
                            player->m_Local.m_nDuckTimeMsecs,
                            (uint32_t)(GAMEMOVEMENT_DUCK_TIME - TIME_TO_UNDUCK_MSECS + remainingUnduckMilliseconds));
                    }
                }

                if (CanUnduck()) {
                    if ((player->m_Local.m_bDucking || player->m_Local.m_bDucked)) {
                        int nDuckMilliseconds = MAX(0, GAMEMOVEMENT_DUCK_TIME - (int)player->m_Local.m_nDuckTimeMsecs);

                        if (nDuckMilliseconds > TIME_TO_UNDUCK_MSECS || (bInAir && !bDuckJump)) {
                            FinishUnDuck();
                        } else {
                            float flDuckFraction = SimpleSpline(1.0f - FractionUnDucked(nDuckMilliseconds));
                            SetDuckedEyeOffset(flDuckFraction);
                            SetNetVarInlined<CPlayerLocalData_NetworkVar_m_bDucking>(player->m_Local.m_bDucking, true);
                        }
                    }
                } else {
                    if (player->m_Local.m_nDuckTimeMsecs != GAMEMOVEMENT_DUCK_TIME) {
                        SetDuckedEyeOffset(1.0f);
                        SetNetVarInlined<CPlayerLocalData_NetworkVar_m_nDuckTimeMsecs>(player->m_Local.m_nDuckTimeMsecs, (uint32_t)GAMEMOVEMENT_DUCK_TIME);
                        SetNetVarInlined<CPlayerLocalData_NetworkVar_m_bDucked>(player->m_Local.m_bDucked, true);
                        SetNetVarInlined<CPlayerLocalData_NetworkVar_m_bDucking>(player->m_Local.m_bDucking, false);
                        AddFlag(player, FL_DUCKING);
                    }
                }
            }
        }
    } else {
        bool bIsObs = IsPlayerObserverFlag(player);
        if (!(player->m_iHealth <= 0) && !bIsObs && !player->IsInAVehicle()) {
            if (player->m_Local.m_nDuckJumpTimeMsecs == 0) {
                float flViewOffsetZ = player->GetViewOffset().z;
                if (fabs(flViewOffsetZ - GetPlayerViewOffset(false).z) > 0.1) {
                    SetDuckedEyeOffset(0.0f);
                }
            }
        }
    }
}
