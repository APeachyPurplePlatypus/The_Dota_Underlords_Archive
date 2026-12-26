// src: str "CStripWeapons" input table ("InputStripWeapons" / "InputStripWeaponsAndSuit" / "InputStripActiveWeapon");
//      public Source SDK game/server/player.cpp CStripWeapons.
#include "source2/entity_io.h"
#include "source2/variant.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_local_player.h"
#include "source2/server_model_point_entity.h"

// src: server.dll:0x7bd6d0 (looks the weapon up in m_hMyWeapons and takes it out); guess: name, after CBaseCombatCharacter::Weapon_Detach
void CombatCharacterDetachWeapon(CBaseCombatCharacter* pCharacter, CBaseCombatWeapon* pWeapon);

class CStripWeapons : public CPointEntity {
public:
    void InputStripWeapons(inputdata_t& inputdata);       // server.dll:0x8f0e40
    void InputStripWeaponsAndSuit(inputdata_t& inputdata); // server.dll:0x8f0ef0

    void InputStripActiveWeapon(inputdata_t& inputdata);   // server.dll:0x8f0fa0

private:
    void StripWeapons(inputdata_t& inputdata, bool bStripSuit);
};

// The activator when it is a player, else the player of a single-player game. guess: name
inline CBasePlayer* PlayerToStrip(const inputdata_t& inputdata) {
    CBasePlayer* pPlayer = nullptr;
    if (inputdata.pActivator && static_cast<CBaseEntity*>(inputdata.pActivator)->IsPlayer())
        pPlayer = static_cast<CBasePlayer*>(inputdata.pActivator);
    else if (!g_pGameRules->IsDeathmatch())
        pPlayer = UTIL_GetLocalPlayer();
    return pPlayer;
}

inline void CStripWeapons::StripWeapons(inputdata_t& inputdata, bool bStripSuit) {
    CBasePlayer* pPlayer = PlayerToStrip(inputdata);
    if (pPlayer)
        pPlayer->RemoveAllItems(bStripSuit);
}

// server.dll:0x8f0e40 (165 B)
void CStripWeapons::InputStripWeapons(inputdata_t& inputdata) {
    StripWeapons(inputdata, false);
}

// server.dll:0x8f0ef0 (165 B)
void CStripWeapons::InputStripWeaponsAndSuit(inputdata_t& inputdata) {
    StripWeapons(inputdata, true);
}

// server.dll:0x8f0fa0 (295 B)
void CStripWeapons::InputStripActiveWeapon(inputdata_t& inputdata) {
    CBasePlayer* pPlayer = PlayerToStrip(inputdata);
    if (!pPlayer)
        return;
    CBaseCombatWeapon* pWeapon = static_cast<CBaseCombatWeapon*>(EntitySystemInstance(EntitySystemHandle(pPlayer->m_hActiveWeapon)));
    if (!pWeapon)
        return;
    CombatCharacterDetachWeapon(pPlayer, pWeapon);
    FUN_00b2b7e0(g_pGameEntitySystem, pWeapon);
}
