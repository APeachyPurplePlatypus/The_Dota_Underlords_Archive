// src: RTTI .?AVCBaseCombatWeapon@@; str "Respawn failed to create %s!\n";
//      public Source SDK game/shared/basecombatweapon_shared.cpp CBaseCombatWeapon::Respawn.
//      Matched via local MSVC permuter / near-miss registry.
// Area game: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/server_entity_effects.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_think.h"

int UTIL_DropToFloor(CBaseEntity* pEntity); // src: server.dll:0x988bd0, public Source SDK util.cpp
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

inline float CurTime() {
    if (!gpGlobals)
        return 0.0f;
    return gpGlobals->GetCurTime();
}
inline const char* EntityClassname(CBaseEntity* pEntity) {
    return pEntity->m_pEntity->m_designerName ? pEntity->m_pEntity->m_designerName : "";
}

// server.dll:0x7c4fe0 (491 B, 5 chunks)
CBaseEntity* CBaseCombatWeapon::Respawn() {
    // make a copy of this weapon that is invisible and inaccessible to players (no touch function).
    CBaseEntity* pOwner = EntitySystemInstance(EntitySystemHandle(m_hOwnerEntity));
    CBaseEntity* pNewWeapon = CBaseEntity::Create(EntityClassname(this), g_pGameRules->VecWeaponRespawnSpot(this), GetLocalAngles(), pOwner);

    if (pNewWeapon) {
        AddEffects(pNewWeapon, EF_NODRAW); // invisible for now
        pNewWeapon->m_pfnTouch = nullptr;  // no touch
        Entity_SetThink(pNewWeapon, static_cast<BASEPTR>(&CBaseCombatWeapon::AttemptToMaterialize), 0.0f, ThinkContextToken(), nullptr);

        UTIL_DropToFloor(this);

        // not a typo! We want to know when the weapon the player just picked up should respawn!
        float flCurTime = CurTime();
        Entity_SetNextThink(pNewWeapon, flCurTime + g_pGameRules->FlWeaponRespawnTime(this), ThinkContextToken());
    } else {
        Warning("Respawn failed to create %s!\n", EntityClassname(this));
    }
    return pNewWeapon;
}
