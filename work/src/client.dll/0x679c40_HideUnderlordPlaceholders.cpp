// src: str "underlord_home", "underlord_away" (entity names in the board maps). guess: names
#include "source2/client_entities.h"
#include "source2/entity_kv_ops_p27.h"

C_BaseEntity* FindNextMatchingEntity(CEntityTargetMatcher* pMatcher); // src: client.dll:0xa58130 (server.dll:0xb2a500); guess: name

const uint32_t EF_NODRAW = 0x20; // public SDK const.h

static inline C_BaseEntity* FindEntityByName(const char* pszName) {
    CEntityTargetMatcher matcher(nullptr, pszName, nullptr, nullptr, nullptr, nullptr, 0);
    return FindNextMatchingEntity(&matcher);
}

// client.dll:0x679c40
void HideUnderlordPlaceholders() {
    if (C_BaseEntity* pHome = FindEntityByName("underlord_home"))
        pHome->AddEffects(EF_NODRAW);
    if (C_BaseEntity* pAway = FindEntityByName("underlord_away"))
        pAway->AddEffects(EF_NODRAW);
}
