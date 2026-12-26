// src: str "Format: ent_find <substring>\n", "Searching for entities with class/target name containing substring: '%s'\n";
//      public Source SDK game/server/baseentity.cpp CON_COMMAND( ent_find )
#include "source2/server_entity_iteration.h"
#include "source2/client_command_args.h"

__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) const char* V_stristr_fast(const char* pStr, const char* pSearch);

// The entity name symbol as a string ("" for a null symbol), like CEntityIdentity::GetClassname.
inline const char* GetEntityName(const CBaseEntity* pEntity) { return pEntity->m_pEntity->m_name ? pEntity->m_pEntity->m_name : ""; }

// server.dll:0x3ae9f0
void CC_Ent_Find(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 2) {
        Msg("Format: ent_find <substring>\n");
        return;
    }

    int iMatches = 0;
    const char* pszSubstring = args[1];
    Msg("Searching for entities with class/target name containing substring: '%s'\n", pszSubstring);

    CBaseEntity* pEntity = nullptr;
    while ((pEntity = NextEnt(pEntity)) != nullptr) {
        const char* pszClassname = pEntity->m_pEntity->GetClassname();
        const char* pszTargetname = GetEntityName(pEntity);

        bool bMatches = false;
        if (pszClassname && pszClassname[0] && V_stristr_fast(pszClassname, pszSubstring))
            bMatches = true;
        if (!bMatches && pszTargetname && pszTargetname[0] && V_stristr_fast(pszTargetname, pszSubstring))
            bMatches = true;

        if (bMatches) {
            iMatches++;
            CEntityIndex nIndex = pEntity->GetEntityIndex();
            Msg("   '%s' : '%s' (entindex %d) \n", pEntity->m_pEntity->GetClassname(), GetEntityName(pEntity), nIndex.Get());
        }
    }
    Msg("Found %d matches.\n", iMatches);
}
