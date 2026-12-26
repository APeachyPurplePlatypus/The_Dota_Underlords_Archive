// src: public Source SDK game/server/baseentity.cpp GetNextCommandEntity; called by the client entity commands ("cl_ent_script_dump"
//      0x263340, "cl_ent_call" 0x263070, ...)
#include <stdlib.h>
#include "source2/client_entity_index_lookup.h"
#include "source2/entity_identity_match.h"

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040

// guess: name. True when the whole string is digits.
inline bool IsNumber(const char* psz) {
    for (; *psz; ++psz) {
        if (*psz < '0' || *psz > '9')
            return false;
    }
    return true;
}

// src: public Source SDK util.h UTIL_EntityByIndex
inline C_BaseEntity* UTIL_EntityByIndex(CEntityIndex nIndex) {
    return reinterpret_cast<C_BaseEntity*>(EntityInUseByIndex(&g_pGameEntitySystem->m_EntityList, nIndex));
}

// client.dll:0x79ebb0
C_BaseEntity* GetNextCommandEntity(C_BaseEntity* pPlayer, const char* name, C_BaseEntity* ent) {
    // If no name was given use the picked entity
    if (!name || !name[0]) {
        if (ent)
            return nullptr;
        C_BasePlayer* pBasePlayer = dynamic_cast<C_BasePlayer*>(pPlayer);
        if (!pBasePlayer)
            return nullptr;
        return pBasePlayer->FindPickerEntity();
    }

    if (IsNumber(name)) {
        int index = atoi(name);
        if (index) {
            if (ent)
                return nullptr;
            return UTIL_EntityByIndex(index);
        }
    }

    // Loop through all entities matching, starting from the specified previous
    CActiveEntityIterator it;
    if (!ent)
        it.First(&g_pGameEntitySystem->m_EntityList);
    else
        it.StartAfter(ent);
    for (; it; it.Next()) {
        if (IdentityNameMatches(it.Get()->m_pEntity, name) || IdentityClassMatches(it.Get()->m_pEntity, name))
            return static_cast<C_BaseEntity*>(it.Get());
    }
    return nullptr;
}
