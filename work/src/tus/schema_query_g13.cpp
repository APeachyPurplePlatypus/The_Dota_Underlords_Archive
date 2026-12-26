// src: disasm server.dll:0x446a30 / client.dll:0x3115c0 (113 B x2),
//             server.dll:0x959cd0 / client.dll:0x89b690 (132 B x2),
//             server.dll:0x43cf50 / client.dll:0x30ec50 (149 B x2).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/schema_query_g13.h"

void* SchemaDynamicBinding_ModelState(int nOp, ISchemaBindingDescriptor* pDesc) { // src: server.dll:0x446a30, client.dll:0x3115c0 (113 B)
    if (nOp != 0) {
        if (nOp != 6) {
            return nullptr;
        }
        return pDesc->GetClassBinding();
    }
    ISchemaBindingRegistry* pReg = pDesc->m_pRegistry;
    g_pSchemaType_CModelState = pReg->FindTypeDeclaredClass("CModelState");
    g_pSchemaType_CNetworkedIKContext = pReg->FindTypeDeclaredClass("CNetworkedIKContext");
    return pDesc;
}

void* SchemaDynamicBinding_SoundEnvelope(int nOp, ISchemaBindingDescriptor* pDesc) { // src: server.dll:0x959cd0, client.dll:0x89b690 (132 B)
    if (nOp != 0) {
        if (nOp != 6) {
            return nullptr;
        }
        return pDesc->GetPrimaryBinding();
    }
    ISchemaBindingRegistry* pReg = pDesc->m_pRegistry;
    g_pSchemaType_CSoundEnvelopeA = pReg->FindTypeDeclaredClass("CSoundEnvelope");
    g_pSchemaType_CSoundEnvelopeB = pReg->FindTypeDeclaredClass("CSoundEnvelope");
    g_pSchemaType_CCopyRecipientFilter = pReg->FindTypeDeclaredClass("CCopyRecipientFilter");
    return pDesc;
}

void* SchemaDynamicBinding_GameSceneNode(int nOp, ISchemaBindingDescriptor* pDesc) { // src: server.dll:0x43cf50, client.dll:0x30ec50 (149 B)
    if (nOp != 0) {
        if (nOp != 6) {
            return nullptr;
        }
        return pDesc->GetClassBinding();
    }
    ISchemaBindingRegistry* pReg = pDesc->m_pRegistry;
    void* pEnt = pReg->FindTypeDeclaredClass("CEntityInstance");
    g_pSchemaType_CEntityInstanceBase = pReg->ResolveBaseClassType(pEnt);
    g_pSchemaType_CGameSceneNodeHandle = pReg->FindTypeDeclaredClass("CGameSceneNodeHandle");
    g_pSchemaType_CNetworkOriginCellCoordQuantizedVector = pReg->FindTypeDeclaredClass("CNetworkOriginCellCoordQuantizedVector");
    return pDesc;
}

void* SchemaDynamicBinding_BuiltinPair(int nOp, ISchemaBindingDescriptor* pDesc) { // src: server.dll:0x3dcc00, client.dll:0x29a4d0 (101 B)
    if (nOp != 0) {
        if (nOp != 6) {
            return nullptr;
        }
        return pDesc->GetPrimaryBinding();
    }
    ISchemaBindingRegistry* pReg = pDesc->m_pRegistry;
    g_pSchemaType_BuiltinA = pReg->FindTypeBuiltin();
    g_pSchemaType_BuiltinB = pReg->FindTypeBuiltin();
    return pDesc;
}

void* SchemaDynamicBinding_BaseFlex(int nOp, ISchemaBindingDescriptor* pDesc) { // src: server.dll:0x7b1220 (132 B)
    if (nOp != 0) {
        if (nOp != 6) {
            return nullptr;
        }
        return pDesc->GetSecondaryBinding();
    }
    ISchemaBindingRegistry* pReg = pDesc->m_pRegistry;
    void* pBuiltin = pReg->FindTypeBuiltin();
    g_pSchemaType_FlexBuiltinBase = pReg->ResolveBaseClassType(pBuiltin);
    void* pFlex = pReg->FindTypeDeclaredClass("CBaseFlex");
    g_pSchemaType_CBaseFlexBase = pReg->ResolveBaseClassType(pFlex);
    return pDesc;
}

void* SchemaDynamicBinding_CharPtrVector(int nOp, ISchemaBindingDescriptor* pDesc) { // src: server.dll:0x3dd240, client.dll:0x29ace0 (149 B)
    if (nOp != 0) {
        if (nOp != 6) {
            return nullptr;
        }
        return pDesc->GetPrimaryBinding();
    }
    ISchemaBindingRegistry* pReg = pDesc->m_pRegistry;
    void* pRaw = pReg->FindTypeBuiltinById(2);
    void* pInner = pReg->ResolveBaseClassType(pRaw);
    g_pSchemaType_CharPtrVec = pReg->FindTypeAtomicCollection("CUtlVector", 0x18, 8, 8, pInner, &g_SchemaCollectionMeta_CharPtrVec);
    return pDesc;
}

void* SchemaDynamicBinding_HintMessageVector(int nOp, ISchemaBindingDescriptor* pDesc) { // src: server.dll:0x3dd2e0, client.dll:0x29ad80 (151 B)
    if (nOp != 0) {
        if (nOp != 6) {
            return nullptr;
        }
        return pDesc->GetPrimaryBinding();
    }
    ISchemaBindingRegistry* pReg = pDesc->m_pRegistry;
    void* pRaw = pReg->FindTypeDeclaredClass("CHintMessage");
    void* pInner = pReg->ResolveBaseClassType(pRaw);
    g_pSchemaType_HintMsgPtrVec = pReg->FindTypeAtomicCollection("CUtlVector", 0x18, 8, 8, pInner, &g_SchemaCollectionMeta_HintMsgPtrVec);
    return pDesc;
}

void* SchemaDynamicBinding_Interactions(int nOp, ISchemaBindingDescriptor* pDesc) { // src: server.dll:0x8196c0, client.dll:0x846be0 (236 B)
    if (nOp != 0) {
        if (nOp != 6) {
            return nullptr;
        }
        return pDesc->GetPrimaryBinding();
    }
    ISchemaBindingRegistry* pReg = pDesc->m_pRegistry;
    g_pSchemaType_InteractionsEnum = pReg->FindTypeDeclaredEnum("interactions_t");
    void* pPrev = pReg->FindTypeDeclaredClass("prevent_interaction_t");
    g_pSchemaType_PreventInteractionVec = pReg->FindTypeAtomicCollection("CUtlVector", 0x18, 8, 0x10, pPrev, &g_SchemaCollectionMeta_PreventInteractionVec);
    void* pData = pReg->FindTypeDeclaredClass("interactions_data_t");
    g_pSchemaType_InteractionsDataVec = pReg->FindTypeAtomicCollection("CUtlVector", 0x18, 8, 0x70, pData, &g_SchemaCollectionMeta_InteractionsDataVec);
    return pDesc;
}
