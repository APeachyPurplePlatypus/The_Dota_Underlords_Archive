#pragma once
// src: public Source SDK 2013 econ_item_interface.h (attribute iterators, FindAttribute), econ_item_schema.cpp
//      (CEconItemDefinition::IterateAttributes); RTTI .?AVCAttributeIterator_HasAttribute@@ : .?AVIEconItemUntypedAttributeIterator@@ :
//      .?AVIEconItemAttributeIterator@@ (vtable server.dll:0xf98b20).
#include "econ_item_attribute.h"
#include "econ_item_attributes.h"
#include "econ_item_def.h"
#include "econ_item_view_styles.h" // GetItemSchema

// server.dll:0x296fa0 (schema slot 23); expanded in every caller
inline CEconItemAttributeDefinition* CEconItemSchema::GetAttributeDefinition(int iAttribIndex) {
    int iIndex = m_mapAttributes.Find(iAttribIndex);
    if (m_mapAttributes.IsValidIndex(iIndex)) {
        return &m_mapAttributes[iIndex];
    }
    return nullptr;
}

// ---- CSchemaFieldHandle (econ_item_schema.h) ----
template <class T>
inline CSchemaFieldHandle<T>::CSchemaFieldHandle(const char* szName)
    : m_szName(szName), m_pRef(GetTypedRef()), m_unSchemaGeneration(GetItemSchema()->GetResetCount()), m_bOwnsName(false) {}

template <class T>
inline CSchemaFieldHandle<T>::~CSchemaFieldHandle() {
    if (m_bOwnsName) {
        g_pMemAlloc->Free(const_cast<char*>(m_szName));
    }
}

template <class T>
inline CSchemaFieldHandle<T>::operator const T*() const {
    if (!m_szName) {
        return nullptr;
    }
    uint32_t unSchemaGeneration = GetItemSchema()->GetResetCount();
    if (m_unSchemaGeneration != unSchemaGeneration) {
        m_pRef = GetTypedRef();
        m_unSchemaGeneration = unSchemaGeneration;
    }
    return m_pRef;
}

template <>
inline const CEconItemAttributeDefinition* CSchemaFieldHandle<CEconItemAttributeDefinition>::GetTypedRef() const {
    const CEconItemSchema* pSchema = GetItemSchema();
    return pSchema->GetAttributeDefinitionByName(m_szName); // server.dll:0x9bc880
}

// ---- attribute iterators ----
class IEconItemUntypedAttributeIterator : public IEconItemAttributeIterator {
public:
    // slots 1..7 forward to slot 8 (server.dll:0x9da6b0)
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, unsigned int) override { return OnIterateAttributeValueUntyped(pAttrDef); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, float) override { return OnIterateAttributeValueUntyped(pAttrDef); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const uint64_t&) override { return OnIterateAttributeValueUntyped(pAttrDef); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_String&) override { return OnIterateAttributeValueUntyped(pAttrDef); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_ItemDynamicRecipeComponent&) override { return OnIterateAttributeValueUntyped(pAttrDef); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_Socket&) override { return OnIterateAttributeValueUntyped(pAttrDef); }
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const Vector&) override { return OnIterateAttributeValueUntyped(pAttrDef); }

private:
    virtual bool OnIterateAttributeValueUntyped(const CEconItemAttributeDefinition* pAttrDef) = 0;
};

class CAttributeIterator_HasAttribute : public IEconItemUntypedAttributeIterator {
public:
    explicit CAttributeIterator_HasAttribute(const CEconItemAttributeDefinition* pAttrDef) : m_pAttrDef(pAttrDef), m_bFound(false) {}

    bool WasFound() const { return m_bFound; }

private:
    // server.dll:0x9da6c0
    bool OnIterateAttributeValueUntyped(const CEconItemAttributeDefinition* pAttrDef) override {
        if (m_pAttrDef == pAttrDef) {
            m_bFound = true;
        }
        return !m_bFound;
    }

    const CEconItemAttributeDefinition* m_pAttrDef; // +0x08
    bool m_bFound;                                  // +0x10
};

inline void CEconItemDefinition::IterateAttributes(IEconItemAttributeIterator* pIterator) const {
    for (int i = 0; i < m_vecStaticAttributes.Count(); ++i) {
        const CEconItemAttrEntry& staticAttrib = m_vecStaticAttributes[i];
        const CEconItemAttributeDefinition* pAttrDef = GetItemSchema()->GetAttributeDefinition(staticAttrib.m_unDefIndex);
        if (!pAttrDef) {
            continue;
        }
        if (!pAttrDef->m_pAttrType->OnIterateAttributeValue(pIterator, pAttrDef, staticAttrib.m_Value)) {
            return;
        }
    }
}

