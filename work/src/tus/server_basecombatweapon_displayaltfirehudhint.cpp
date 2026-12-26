// game/server/basecombatweapon_shared.cpp
// src: RTTI (.?AVCBaseCombatWeapon@@, vtable server.dll:0xefec50 slot 274; .?AV?$CFmtStrN@$0BAA@$0A@@@,
//      vtable server.dll:0xc6a280); str "#valve_hint_alt_%s" @ server.dll:0xefc138;
//      schema CBaseCombatWeapon (m_hOwner +0x7a8, m_iAltFireHudHintCount +0x850,
//      m_bAltFireHudHintDisplayed +0x858, m_flHudHintMinDisplayTime +0x860);
//      public Source SDK 2013 CBaseCombatWeapon::DisplayAltFireHudHint.
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules the gpGlobals load ahead of the m_bAltFireHudHintDisplayed store (server.dll:0x7c8437..0x7c8445).
#define SOURCE2_NO_GLOBAL_DELETE
#include "../server.dll/include/gm1_dac_entity_lookup.h"
#include "source2/tier1/fmtstr.h"

// src: guess - server.dll:0x98a2e0 (Source SDK UTIL_HudHintText; sends HUD hint text to pEntity if non-null)
void UTIL_HudHintText(CBaseEntity* pEntity, const char* pszMessage);

#define MIN_HUDHINT_DISPLAY_TIME 7.0f // src: server.dll:0xfb6364 (Source SDK MIN_HUDHINT_DISPLAY_TIME)

inline const char* EntityClassname(const CEntityInstance* pEnt) {
    const char* psz = pEnt->m_pEntity->m_designerName;
    return psz ? psz : "";
}

inline CBaseEntity* ToBaseCombatCharacter(CBaseEntity* pEntity) {
    if (!pEntity)
        return nullptr;
    return reinterpret_cast<CBaseEntity*>(pEntity->MyCombatCharacterPointer());
}

// server.dll:0x7c8360 (305 B, vtable slot 274)
void CBaseCombatWeapon::DisplayAltFireHudHint() {
    CFmtStr hint;
    hint.sprintf("#valve_hint_alt_%s", EntityClassname(this));
    UTIL_HudHintText(ToBaseCombatCharacter(GameEntityFromHandle(m_hOwner)), hint.Access());
    m_iAltFireHudHintCount++;
    m_bAltFireHudHintDisplayed = true;
    m_flHudHintMinDisplayTime = (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + MIN_HUDHINT_DISPLAY_TIME;
}
