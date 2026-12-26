// src: RTTI .?AVCDCGGameMovement@@ slot 59 = CGameMovement::CheckParameters (server.dll:0x852120, 687 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp.
#include <math.h>
#include "include/gamemovement_netvars.h"
#include "../../include/source2/surface_game_props.h"

#define FL_ONTRAIN (1 << 3) // public SDK const.h
#define FL_FROZEN (1 << 5)

// src: work/schemas/server.dll.json enum MoveType_t
enum {
    MOVETYPE_ISOMETRIC = 1,
    MOVETYPE_NOCLIP = 8,
    MOVETYPE_OBSERVER = 10,
};
enum { PITCH = 0, YAW, ROLL }; // public SDK mathlib.h

// public SDK mathlib/vector.h QAngle::operator+
static inline QAngle operator+(const QAngle& a, const QAngle& b)
{
    QAngle res;
    res.x = a.x + b.x;
    res.y = a.y + b.y;
    res.z = a.z + b.z;
    return res;
}

extern ConVar sv_rollangle; // src: server.dll object 0x12867a0 (parent pointer read at 0x8522ff)
extern ConVar sv_rollspeed; // src: server.dll object 0x1286710 (parent pointer read at 0x8522e4)

#define VEC_DEAD_VIEWHEIGHT (GetViewVectors()->m_vDeadViewHeight)

void CGameMovement::CheckParameters()
{
    QAngle v_angle;

    if (player->m_MoveType != MOVETYPE_ISOMETRIC && player->m_MoveType != MOVETYPE_NOCLIP && player->m_MoveType != MOVETYPE_OBSERVER) {
        float spd;
        float maxspeed;

        spd = (mv->m_flForwardMove * mv->m_flForwardMove) + (mv->m_flSideMove * mv->m_flSideMove) + (mv->m_flUpMove * mv->m_flUpMove);

        maxspeed = mv->m_flClientMaxSpeed;
        if (maxspeed != 0.0) {
            mv->m_flMaxSpeed = MIN(maxspeed, mv->m_flMaxSpeed);
        }

        // Slow down by the speed factor
        float flSpeedFactor = 1.0f;
        if (player->m_pSurfaceData) {
            flSpeedFactor = GetSurfaceGameProps(player->m_pSurfaceData).maxSpeedFactor;
        }

        // If we have a constraint, slow down because of that too.
        float flConstraintSpeedFactor = ComputeConstraintSpeedFactor();
        if (flConstraintSpeedFactor < flSpeedFactor)
            flSpeedFactor = flConstraintSpeedFactor;

        mv->m_flMaxSpeed *= flSpeedFactor;

        // Same thing but only do the sqrt if we have to.
        if ((spd != 0.0) && (spd > mv->m_flMaxSpeed * mv->m_flMaxSpeed)) {
            float fRatio = mv->m_flMaxSpeed / sqrtf(spd);
            mv->m_flForwardMove *= fRatio;
            mv->m_flSideMove *= fRatio;
            mv->m_flUpMove *= fRatio;
        }
    }

    if (player->m_fFlags & (FL_FROZEN | FL_ONTRAIN) || player->m_iHealth <= 0) {
        mv->m_flForwardMove = 0;
        mv->m_flSideMove = 0;
        mv->m_flUpMove = 0;
    }

    DecayPunchAngle();

    // Take angles from command.
    if (!(player->m_iHealth <= 0)) {
        v_angle = mv->m_vecAngles;
        v_angle = v_angle + player->m_Local.m_vecPunchAngle;

        // Now adjust roll angle
        if (player->m_MoveType != MOVETYPE_ISOMETRIC && player->m_MoveType != MOVETYPE_NOCLIP) {
            mv->m_vecAngles[ROLL] = CalcRoll(v_angle, mv->m_vecVelocity, sv_rollangle.GetFloat(), sv_rollspeed.GetFloat());
        } else {
            mv->m_vecAngles[ROLL] = 0.0; // v_angle[ ROLL ];
        }
        mv->m_vecAngles[PITCH] = v_angle[PITCH];
        mv->m_vecAngles[YAW] = v_angle[YAW];
    } else {
        mv->m_vecAngles = mv->m_vecOldAngles;
    }

    // Set dead player view_offset
    if (player->m_iHealth <= 0) {
        player->SetViewOffset(VEC_DEAD_VIEWHEIGHT);
    }

    // Adjust client view angles to match values used on server.
    if (mv->m_vecAngles[YAW] > 180.0f) {
        mv->m_vecAngles[YAW] -= 360.0f;
    }
}
