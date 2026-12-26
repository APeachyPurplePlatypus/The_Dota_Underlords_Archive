#ifndef SOURCE2_FIRE_BULLETS_INFO_H
#define SOURCE2_FIRE_BULLETS_INFO_H
// The argument of FireBullets. Include the entity header of the module first (Vector, CBaseEntity).
#include <stddef.h>

// src: public Source SDK game/shared/shareddefs.h FireBulletsInfo_t
struct FireBulletsInfo_t {
    FireBulletsInfo_t(int nShots, const Vector& vecSrc, const Vector& vecDir, const Vector& vecSpread, float flDistance, int nAmmoType, bool bPrimaryAttack = true) {
        m_iShots = nShots;
        m_vecSrc = vecSrc;
        m_vecDirShooting = vecDir;
        m_vecSpread = vecSpread;
        m_flDistance = flDistance;
        m_iAmmoType = nAmmoType;
        m_iTracerFreq = 4;
        m_flDamage = 0;
        m_flPlayerDamage = 0;
        m_nFlags = 0;
        m_pAttacker = nullptr;
        m_pAdditionalIgnoreEnt = nullptr;
        m_flDamageForceScale = 1.0f;
        m_bPrimaryAttack = bPrimaryAttack;
        m_pUnknown60 = nullptr;
    }

    int m_iShots;                        // +0x00
    Vector m_vecSrc;                     // +0x04
    Vector m_vecDirShooting;             // +0x10
    Vector m_vecSpread;                  // +0x1c
    float m_flDistance;                  // +0x28
    int m_iAmmoType;                     // +0x2c
    int m_iTracerFreq;                   // +0x30
    float m_flDamage;                    // +0x34 float rests on the client alone (client.dll:0x7acd69 clears it together with m_flPlayerDamage); the server code fits int as well
    float m_flPlayerDamage;              // +0x38 float: server.dll:0x96c976 clears it with an immediate
    int m_nFlags;                        // +0x3c
    float m_flDamageForceScale;          // +0x40
    CBaseEntity* m_pAttacker;            // +0x48
    CBaseEntity* m_pAdditionalIgnoreEnt; // +0x50
    bool m_bPrimaryAttack;               // +0x58
    void* m_pUnknown60;                  // +0x60 guess: not in the SDK struct, cleared by the constructor
};
static_assert(offsetof(FireBulletsInfo_t, m_pUnknown60) == 0x60, "FireBulletsInfo_t::m_pUnknown60");

#endif // SOURCE2_FIRE_BULLETS_INFO_H
