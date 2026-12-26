#pragma once
// The loader of a pointer to a schema class: a new instance, made by the schema class info
// src: str "Failed to allocate an instance of a class", "CDACUnitState" (server.dll:0xc5f80). guess: helper names

#include "interfaces/ischemasystem.h"
#include "kv3_transfer_load.h"
#include "schemalib_p20.h"

// src: public Source 2 SDK schematypes.h (ETypeCategory, EAtomicCategory)
enum ETypeCategory { SCHEMA_TYPE_BUILTIN, SCHEMA_TYPE_PTR, SCHEMA_TYPE_BITFIELD, SCHEMA_TYPE_FIXED_ARRAY, SCHEMA_TYPE_ATOMIC, SCHEMA_TYPE_DECLARED_CLASS };
enum EAtomicCategory { SCHEMA_ATOMIC_INVALID = 5 };

class CSchemaType {
public:
    virtual ETypeCategory GetTypeCategory() const = 0;     // slot 0
    virtual EAtomicCategory GetAtomicCategory() const = 0; // slot 1

    const char* m_pszName;                      // +0x08
    CSchemaSystemTypeScope* m_pTypeScope;       // +0x10
};
class CSchemaType_DeclaredClass : public CSchemaType {
public:
    CSchemaClassInfo* m_pClassInfo; // +0x18
};
static_assert(offsetof(CSchemaType_DeclaredClass, m_pClassInfo) == 0x18, "CSchemaType_DeclaredClass::m_pClassInfo");

template <class T> struct KV3LoadSchemaClass {
    static const char* GetName();
    static CSchemaType* GetSchemaType() {
        if (!s_pSchemaType)
            s_pSchemaType = g_pSchemaSystem->FindTypeScopeForModule(SCHEMA_MODULE_FILE_NAME)->Type_DeclaredClass(GetName());
        return s_pSchemaType;
    }
    static CSchemaType* s_pSchemaType;
};
template <class T> CSchemaType* KV3LoadSchemaClass<T>::s_pSchemaType;

inline CSchemaClassInfo* GetDeclaredClassInfo(CSchemaType* pType) {
    if (pType->GetTypeCategory() == SCHEMA_TYPE_DECLARED_CLASS && pType->GetAtomicCategory() == SCHEMA_ATOMIC_INVALID)
        return static_cast<CSchemaType_DeclaredClass*>(pType)->m_pClassInfo;
    return nullptr;
}

template <class T> struct KV3LoadStructHelper<T*> {
    static void LoadValue(CKV3TransferLoadContext* pContext, T*& out, const KeyValues3* pValue);
};
template <class T> void KV3LoadStructHelper<T*>::LoadValue(CKV3TransferLoadContext* pContext, T*& out, const KeyValues3* pValue) {
    if (pValue->GetType() == KV3_TYPE_NULL) {
        out = nullptr;
        return;
    }
    CSchemaClassInfo* pClassInfo = GetDeclaredClassInfo(KV3LoadSchemaClass<T>::GetSchemaType());
    out = !pClassInfo || pClassInfo->CannotBeAllocated() ? nullptr : static_cast<T*>(pClassInfo->AllocateInstance());
    if (out)
        KV3LoadStructHelper<T>::LoadValue(pContext, *out, pValue);
    else
        pContext->SetError("Failed to allocate an instance of a class");
}
