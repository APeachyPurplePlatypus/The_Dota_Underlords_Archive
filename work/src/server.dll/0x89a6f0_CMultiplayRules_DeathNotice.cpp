// src: public Source SDK game/shared/multiplay_gamerules.cpp CMultiplayRules::DeathNotice; RTTI .?AVCMultiplayRules@@ slot 87.
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_combat_weapon.h"
#include "source2/gameeventmanager.h"
#include "source2/interfaces/ivengineserver2.h"

#include <string.h>

inline int GetUserID(CBasePlayer* pPlayer) {
    CEntityIndex nIndex = pPlayer->GetEntityIndex();
    return engine->GetPlayerUserId(nIndex.Get() - 1);
}

inline const char* GetClassname(CBaseEntity* pEntity) { return pEntity->m_pEntity->GetClassname(); }

// server.dll:0x89a6f0 (728 B)
void CMultiplayRules::DeathNotice(CBasePlayer* pVictim, const CTakeDamageInfo& info) {
    // Work out what killed the player, and send a message to all clients about it
    const char* killer_weapon_name = "world"; // by default, the player is killed by the world
    int killer_ID = 0;

    // Find the killer & the scorer
    CBaseEntity* pInflictor = EntityInstanceFromHandle(g_pEntityList, info.m_hInflictor);
    CBaseEntity* pKiller = EntityInstanceFromHandle(g_pEntityList, info.m_hAttacker);
    CBasePlayer* pScorer = GetDeathScorer(pKiller, pInflictor, pVictim);

    // Custom damage type?
    if (info.m_iDamageCustom) {
        killer_weapon_name = GetDamageCustomString(info);
        if (pScorer) {
            killer_ID = GetUserID(pScorer);
        }
    } else {
        // Is the killer a client?
        if (pScorer) {
            killer_ID = GetUserID(pScorer);

            if (pInflictor) {
                if (pInflictor == pScorer) {
                    // If the inflictor is the killer,  then it must be their current weapon doing the damage
                    CBaseCombatWeapon* pWeapon = pScorer->GetActiveWeapon();
                    if (pWeapon) {
                        killer_weapon_name = pWeapon->GetDeathNoticeName();
                    }
                } else {
                    killer_weapon_name = GetClassname(pInflictor); // it's just that easy
                }
            }
        } else {
            killer_weapon_name = GetClassname(pInflictor);
        }

        // strip the NPC_* or weapon_* from the inflictor's classname
        if (strncmp(killer_weapon_name, "weapon_", 7) == 0) {
            killer_weapon_name += 7;
        } else if (strncmp(killer_weapon_name, "NPC_", 8) == 0) {
            killer_weapon_name += 8;
        } else if (strncmp(killer_weapon_name, "func_", 5) == 0) {
            killer_weapon_name += 5;
        }
    }

    IGameEvent* event = g_pGameEventManager->CreateEvent("player_death");
    if (event) {
        event->SetInt("userid", GetUserID(pVictim));
        event->SetInt("attacker", killer_ID);
        event->SetInt("customkill", info.m_iDamageCustom);
        event->SetInt("priority", 7); // HLTV event priority, not transmitted

        g_pGameEventManager->FireEvent(event);
    }
}
