// src: public Source SDK game/server/baseentity.cpp GetNextCommandEntity; called by the entity commands ("script_reload_entity_code" 0x40e580)
#include <stdlib.h>
#include "source2/server_entity_index_lookup.h"
#include "source2/entity_index_in_use.h"
#include "source2/entity_identity_match.h"

// guess: name. True when the whole string is digits.
inline bool IsNumber(const char* psz) {
    for (; *psz; ++psz) {
        if (*psz < '0' || *psz > '9')
            return false;
    }
    return true;
}

// src: public Source SDK util.h UTIL_EntityByIndex
inline CBaseEntity* UTIL_EntityByIndex(CEntityIndex nIndex) {
    return EntityInUseByIndex(&g_pGameEntitySystem->m_EntityList, nIndex);
}

// server.dll:0x790ad0 (reads g_pGameEntitySystem 0x12538a0, not the copy 0x12b3880 the commands use)
CBaseEntity* GetNextCommandEntity(CBaseEntity* pPlayer, const char* name, CBaseEntity* ent) {
    // If no name was given use the picked entity
    if (!name || !name[0]) {
        if (ent)
            return nullptr;
        CBasePlayer* pBasePlayer = dynamic_cast<CBasePlayer*>(pPlayer);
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
            return static_cast<CBaseEntity*>(it.Get());
    }
    return nullptr;
}
