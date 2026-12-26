// src: public Source SDK game/server/basecombatcharacter.cpp CBaseCombatCharacter::Event_Gibbed.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_attributes.h"
#include "source2/server_entity_effects.h"
#include "source2/networkvar.h"
#include "include/networkvar_plain_member.h"
#include "source2/server_convar_ref.h"

NETWORK_VAR_CHANGER(CBaseEntity, m_takedamage)
NETWORK_VAR_CHANGER(CBaseEntity, m_lifeState)

enum { DAMAGE_NO = 0 };
enum { LIFE_DEAD = 2 };

// server.dll:0x7bc630 (630 B)
bool CBaseCombatCharacter::Event_Gibbed(const CTakeDamageInfo& info) {
    bool fade = false;

    if (HasHumanGibs()) {
        ConVarRef violence_hgibs("violence_hgibs");
        if (violence_hgibs.IsValid() && violence_hgibs.GetInt() == 0)
            fade = true;
    } else if (HasAlienGibs()) {
        ConVarRef violence_agibs("violence_agibs");
        if (violence_agibs.IsValid() && violence_agibs.GetInt() == 0)
            fade = true;
    }

    SetNetworkVar<CBaseEntity_NetworkVar_m_takedamage>(m_takedamage, static_cast<uint8_t>(DAMAGE_NO));
    SetEntityAttribute(m_pEntity, g_takeDamageAttribute, DAMAGE_NO);
    CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    SetNetworkVar<CBaseEntity_NetworkVar_m_lifeState>(m_lifeState, static_cast<uint8_t>(LIFE_DEAD));

    if (fade) {
        CorpseFade();
        return false;
    }
    AddEffects(this, EF_NODRAW);
    return CorpseGib(info);
}
