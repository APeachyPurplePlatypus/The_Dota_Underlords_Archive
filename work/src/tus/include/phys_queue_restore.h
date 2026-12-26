#pragma once
// src: public SDK physics_saverestore.cpp; both modules compile this text.
#include "source2/server_physobj_saverestore_ops.h"
#include "source2/entity_handle_parts.h"
#include "utlrbtree_insert_body.h"

// Not a member of the group, therefore only declared (COMMON.md, link-time groups, rule 2): server.dll:0x8cb0b0, client.dll:0x883c90.
template <>
int CUtlVector<CPhysSaveRestoreBlockHandler::QueuedItem_t>::AddToTail();

inline int CPhysSaveRestoreBlockHandler::CEntityRestoreSet::Add(CSharedBaseEntity* pOwner, const typedescription_t* pTypedesc,
                                                                void** ppPhysObj, int type) {
    int i = AddToTail();
    QueuedItem_t& item = Element(i);
    item.ppPhysObj = ppPhysObj;
    SetHandlePartsFromEntity(item.header.hEntity, pOwner);
    item.header.type = type;
    item.header.nObjects = pTypedesc->fieldSize;
    CUtlSymbolLarge iszFieldName = g_pEntitySystem->AllocPooledString(pTypedesc->fieldName);
    item.header.fieldName = iszFieldName;
    memset(ppPhysObj, 0, pTypedesc->fieldSize * sizeof(void*));
    return i;
}

void CPhysSaveRestoreBlockHandler::QueueRestore(CSharedBaseEntity* pOwner, const typedescription_t* pTypedesc, void** ppPhysObj, int type) {
    CEntityRestoreSet* pEntitySet;
    unsigned short iEntitySet = m_QueuedRestores.FindKey(pOwner);
    if (iEntitySet == m_QueuedRestores.InvalidIndex()) {
        pEntitySet = new CEntityRestoreSet;
        m_QueuedRestores.Insert(pOwner, pEntitySet);
    } else {
        pEntitySet = m_QueuedRestores[iEntitySet];
    }
    pEntitySet->Add(pOwner, pTypedesc, ppPhysObj, type);
}
