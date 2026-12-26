#pragma once
// The destructor of the entity spawner. src: RTTI (the 29 shipped CEntitySpawnerBase<T>::~CEntitySpawnerBase, client.dll [15] +
//      server.dll [14]); str "kv 0x%p Release refcount == %d\n"; disasm server.dll:0x3a2e60..0x3a2f4b (235 B).
// Included by the source that records the instances; everybody else sees the declaration only.

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE // the shipped code calls the sized operator delete out of line
#endif
#include "source2/entity_spawner.h"

template <typename T>
CEntitySpawnerBase<T>::~CEntitySpawnerBase()
{
    CEntitySpawnScope* pOld = g_pCurrentSpawnScope;
    g_pCurrentSpawnScope = m_pPrevScope;
    CEntitySystem* pEntitySystem = g_pEntitySystem;
    CEntitySpawnScope* pDefaultScope = &pEntitySystem->m_DefaultScope;
    if (pOld == pDefaultScope) {
        if (--pEntitySystem->m_nDefaultScopeRefCount == 0) {
            pDefaultScope->Flush();
        }
    }
    if (m_pEntityKeyValues) {
        m_ArenaScope.Clear();
        m_pEntityKeyValues->Release();
    }
}
