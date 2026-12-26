// src: schema CEntityIdentity ops (server.dll:0xb3ee90, client.dll:0xa70600; ctor 0xb1bf70)
#include <stddef.h>
#include <stdint.h>
#include <new>

extern void* operator new(size_t nSize);
extern void operator delete(void* pMem, size_t nSize);

struct CSchemaClassBinding;
struct CSchemaTypeScope {
    CSchemaClassBinding* FindEntityIdentityBinding();
};
extern CSchemaTypeScope* g_pEntity2SchemaTypeScope;

struct CEntityIdentitySchema {
    CEntityIdentitySchema();
    ~CEntityIdentitySchema() { m_pClass = nullptr; }

    void NetworkStateChanged(uint32_t nOffset, int32_t nElement, uint16_t nPathIndex);

    CEntityIdentitySchema& operator=(const CEntityIdentitySchema& rhs) {
        m_pEntity = rhs.m_pEntity;
        m_pName = rhs.m_pName;
        m_EHandle = rhs.m_EHandle;
        if (m_nameStringableIndex != rhs.m_nameStringableIndex) {
            NetworkStateChanged(0x14, -1, 0xffff);
            m_nameStringableIndex = rhs.m_nameStringableIndex;
        }
        m_name = rhs.m_name;
        m_designerName = rhs.m_designerName;
        m_pClass = rhs.m_pClass;
        m_flags = rhs.m_flags;
        m_worldGroupId = rhs.m_worldGroupId;
        m_fDataObjectTypes = rhs.m_fDataObjectTypes;
        m_PathIndex = rhs.m_PathIndex;
        m_nReserved3e = rhs.m_nReserved3e;
        m_pAttributes = rhs.m_pAttributes;
        m_pReserved48 = rhs.m_pReserved48;
        m_pPrev = rhs.m_pPrev;
        m_pNext = rhs.m_pNext;
        m_pPrevByClass = rhs.m_pPrevByClass;
        m_pNextByClass = rhs.m_pNextByClass;
        m_pOwner = rhs.m_pOwner;
        return *this;
    }

    void* m_pEntity;
    void* m_pName;
    uint32_t m_EHandle;
    int32_t m_nameStringableIndex;
    void* m_name;
    void* m_designerName;
    void* m_pClass;
    uint32_t m_flags;
    uint32_t m_worldGroupId;
    uint32_t m_fDataObjectTypes;
    uint16_t m_PathIndex;
    uint16_t m_nReserved3e;
    void* m_pAttributes;
    void* m_pReserved48;
    CEntityIdentitySchema* m_pPrev;
    CEntityIdentitySchema* m_pNext;
    CEntityIdentitySchema* m_pPrevByClass;
    CEntityIdentitySchema* m_pNextByClass;
    void* m_pOwner;
};
static_assert(sizeof(CEntityIdentitySchema) == 0x78, "CEntityIdentitySchema size");
static_assert(offsetof(CEntityIdentitySchema, m_nameStringableIndex) == 0x14, "offset");
static_assert(offsetof(CEntityIdentitySchema, m_pClass) == 0x28, "offset");

void* CEntityIdentity_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<CEntityIdentitySchema*>(pDst) = *static_cast<const CEntityIdentitySchema*>(pSrc);
        return pDst;
    case 2:
        return new CEntityIdentitySchema();
    case 3:
        delete static_cast<CEntityIdentitySchema*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) CEntityIdentitySchema();
    case 5:
        static_cast<CEntityIdentitySchema*>(pDst)->~CEntityIdentitySchema();
        return reinterpret_cast<void*>(1);
    case 6:
        return g_pEntity2SchemaTypeScope->FindEntityIdentityBinding();
    default:
        return nullptr;
    }
}
