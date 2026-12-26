// src: str "OnWearablesChanged", "OnWeaponsChanged", "OnAmmoChanged", "C_BaseCombatCharacter"
#include "source2/client_entities.h"
#include "source2/network_field_change_table.h"

// client.dll:0x2fca00 guess: name
void C_BaseCombatCharacter_RegisterFieldChangeCallbacks(int nPhase) {
    if (nPhase == 1) {
        const NetworkFieldChangeCallback_t callbacks[] = {
            NETWORK_FIELD_CHANGE_CALLBACK(C_BaseCombatCharacter, "C_BaseCombatCharacter", OnWearablesChanged, 3, 1),
            NETWORK_FIELD_CHANGE_CALLBACK(C_BaseCombatCharacter, "C_BaseCombatCharacter", OnWeaponsChanged, 3, 1),
            NETWORK_FIELD_CHANGE_CALLBACK(C_BaseCombatCharacter, "C_BaseCombatCharacter", OnAmmoChanged, 2, 1, C_BaseEntity*, int, const int32_t*),
        };
        RegisterNetworkFieldChangeCallbacks(g_pNetworkMessages, callbacks);
    }
}