// public SDK econ_item_interface.h
template <typename TActualTypeInMemory, typename TTreatAsThisType = TActualTypeInMemory>
class CAttributeIterator_GetTypedAttributeValue : public IEconItemAttributeIterator {
public:
    CAttributeIterator_GetTypedAttributeValue(const CEconItemAttributeDefinition* pAttrDef, TTreatAsThisType* outpValue)
        : m_pAttrDef(pAttrDef), m_outpValue(outpValue), m_bFound(false) {}

    using IEconItemAttributeIterator::OnIterateAttributeValue;
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, TActualTypeInMemory value) override {
        if (m_pAttrDef == pAttrDef) {
            m_bFound = true;
            *m_outpValue = value;
        }
        return !m_bFound;
    }

    bool WasFound() const { return m_bFound; }

private:
    const CEconItemAttributeDefinition* m_pAttrDef; // +0x08
    TTreatAsThisType* m_outpValue;                  // +0x10
    bool m_bFound;                                  // +0x18
};

// the string form hands out the text of the message (server.dll:0x9d7930; body where econ_gcmessages.pb.h is included)
template <>
class CAttributeIterator_GetTypedAttributeValue<CAttribute_String, const char*> : public IEconItemAttributeIterator {
public:
    CAttributeIterator_GetTypedAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const char** outpValue)
        : m_pAttrDef(pAttrDef), m_outpValue(outpValue), m_bFound(false) {}

    using IEconItemAttributeIterator::OnIterateAttributeValue;
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_String& value) override;

    bool WasFound() const { return m_bFound; }

private:
    const CEconItemAttributeDefinition* m_pAttrDef; // +0x08
    const char** m_outpValue;                       // +0x10
    bool m_bFound;                                  // +0x18
};

// the socket form clones the socket (server.dll:0x9d4870; body in the unit of that function)
template <>
class CAttributeIterator_GetTypedAttributeValue<CAttribute_Socket, CAttribute_Socket> : public IEconItemAttributeIterator {
public:
    CAttributeIterator_GetTypedAttributeValue(const CEconItemAttributeDefinition* pAttrDef, CAttribute_Socket* outpValue)
        : m_pAttrDef(pAttrDef), m_outpValue(outpValue), m_bFound(false) {}

    using IEconItemAttributeIterator::OnIterateAttributeValue;
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, const CAttribute_Socket& value) override;

    bool WasFound() const { return m_bFound; }

private:
    const CEconItemAttributeDefinition* m_pAttrDef; // +0x08
    CAttribute_Socket* m_outpValue;                 // +0x10
    bool m_bFound;                                  // +0x18
};

template <typename TActualTypeInMemory, typename TAttribInterfaceType, typename TTreatAsThisType>
inline bool FindAttribute_UnsafeBitwiseCast(const TAttribInterfaceType* pSomethingThatHasAnIterateAttributesFunction,
                                            const CEconItemAttributeDefinition* pAttrDef, TTreatAsThisType* out_pValue) {
    if (!pAttrDef) {
        return false;
    }

    CAttributeIterator_GetTypedAttributeValue<TActualTypeInMemory, TTreatAsThisType> it(pAttrDef, out_pValue);
    pSomethingThatHasAnIterateAttributesFunction->IterateAttributes(&it);
    return it.WasFound();
}

template <typename TAttribInterfaceType, typename T>
inline bool FindAttribute(const TAttribInterfaceType* pSomethingThatHasAnIterateAttributesFunction,
                          const CEconItemAttributeDefinition* pAttrDef, T* out_pValue) {
    return FindAttribute_UnsafeBitwiseCast<T>(pSomethingThatHasAnIterateAttributesFunction, pAttrDef, out_pValue);
}

template <typename TAttribInterfaceType>
inline bool FindAttribute(const TAttribInterfaceType* pSomethingThatHasAnIterateAttributesFunction,
                          const CEconItemAttributeDefinition* pAttrDef) {
    if (!pAttrDef) {
        return false;
    }

    CAttributeIterator_HasAttribute it(pAttrDef);
    pSomethingThatHasAnIterateAttributesFunction->IterateAttributes(&it);
    return it.WasFound();
}
