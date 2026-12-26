// src: schema CNetworkVarChainer (sizeof=0x18, scope=entity2); ops dispatcher server.dll:0xb3e6b0 & client.dll:0xa704f0
#include <stddef.h>
#include <stdint.h>
#include <new>

extern void* operator new(size_t nSize);
extern void operator delete(void* pMem, size_t nSize);

struct CSchemaClassBinding;
extern CSchemaClassBinding* ResolveSchemaBinding(void* pToken); // src: server.dll:0xbd9e10, client.dll:0xbf59d0
extern void* g_pNetworkVarChainerSchemaToken;                   // src: server.dll:0x11180b0, client.dll:0x102e180
extern void* g_pNetworkVarChainerDefaultEntity;                 // src: server.dll:0x1253818, client.dll:0x111afb8

struct CNetworkVarChainerSchema {
    CNetworkVarChainerSchema() {
        SetObject(g_pNetworkVarChainerDefaultEntity);
        m_PathIndex = -1;
        m_pOuterOwner = nullptr;
    }

    ~CNetworkVarChainerSchema() {}

    void SetObject(void* pObj) {
        m_pEntity = nullptr;
        if (pObj) {
            m_pEntity = pObj;
        }
    }

    CNetworkVarChainerSchema& operator=(const CNetworkVarChainerSchema& rhs) {
        if (rhs.m_pEntity != m_pEntity) {
            m_pEntity = rhs.m_pEntity;
        }
        m_PathIndex = rhs.m_PathIndex;
        m_pOuterOwner = rhs.m_pOuterOwner;
        return *this;
    }

    void* m_pEntity;
    int16_t m_PathIndex;
    void* m_pOuterOwner;
};
static_assert(sizeof(CNetworkVarChainerSchema) == 0x18, "CNetworkVarChainerSchema size");
static_assert(offsetof(CNetworkVarChainerSchema, m_PathIndex) == 0x08, "m_PathIndex offset");
static_assert(offsetof(CNetworkVarChainerSchema, m_pOuterOwner) == 0x10, "m_pOuterOwner offset");

void* CNetworkVarChainer_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<CNetworkVarChainerSchema*>(pDst) = *static_cast<const CNetworkVarChainerSchema*>(pSrc);
        return pDst;
    case 2:
        return new CNetworkVarChainerSchema();
    case 3:
        delete static_cast<CNetworkVarChainerSchema*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) CNetworkVarChainerSchema();
    case 5:
        static_cast<CNetworkVarChainerSchema*>(pDst)->~CNetworkVarChainerSchema();
        return reinterpret_cast<void*>(1);
    case 6:
        return ResolveSchemaBinding(g_pNetworkVarChainerSchemaToken);
    default:
        return nullptr;
    }
}
