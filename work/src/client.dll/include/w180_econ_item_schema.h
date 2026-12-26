#pragma once
// src: RTTI .?AVIEconItemSchema@@ / .?AVCEconItemSchema@@ / .?AVCDACItemSchema@@ (vtables client.dll 0xe42940, 0xe409b0)
// src: RTTI .?AVIEconItemSystem@@ / .?AVCEconItemSystem@@ / .?AVCDACItemSystem@@ (vtables client.dll 0xeaa128, 0xeaa0b8)
// src: str "No default item definition set up for item schema (m_pDefaultItemDefinition == NULL).\n" (client.dll 0xeb4090)
//
// Econ item schema / item system declarations used by callers of the item-system accessor
// (client.dll 0x918b80 / server.dll twin). Only the leading members of CEconItemSchema are
// declared (up to m_unResetCount at +0x7c); the remaining members are not reconstructed and no
// code in the TUs that include this header touches them. Layout evidence:
//   CEconItemSchema::CEconItemSchema   client.dll 0x905f20 (member initialisation order and values)
//   CEconItemSchema::Reset             client.dll 0x9079b0 (++m_unResetCount, attribute type vector purge)
//   CEconItemSchema::BInitAttributeTypes client.dll 0x909ce0 ("uint32", "float", "string", ... registrations)
//   GetResetCount accessor             client.dll 0x666bd0 (mov eax,[rcx+0x7c])
//   GetItemDefinition                  client.dll 0x914ca0 (m_mapItems Find / IsValidIndex / default def)
// Names follow the public Source SDK econ code where the role is the same (m_mapItems,
// m_unResetCount, m_vecAttributeTypes, CSchemaFieldHandle, FindAttribute, ItemSystem); every name
// that is not backed by a string or RTTI carries a "guess:" note.

#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "../../../include/source2/tier0_memalloc.h"
#include "../../../include/source2/tier1/utlvector.h"

class CEconItemDefinition;
class CEconItemAttributeDefinition;
class ISchemaAttributeType;
class CUtlString;

// ---------------------------------------------------------------------------------------------
// tier1 containers that the schema embeds (layout only; the schema code that walks them lives
// out of line in the econ TUs).
// ---------------------------------------------------------------------------------------------

// Variable-size bit vector with an int bit count (CLargeVarBitVec). Constructor clears the
// int storage (memset(m_pInt, 0, m_numInts * 4)), as seen inlined in 0x905f20.
class CLargeVarBitVec {
public:
    CLargeVarBitVec() : m_numBits(0), m_numInts(0), m_pInt(nullptr), m_iBitStringStorage(0) {
        ClearAll();
    }
    void ClearAll() { memset(m_pInt, 0, static_cast<size_t>(m_numInts) * sizeof(uint32_t)); }

private:
    int m_numBits;                 // +0x00
    int m_numInts;                 // +0x04
    uint32_t* m_pInt;              // +0x08
    uint32_t m_iBitStringStorage;  // +0x10
};
static_assert(sizeof(CLargeVarBitVec) == 0x18, "CLargeVarBitVec size");

template <typename K> struct CDefEquals {};
template <typename K> struct CDefHashFunc {};

// Open hash map with incremental rehash (tier1 CUtlHashMapLarge). Node = key, element, next link;
// a free node has m_iNext <= -2, so a valid index has m_iNext >= -1.
template <typename K, typename T, typename L = CDefEquals<K>, typename H = CDefHashFunc<K> >
class CUtlHashMapLarge {
public:
    typedef int IndexType_t;

    IndexType_t Find(const K& key) const;
    bool IsValidIndex(IndexType_t i) const {
        return i >= 0 && i < m_nMaxElement && m_memNodes[i].m_iNext >= -1;
    }
    T& Element(IndexType_t i) { return m_memNodes[i].m_elem; }
    const T& Element(IndexType_t i) const { return m_memNodes[i].m_elem; }
    int Count() const { return m_cElements; }

private:
    struct HashElement_t {
        K m_key;
        T m_elem;
        int m_iNext;
    };

    CUtlVector<int> m_vecHashBuckets;          // +0x00
    CLargeVarBitVec m_bitsMigratedBuckets;     // +0x18
    CUtlMemory<HashElement_t> m_memNodes;      // +0x30
    IndexType_t m_iNodeFreeListHead;           // +0x40
    int m_cElements;                           // +0x44
    int m_nMaxElement;                         // +0x48
    int m_nMinRehashedBucket;                  // +0x4c
    int m_nMaxRehashedBucket;                  // +0x50
    L m_EqualityFunc;                          // +0x54
    H m_HashFunc;                              // +0x55
};

// ---------------------------------------------------------------------------------------------
// Item schema
// ---------------------------------------------------------------------------------------------

class IEconItemSchema {
public:
    // slot 0 (client.dll 0x9080d0): loads the schema KeyValues file and initialises from it.
    virtual bool BInit(const char* pszFileName, const char* pszPathID, CUtlVector<CUtlString>* pVecErrors) = 0;
};

