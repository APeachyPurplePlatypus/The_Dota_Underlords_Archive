// src: imp vstdlib.dll!V_CompareNameWithWildcards; CEntityClass::m_designerName (+0x40, entity_class_init.h).
// client.dll:0xa5f1d0 / server.dll:0xb318c0 (47 B): compares the designer name of a class. It lies among the functions of
// CEntityClass, away from its caller in the CEntityIdentity code (client.dll:0xa6a460), hence a source of its own.
// Recipe: game area, 14.29.30148 valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/entity_class_init.h"

extern "C" __declspec(dllimport) int V_CompareNameWithWildcards(const char* pszPattern, const char* pszName, bool bCaseSensitive); // src: imp:vstdlib.dll

// guess: name
bool EntityClassNameMatches(const CEntityClass* pClass, const char* szClassOrWildcard) {
    return V_CompareNameWithWildcards(szClassOrWildcard, pClass->m_designerName.String(), false) == 0;
}
