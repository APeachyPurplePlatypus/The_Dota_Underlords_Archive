// src: called for every modifier of a unit that may go (server.dll:0x2a7548); Dota CDOTA_Buff::Destroy
// server.dll:0x2a30d0 (281 B): takes a modifier that is marked for deletion out of its manager and deletes it; a manager
// without modifiers leaves the list of managers. guess: function name
#include "../../include/source2/dac_modifier.h"
#include "../../include/source2/server_dac_underlord_thinker.h"

struct ModifierSystem_t { // as in 0x2a5ae0_CDAC_ModifierManager_Dtor.cpp
    uint64_t m_u00[3];
    CUtlVector<CDAC_ModifierManager*> m_vecManagers; // +0x18
};
extern ModifierSystem_t* g_pModifierSystem; // src: server.dll:0x125e608

// server.dll:0x2a30d0
void DestroyModifierMarkedForDeletion(CDAC_Modifier* pModifier) {
    if (!pModifier->m_bMarkedForDeletion)
        return;

    CDAC_ModifierManager* pManager = pModifier->m_pManager;
    pManager->m_modifierlist.FindAndRemove(pModifier);
    pManager->m_nHasTruesightForTeamValid = 0;
    pManager->m_nProvidesFOWPositionForTeamValid = 0;
    if (pManager->m_modifierlist.Count() == 0)
        g_pModifierSystem->m_vecManagers.FindAndRemove(pManager);

    delete pModifier;
}