class CEconItemSchema : public IEconItemSchema {
public:
    virtual bool BInit(const char* pszFileName, const char* pszPathID, CUtlVector<CUtlString>* pVecErrors) override; // 0x9080d0

    // client.dll 0x914ca0: map lookup, then NULL (bNoDefault) or the default definition.
    const CEconItemDefinition* GetItemDefinition(int iItemIndex, bool bNoDefault = false) const;
    // client.dll 0x914f60
    const CEconItemAttributeDefinition* GetAttributeDefinitionByName(const char* pszName) const;

    uint32_t GetResetCount() const { return m_unResetCount; }

private:
    struct attr_type_t {
        const char* m_pszName;                    // guess: interned type name ("uint32", "float", ...)
        const ISchemaAttributeType* m_pAttrType;  // deleted in Reset()
    };

    CUtlVector<attr_type_t> m_vecAttributeTypes;                           // +0x08
    CUtlHashMapLarge<int, CEconItemDefinition*> m_mapItems;                // +0x20
    uint8_t m_unSchemaKind;                                                // +0x78 guess: name unknown; base ctor 4, CDACItemSchema ctor 0
    uint32_t m_unResetCount;                                               // +0x7c
};

class CDACItemSchema : public CEconItemSchema {
};

typedef CDACItemSchema GameItemSchema_t;

// ---------------------------------------------------------------------------------------------
// Item system: function-local static CDACItemSystem returned by ItemSystem() (client.dll 0x918b80).
// ---------------------------------------------------------------------------------------------

class IEconItemSystem {
public:
    virtual void AddListener(void* pListener) = 0;     // slot 0 (client.dll 0x919070)
    virtual void RemoveListener(void* pListener) = 0;  // slot 1 (client.dll 0x9191a0)
};

class CEconItemSystem : public IEconItemSystem {
public:
    GameItemSchema_t* GetItemSchema() { return &m_itemSchema; }

protected:
    GameItemSchema_t m_itemSchema;  // +0x08
};

class CDACItemSystem;
CEconItemSystem* ItemSystem();  // client.dll 0x918b80 (returns the static CDACItemSystem)

inline GameItemSchema_t* GetItemSchema() {
    return ItemSystem()->GetItemSchema();
}

// ---------------------------------------------------------------------------------------------
// Schema field handle: caches a schema lookup by name and refreshes it when the schema has been
// reset. Function-local statics of this type ("gem quality", ...) appear in most callers of
// ItemSystem(); the reset-count compare is the [ItemSystem()+0x84] read.
// Atexit destructor (client.dll 0xc86010) frees the name only when the handle owns it.
// ---------------------------------------------------------------------------------------------

template <class T>
class CSchemaFieldHandle {
public:
    explicit CSchemaFieldHandle(const char* szName)
        : m_szName(szName)
        , m_pRef(GetTypedRef())
        , m_iSchemaGeneration(GetItemSchema()->GetResetCount())
        , m_bOwnsName(false) {
    }

    ~CSchemaFieldHandle() {
        if (m_bOwnsName) {
            g_pMemAlloc->Free(const_cast<char*>(m_szName));
        }
    }

    operator const T*() const {
        if (!m_szName) {
            return nullptr;
        }
        const uint32_t iSchemaGeneration = GetItemSchema()->GetResetCount();
        if (m_iSchemaGeneration != iSchemaGeneration) {
            m_pRef = GetTypedRef();
            m_iSchemaGeneration = iSchemaGeneration;
        }
        return m_pRef;
    }

private:
    const T* GetTypedRef() const;

    const char* m_szName;                  // +0x00
    mutable const T* m_pRef;               // +0x08
    mutable uint32_t m_iSchemaGeneration;  // +0x10
    bool m_bOwnsName;                      // +0x14 guess: name; gates the Free in the destructor
};

template <>
inline const CEconItemAttributeDefinition* CSchemaFieldHandle<CEconItemAttributeDefinition>::GetTypedRef() const {
    return GetItemSchema()->GetAttributeDefinitionByName(m_szName);
}

typedef CSchemaFieldHandle<CEconItemAttributeDefinition> CSchemaAttributeDefHandle;

// Attribute lookup on anything that can iterate attributes (definition, item, item view).
// Instantiation for <CEconItemDefinition, uint32_t>: client.dll 0x924fe0.
template <typename TAttribInterfaceType, typename T>
bool FindAttribute(const TAttribInterfaceType* pSomethingThatHasAnIterateAttributesFunction,
                   const CEconItemAttributeDefinition* pAttrDef, T* out_pValue);

// Presence test (no value); instantiation for <CEconItemDefinition>: client.dll 0x927620.
template <typename TAttribInterfaceType>
bool FindAttribute(const TAttribInterfaceType* pSomethingThatHasAnIterateAttributesFunction,
                   const CEconItemAttributeDefinition* pAttrDef);
