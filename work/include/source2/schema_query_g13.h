#pragma once
// src: disasm server.dll:0x446a30 / client.dll:0x3115c0 (113 B x2, CModelState/CNetworkedIKContext),
//             server.dll:0x959cd0 / client.dll:0x89b690 (132 B x2, CSoundEnvelope/CCopyRecipientFilter),
//             server.dll:0x43cf50 / client.dll:0x30ec50 (149 B x2, CEntityInstance/CGameSceneNodeHandle/CNetworkOriginCellCoordQuantizedVector);
//      standalone header (0 frozen dependencies).
// Canonical Source 2 schema dynamic binding query callback header.

#include <stddef.h>
#include <stdint.h>

class ISchemaBindingRegistry {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void* FindTypeBuiltinById(int32_t nBuiltinType) = 0;        // slot 5 (+0x28)
    virtual void* ResolveBaseClassType(void* pDeclaredClass) = 0;       // slot 6 (+0x30)
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void* FindTypeAtomicCollection(const char* pszName, uint16_t nSize, uint8_t nAlign,
                                           uint16_t nElemSize, void* pInnerType,
                                           void* pCollectionMeta) = 0;  // slot 9 (+0x48)
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void* FindTypeDeclaredClass(const char* pszClassName) = 0;  // slot 12 (+0x60)
    virtual void* FindTypeDeclaredEnum(const char* pszEnumName) = 0;    // slot 13 (+0x68)
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void* FindTypeBuiltin() = 0;                                // slot 16 (+0x80)
};

class ISchemaBindingDescriptor {
public:
    virtual void* GetPrimaryBinding() = 0;   // slot 0 (+0x00)
    virtual void* GetSecondaryBinding() = 0; // slot 1 (+0x08)
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void* GetClassBinding() = 0; // slot 23 (+0xb8)

    void* m_pMeta08;
    void* m_pMeta10;
    void* m_pMeta18;
    void* m_pMeta20;
    void* m_pMeta28;
    void* m_pMeta30;
    void* m_pMeta38;
    void* m_pMeta40;
    void* m_pMeta48;
    ISchemaBindingRegistry* m_pRegistry; // +0x50
};
static_assert(offsetof(ISchemaBindingDescriptor, m_pRegistry) == 0x50, "ISchemaBindingDescriptor::m_pRegistry");

extern void* g_pSchemaType_CModelState;
extern void* g_pSchemaType_CNetworkedIKContext;
extern void* g_pSchemaType_CSoundEnvelopeA;
extern void* g_pSchemaType_CSoundEnvelopeB;
extern void* g_pSchemaType_CCopyRecipientFilter;
extern void* g_pSchemaType_CEntityInstanceBase;
extern void* g_pSchemaType_CGameSceneNodeHandle;
extern void* g_pSchemaType_CNetworkOriginCellCoordQuantizedVector;
extern void* g_pSchemaType_BuiltinA;
extern void* g_pSchemaType_BuiltinB;
extern void* g_pSchemaType_FlexBuiltinBase;
extern void* g_pSchemaType_CBaseFlexBase;
extern void* g_SchemaCollectionMeta_CharPtrVec;
extern void* g_pSchemaType_CharPtrVec;
extern void* g_SchemaCollectionMeta_HintMsgPtrVec;
extern void* g_pSchemaType_HintMsgPtrVec;
extern void* g_pSchemaType_InteractionsEnum;
extern void* g_SchemaCollectionMeta_PreventInteractionVec;
extern void* g_pSchemaType_PreventInteractionVec;
extern void* g_SchemaCollectionMeta_InteractionsDataVec;
extern void* g_pSchemaType_InteractionsDataVec;

void* SchemaDynamicBinding_ModelState(int nOp, ISchemaBindingDescriptor* pDesc);
void* SchemaDynamicBinding_SoundEnvelope(int nOp, ISchemaBindingDescriptor* pDesc);
void* SchemaDynamicBinding_GameSceneNode(int nOp, ISchemaBindingDescriptor* pDesc);
void* SchemaDynamicBinding_BuiltinPair(int nOp, ISchemaBindingDescriptor* pDesc);
void* SchemaDynamicBinding_BaseFlex(int nOp, ISchemaBindingDescriptor* pDesc);
void* SchemaDynamicBinding_CharPtrVector(int nOp, ISchemaBindingDescriptor* pDesc);
void* SchemaDynamicBinding_HintMessageVector(int nOp, ISchemaBindingDescriptor* pDesc);
void* SchemaDynamicBinding_Interactions(int nOp, ISchemaBindingDescriptor* pDesc);
