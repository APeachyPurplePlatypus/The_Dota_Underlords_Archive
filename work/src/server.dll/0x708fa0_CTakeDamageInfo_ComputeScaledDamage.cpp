// src: public Source SDK game/server/props.cpp GetBreakableDamage.
#include "source2/server_breakable.h"
#include "source2/takedamageinfo.h"

extern ConVar func_breakdmg_bullet;    // src: server.dll:0x127c4a0 (its value is read through 0x127c4d8)
extern ConVar func_breakdmg_club;      // src: server.dll:0x127c530
extern ConVar func_breakdmg_explosive; // src: server.dll:0x127c5c0

// server.dll:0x708fa0 (296 B)
// Purpose: Returns the amount of damage the breakable takes from an info
float GetBreakableDamage(const CTakeDamageInfo& inputInfo, IBreakableWithPropData* pProp) {
    float flDamage = inputInfo.m_flDamage;
    int iDmgType = inputInfo.m_bitsDamageType;

    // Bullet damage?
    if (iDmgType & DMG_BULLET) {
        // Buckshot does double damage to breakables
        if (iDmgType & DMG_BUCKSHOT) {
            if (pProp)
                flDamage *= pProp->GetDmgModBullet() * 2;
            else
                flDamage *= func_breakdmg_bullet.GetFloat() * 2;
        } else {
            if (pProp)
                flDamage *= pProp->GetDmgModBullet();
            else
                flDamage *= func_breakdmg_bullet.GetFloat();
        }
    }

    // Club damage?
    if (iDmgType & DMG_CLUB) {
        if (pProp)
            flDamage *= pProp->GetDmgModClub();
        else
            flDamage *= func_breakdmg_club.GetFloat();
    }

    // Explosive damage?
    if (iDmgType & DMG_BLAST) {
        if (pProp)
            flDamage *= pProp->GetDmgModExplosive();
        else
            flDamage *= func_breakdmg_explosive.GetFloat();
    }

    if (iDmgType & DMG_BURN) {
        if (pProp)
            flDamage *= pProp->GetDmgModFire();
    }

    if ((iDmgType & DMG_SLASH) && (iDmgType & DMG_CRUSH)) {
        // Cut by a Ravenholm propeller trap
        flDamage *= 10.0f;
    }

    // Poison & other timebased damage types do no damage
    if (g_pGameRules->Damage_IsTimeBased(iDmgType))
        flDamage = 0;

    return flDamage;
}
