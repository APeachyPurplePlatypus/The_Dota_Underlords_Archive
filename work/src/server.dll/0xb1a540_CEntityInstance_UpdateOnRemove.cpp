// src: RTTI CEntityInstance slot 10, server.dll:0xb1a540 and client.dll:0xa69640.
// src: str "UpdateOnRemove" is the hook dispatched to the entity's script scope.
// The key-value release calls the external sized operator delete (server.dll:0xb7f090).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/entity_common.h"
#include "source2/entity_class_init.h"
#include "source2/entity_script_scope.h"

// src: guess - the identity has already left the name and class lists.
static bool HasEntityFlags(const CEntityIdentity* pIdentity, uint32_t flags)
{
    return (pIdentity->m_flags & flags) != 0;
}

void CEntityInstance::UpdateOnRemove()
{
    g_bUpdateOnRemoveCalled = true;
    if (m_CScriptComponent)
        CScriptComponent_UpdateOnRemove(m_CScriptComponent, this);

    // The shared layout still uses provisional names for the scope (+0x18),
    // the script instance on the identity (+0x28), and the spawn key values (+0x28).
    HSCRIPT hScope = static_cast<HSCRIPT>(m_pEntityComponentList);
    if (hScope)
    {
        HSCRIPT hFunction = g_pScriptVM->LookupFunction("UpdateOnRemove", hScope, true);
        if (hFunction)
        {
            g_pScriptVM->ExecuteFunction(hFunction, nullptr, 0, nullptr, nullptr, true);
            g_pScriptVM->ReleaseFunction(hFunction);
        }
    }

    if (m_pEntity && m_pEntity->m_nReserved28)
    {
        g_EntityScriptScope.UnregisterEntity(this, reinterpret_cast<HSCRIPT>(m_pEntity->m_nReserved28));
        m_pEntity->m_nReserved28 = 0;
    }
    if (m_pEntityComponentList)
    {
        if (g_pScriptVM)
            g_pScriptVM->ReleaseScope(static_cast<HSCRIPT>(m_pEntityComponentList));
        m_pEntityComponentList = nullptr;
    }

    CEntityIdentity* pIdentity = m_pEntity;
    constexpr uint32_t removedFromEntityLists = 0x4000;
    if (!HasEntityFlags(pIdentity, removedFromEntityLists))
    {
        g_pEntitySystem->RemoveEntityName(pIdentity);
        static_cast<CEntityClass*>(m_pEntity->m_pClass)->RemoveEntity(pIdentity);
    }

    CEntityKeyValues* pKeyValues = static_cast<CEntityKeyValues*>(m_pWorldGroup);
    if (pKeyValues)
    {
        pKeyValues->Release();
        m_pWorldGroup = nullptr;
    }
}
