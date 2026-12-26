// src: server.dll:0xb276c0, client.dll:0xa551a0; called by the entity creation server.dll:0xb218b0 on the class of the new
//      entity (which stores the class in CEntityIdentity::m_pClass, 0xb21a56); flag and member per the public Source 2 SDK
#include "source2/entity_class_init.h"

// server.dll:0xb276c0
CEntityHandle CEntityClass::GetRequiredEHandle() const {
    if (m_nFlags & FENTCLASS_FORCE_EHANDLE)
        return m_requiredEHandle;
    if (m_pBaseClassInfo)
        return m_pBaseClassInfo->m_pEntityClass->GetRequiredEHandle();
    return CEntityHandle();
}
