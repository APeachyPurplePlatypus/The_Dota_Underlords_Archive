// server.dll:0x3a4240, client.dll:0x25a460 (342 B): the invoker of the inputs that come from a data description
// src: str "!! ERROR: bad input/output link:\n!! %s(%s,%s) doesn't match type from %s(%s)\n"; the conversion and its text are those of
//      CBaseEntity::AcceptInput in the public Source SDK 2013 (baseentity.cpp). server.dll:0x3a4520 builds an input table
//      from a data description and enters this function for each handler (0x3a43a0 for a key field that is an input).
//      guess: names of the function and of the handler record
#include "source2/entity_class_inputs.h"
#include "source2/server_entities.h"
#include "source2/variant.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // tier0
const char* EntityIdentityGetDebugName(CEntityIdentity* pIdentity); // src: server.dll:0xb155d0

// SDK names of these members of variant_t: Set and Convert; free functions here because variant.h does not declare them
void VariantSet(CVariant* pVariant, fieldtype_t nType, const void* pData); // src: server.dll:0x3c2350
bool VariantConvert(CVariant* pVariant, fieldtype_t nNewType);             // src: server.dll:0x3c2a20

// What a data description says about an input: the sixth argument of the invoker, kept in the table entry (server.dll:0x3a4657)
struct EntityInputHandler_t {
    void* m_pfnInput;         // +0x00 the same function as in the delegate
    fieldtype_t m_nFieldType; // +0x08
};

typedef void (utldelegate::GenericClass::*InputFunc_t)(inputdata_t&);

// SDK names GetClassname and GetDebugName of the entity; free functions here because CEntityInstance does not declare them
static const char* GetClassname(const CEntityInstance* pEntity) { return pEntity->m_pEntity->GetClassname(); }
static const char* GetDebugName(const CEntityInstance* pEntity) { return EntityIdentityGetDebugName(pEntity->m_pEntity); }

static fieldtype_t FieldType(const CVariant& value) { return static_cast<fieldtype_t>(value.m_type); } // SDK name (variant_t::FieldType)

void CallEntityInput(const CUtlAbstractDelegate* pDelegate, CEntityInstance* pActivator, void* pContext, CEntityInstance* pEntity,
                     int nOutputID, void* pDescription, const CVariant* pValue) {
    CEntityInstance* pCaller = static_cast<CEntityInstance*>(pContext);
    inputdata_t inputdata;
    inputdata.pActivator = pActivator;
    inputdata.pCaller = pCaller;
    pValue->FUN_000a3130(&inputdata.value);
    inputdata.nOutputID = nOutputID;

    fieldtype_t nFrom = FieldType(*pValue);
    fieldtype_t nTo = static_cast<const EntityInputHandler_t*>(pDescription)->m_nFieldType;
    if (nFrom != nTo) {
        if (nFrom == FIELD_VOID) {
            if (nTo != FIELD_STRING) {
                int nZero = 0;
                VariantSet(&inputdata.value, nTo, &nZero);
            }
        } else if (!VariantConvert(&inputdata.value, nTo)) {
            Warning("!! ERROR: bad input/output link:\n!! %s(%s,%s) doesn't match type from %s(%s)\n",
                    GetClassname(pEntity), GetDebugName(pEntity), "",
                    pCaller ? GetClassname(pCaller) : "<null>",
                    pCaller ? GetDebugName(pCaller) : "<null>");
            return;
        }
    }
    utldelegate::ClosurePtr<InputFunc_t> handler;
    handler.SetMementoFrom(*pDelegate);
    (handler.GetClosureThis()->*(handler.GetClosureMemPtr()))(inputdata);
}
