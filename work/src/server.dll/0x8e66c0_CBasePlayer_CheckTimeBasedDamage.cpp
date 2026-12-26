// CBasePlayer::CheckTimeBasedDamage (server.dll:0x8e66c0): poison, radiation, drowning recovery and the like.
// src: public Source SDK player.cpp, shareddefs.h
#include "source2/server_curtime.h"
#include "source2/tier0/basetypes.h"

#define DMG_GENERIC 0
#define DMG_PARALYZE (1 << 15)

#define PARALYZE_DURATION 2
#define NERVEGAS_DURATION 2
#define RADIATION_DURATION 2
#define ACID_DURATION 2
#define SLOWBURN_DURATION 2
#define SLOWFREEZE_DURATION 2

enum {
    itbd_Paralyze = 0,
    itbd_NerveGas,
    itbd_PoisonRecover,
    itbd_Radiation,
    itbd_DrownRecover,
    itbd_Acid,
    itbd_SlowBurn,
    itbd_SlowFreeze,
    CDMG_TIMEBASED
};

// server.dll:0x8e66c0 (560 B); 4 of 8 references proven, the others masked
void CBasePlayer::CheckTimeBasedDamage() {
    if (!g_pGameRules->Damage_IsTimeBased(m_bitsDamageType))
        return;

    // only check for time based damage approx. every 2 seconds
    if (fabsf(CurTime() - m_tbdPrev) < 2.0f)
        return;

    m_tbdPrev = CurTime();

    unsigned char bDuration = 0;
    for (int i = 0; i < CDMG_TIMEBASED; i++) {
        int iDamage = DMG_PARALYZE << i;
        if (!g_pGameRules->Damage_IsTimeBased(iDamage))
            continue;

        if (m_bitsDamageType & iDamage) {
            switch (i) {
            case itbd_Paralyze:
                bDuration = PARALYZE_DURATION;
                break;
            case itbd_NerveGas:
                bDuration = NERVEGAS_DURATION;
                break;
            case itbd_Radiation:
                bDuration = RADIATION_DURATION;
                break;
            case itbd_DrownRecover:
                // restores health after the player has been drowning and finally takes a breath
                if (m_idrowndmg > m_idrownrestored) {
                    int idif = Min(m_idrowndmg - m_idrownrestored, 10);
                    TakeHealth(idif, DMG_GENERIC);
                    m_idrownrestored += idif;
                }
                bDuration = 4;
                break;
            case itbd_PoisonRecover:
                if (m_nPoisonDmg > m_nPoisonRestored) {
                    int nDif = Min(m_nPoisonDmg - m_nPoisonRestored, 10);
                    TakeHealth(nDif, DMG_GENERIC);
                    m_nPoisonRestored += nDif;
                }
                bDuration = 9;
                break;
            case itbd_Acid:
                bDuration = ACID_DURATION;
                break;
            case itbd_SlowBurn:
                bDuration = SLOWBURN_DURATION;
                break;
            case itbd_SlowFreeze:
                bDuration = SLOWFREEZE_DURATION;
                break;
            default:
                bDuration = 0;
            }

            if (m_rgbTimeBasedDamage[i]) {
                // decrement damage duration, detect when done
                if (!m_rgbTimeBasedDamage[i] || --m_rgbTimeBasedDamage[i] == 0) {
                    m_rgbTimeBasedDamage[i] = 0;
                    m_bitsDamageType &= ~(DMG_PARALYZE << i);
                }
            } else {
                // first time taking this damage type
                m_rgbTimeBasedDamage[i] = bDuration;
            }
        }
    }
}
