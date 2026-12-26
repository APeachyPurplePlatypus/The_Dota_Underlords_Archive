// src: public Source 2 SDK entity2/entityidentity.h CEntityIdentity::ClassMatches, written as functions because
//      CEntityIdentity (tier1_containers.h) is shared by every entity source; vstdlib.dll!V_CompareNameWithWildcards.
// client.dll:0xa6a460 / server.dll:0xb15270 (123 B): the designer name of the entity or of one of its base classes.
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/entity_class_init.h"
#include "source2/tier1_containers.h"

extern "C" __declspec(dllimport) int V_CompareNameWithWildcards(const char* pszPattern, const char* pszName, bool bCaseSensitive); // src: imp:vstdlib.dll

// guess: names of both functions
bool EntityClassNameMatches(const CEntityClass* pClass, const char* szClassOrWildcard); // src: client.dll:0xa5f1d0, server.dll:0xb318c0

bool IdentityOrBaseClassMatches(const CEntityIdentity* pIdentity, const char* szClassOrWildcard) {
    if (V_CompareNameWithWildcards(szClassOrWildcard, pIdentity->GetClassname(), false) == 0)
        return true;
    for (const CEntityClass* pClass = static_cast<const CEntityClass*>(pIdentity->m_pClass); pClass; pClass = pClass->GetBaseClass()) {
        if (EntityClassNameMatches(pClass, szClassOrWildcard))
            return true;
    }
    return false;
}
