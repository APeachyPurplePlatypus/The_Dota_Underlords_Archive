// CEntityClass: set-up of a class record when the entity system registers it.
// src: server.dll:0xb336a0, client.dll:0xa60a00 (called by CEntitySystem::RegisterEntityClass, server.dll:0xb2c360)

#include "../../include/source2/entity_common.h"
#include "../../include/source2/entity_class_init.h"

void CEntityClass::InitOnRegister() {
    m_designerName = g_pEntitySystem->AllocPooledString(m_pClassInfo->m_pszDesignerName);
    InheritFlag(FENTCLASS_NON_NETWORKABLE);
    InheritFlag(FENTCLASS_INHERITED_BIT4);
    InheritFlag(FENTCLASS_SUSPEND_OUTSIDE_PVS);
    InheritFlag(FENTCLASS_ANONYMOUS);
}
