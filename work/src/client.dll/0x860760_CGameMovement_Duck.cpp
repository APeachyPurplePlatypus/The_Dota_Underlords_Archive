// src: RTTI .?AVCDCGGameMovement@@ slot 65 = CGameMovement::Duck (client.dll:0x860760, 1646 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp, with this build's integer millisecond timers.
#include <math.h>
#include "../../include/source2/client_gamemovement.h"
#include "include/w193_entity_lookup.h"

#define FL_DUCKING (1 << 1) // public SDK const.h

// public SDK mathlib/mathlib.h
static inline float fpmin(float a, float b) { return (a < b) ? a : b; }
static inline float fpmax(float a, float b) { return (a > b) ? a : b; }

// Transition fractions, clamped to 0..1 (the two divisors are the build's 0.0025 and 0.005 constants).
static inline float FractionDucked(int msecs)
{
    return fpmin(fpmax((float)msecs / (float)TIME_TO_DUCK_MSECS, 0.0f), 1.0f);
}

static inline float FractionUnDucked(int msecs)
{
    return fpmin(fpmax((float)msecs / (float)TIME_TO_UNDUCK_MSECS, 0.0f), 1.0f);
}

void CGameMovement::Duck()
{
    int buttonsChanged = (mv->m_nOldButtons ^ mv->m_nButtons); // These buttons have changed this frame
    int buttonsPressed = buttonsChanged & mv->m_nButtons;      // The changed ones still down are "pressed"
    int buttonsReleased = buttonsChanged & mv->m_nOldButtons;  // The changed ones which were previously down are "released"

    // Check to see if we are in the air.
    bool bInAir = (GameEntityFromHandle(player->m_hGroundEntity) == NULL);
    bool bInDuck = (player->m_fFlags & FL_DUCKING) ? true : false;
    bool bDuckJump = (player->m_Local.m_nJumpTimeMsecs > 0);
    bool bDuckJumpTime = (player->m_Local.m_nDuckJumpTimeMsecs > 0);

    if (mv->m_nButtons & IN_DUCK) {
        mv->m_nOldButtons |= IN_DUCK;
    } else {
        mv->m_nOldButtons &= ~IN_DUCK;
    }

    // Handle death.
    if (player->GetHealth() <= 0)
        return;

    // Slow down ducked players.
    HandleDuckingSpeedCrop();

    // If the player is holding down the duck button, the player is in duck transition, ducking, or duck-jumping.
    if ((mv->m_nButtons & IN_DUCK) || player->m_Local.m_bDucking || bInDuck || bDuckJump) {
        // DUCK
        if ((mv->m_nButtons & IN_DUCK) || bDuckJump) {
            // Have the duck button pressed, but the player currently isn't in the duck position.
            if ((buttonsPressed & IN_DUCK) && !bInDuck && !bDuckJump && !bDuckJumpTime) {
                SetNetworkedValue(player->m_Local.m_nDuckTimeMsecs, (uint32_t)GAMEMOVEMENT_DUCK_TIME);
                SetNetworkedValue(player->m_Local.m_bDucking, true);
            }

            // The player is in duck transition and not duck-jumping.
            if (player->m_Local.m_bDucking && !bDuckJump && !bDuckJumpTime) {
                int nDuckMilliseconds = MAX(0, GAMEMOVEMENT_DUCK_TIME - (int)player->m_Local.m_nDuckTimeMsecs);

                // Finish in duck transition when transition time is over, in "duck", in air.
                if ((nDuckMilliseconds > TIME_TO_DUCK_MSECS) || bInDuck || bInAir) {
                    FinishDuck();
                } else {
                    // Calc parametric time
                    float flDuckFraction = SimpleSpline(FractionDucked(nDuckMilliseconds));
                    SetDuckedEyeOffset(flDuckFraction);
                }
            }

            if (bDuckJump) {
                // Make the bounding box small immediately.
                if (!bInDuck) {
                    StartUnDuckJump();
                } else {
                    // Check for a crouch override.
                    if (!(mv->m_nButtons & IN_DUCK)) {
                        trace_t trace;
                        if (CanUnDuckJump(trace)) {
                            FinishUnDuckJump(trace);
                            SetNetworkedValue(player->m_Local.m_nDuckJumpTimeMsecs,
                                              (uint32_t)(int)(((float)TIME_TO_UNDUCK_MSECS * (1.0f - trace.m_flFraction)) + (float)(GAMEMOVEMENT_DUCK_TIME - TIME_TO_UNDUCK_MSECS)));
                        }
                    }
                }
            }
        }
        // UNDUCK (or attempt to...)
        else {
            if (player->m_Local.m_bInDuckJump) {
                // Check for a crouch override.
                if (!(mv->m_nButtons & IN_DUCK)) {
                    trace_t trace;
                    if (CanUnDuckJump(trace)) {
                        FinishUnDuckJump(trace);

                        if (trace.m_flFraction < 1.0f) {
                            SetNetworkedValue(player->m_Local.m_nDuckJumpTimeMsecs,
                                              (uint32_t)(int)(((float)TIME_TO_UNDUCK_MSECS * (1.0f - trace.m_flFraction)) + (float)(GAMEMOVEMENT_DUCK_TIME - TIME_TO_UNDUCK_MSECS)));
                        }
                    }
                } else {
                    SetNetworkedValue(player->m_Local.m_bInDuckJump, false);
                }
            }

            if (bDuckJumpTime)
                return;

            // Try to unduck unless automovement is not allowed
            // NOTE: When not onground, you can always unduck
            if (player->m_Local.m_bAllowAutoMovement || bInAir || player->m_Local.m_bDucking) {
                // We released the duck button, we aren't in "duck" and we are not in the air - start unduck transition.
                if ((buttonsReleased & IN_DUCK)) {
                    if (bInDuck && !bDuckJump) {
                        SetNetworkedValue(player->m_Local.m_nDuckTimeMsecs, (uint32_t)GAMEMOVEMENT_DUCK_TIME);
                    } else if (player->m_Local.m_bDucking && !player->m_Local.m_bDucked) {
                        // Invert time if release before fully ducked!!!
                        int elapsedMilliseconds = GAMEMOVEMENT_DUCK_TIME - player->m_Local.m_nDuckTimeMsecs;

                        float fracDucked = FractionDucked(elapsedMilliseconds);
                        int remainingUnduckMilliseconds = (int)(fracDucked * TIME_TO_UNDUCK_MSECS);

                        SetNetworkedValue(player->m_Local.m_nDuckTimeMsecs,
                                          (uint32_t)(GAMEMOVEMENT_DUCK_TIME - TIME_TO_UNDUCK_MSECS + remainingUnduckMilliseconds));
                    }
                }

                // Check to see if we are capable of unducking.
                if (CanUnduck()) {
                    // or unducking
                    if ((player->m_Local.m_bDucking || player->m_Local.m_bDucked)) {
                        int nDuckMilliseconds = MAX(0, GAMEMOVEMENT_DUCK_TIME - (int)player->m_Local.m_nDuckTimeMsecs);

                        // Finish ducking immediately if duck time is over or not on ground
                        if (nDuckMilliseconds > TIME_TO_UNDUCK_MSECS || (bInAir && !bDuckJump)) {
                            FinishUnDuck();
                        } else {
                            // Calc parametric time
                            float flDuckFraction = SimpleSpline(1.0f - FractionUnDucked(nDuckMilliseconds));
                            SetDuckedEyeOffset(flDuckFraction);
                            SetNetworkedValue(player->m_Local.m_bDucking, true);
                        }
                    }
                } else {
                    // Still under something where we can't unduck, so make sure we reset this timer so
                    //  that we'll unduck once we exit the tunnel, etc.
                    if (player->m_Local.m_nDuckTimeMsecs != GAMEMOVEMENT_DUCK_TIME) {
                        SetDuckedEyeOffset(1.0f);
                        SetNetworkedValue(player->m_Local.m_nDuckTimeMsecs, (uint32_t)GAMEMOVEMENT_DUCK_TIME);
                        SetNetworkedValue(player->m_Local.m_bDucked, true);
                        SetNetworkedValue(player->m_Local.m_bDucking, false);
                        SetNetworkedValue(player->m_fFlags, player->m_fFlags | FL_DUCKING);
                    }
                }
            }
        }
    }
    // SDK: resets a view offset that was left lowered without any duck state.
    else {
        if (!(player->GetHealth() <= 0) && !(player->GetObserverMode() != 0 /* OBS_MODE_NONE */) && !(GameEntityFromHandle(player->m_hVehicle) != NULL)) {
            if (player->m_Local.m_nDuckJumpTimeMsecs == 0) {
                float flViewOffsetZ = player->GetViewOffset().z;
                if (fabs(flViewOffsetZ - GetPlayerViewOffset(false).z) > 0.1) {
                    SetDuckedEyeOffset(0.0f);
                }
            }
        }
    }
}
