// src: schema CAttributeManager (client.dll.json, sizeof 0x68); Source SDK 2013 game/shared/econ/attribute_manager.cpp
//      CAttributeManager::OnDataChanged (client.dll:0x8dc290, 149 B); callee ClearCache client.dll:0x8dc820;
//      RTTI .?AVIHasAttributes@@ / .?AVC_BaseEntity@@ (dynamic_cast operands).
// Recipe: game area, toolset 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w193_entity_lookup.h"

// Source SDK: `CBaseEntity *GetOuter() { return m_hOuter.Get(); }` (the handle lookup is expanded inline in shipped code)
inline C_BaseEntity* CAttributeManager::GetOuter()
{
    return EntityListInstance(g_pEntityList, m_hOuter);
}

// client.dll:0x8dc290 (149 B)
void CAttributeManager::OnDataChanged(int updateType)
{
    // If our provision parity has changed, the outer needs to reapply its provision and the cache is stale.
    if (m_iReapplyProvisionParity != m_iOldReapplyProvisionParity)
    {
        IHasAttributes* pAttribInterface = dynamic_cast<IHasAttributes*>(GetOuter());
        if (pAttribInterface)
            pAttribInterface->ReapplyProvision();
        ClearCache();
        m_iOldReapplyProvisionParity = m_iReapplyProvisionParity;
    }
}
