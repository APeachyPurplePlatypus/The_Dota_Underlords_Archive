// src: guess - CEntityInstance tag insert (CUtlStringToken + lazy-alloc 0x38-byte tag table)
//      imp:vstdlib.dll!RegisterStringToken
//      (server.dll:0xb18d50, client.dll:0xa67e50, 191 B, 2-DLL twin)
#include <stddef.h>
#include <stdint.h>

extern "C" uint32_t MurmurHash2(const void* key, uint32_t seed);
extern bool g_bStringTokenRegistryEnabled;
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHashCode, const char* pString, const char* pDebugString, bool bCopy);

struct CUtlStringToken {
    uint32_t m_nHashCode;

    explicit CUtlStringToken(const char* szString) {
        if (szString && *szString) {
            m_nHashCode = MurmurHash2(szString, 0x31415926u);
            if (g_bStringTokenRegistryEnabled) {
                RegisterStringToken(m_nHashCode, szString, nullptr, true);
            }
        } else {
            m_nHashCode = 0;
        }
    }
};

struct EntityTagTable_t {
    void* m_pBuckets;         // +0x00
    void* m_pMem;             // +0x08
    int32_t m_nFirstFree;     // +0x10
    int32_t m_nLastFree;      // +0x14
    int32_t m_nBucketCount;   // +0x18
    int32_t m_nUsed;          // +0x1c
    void* m_pExtraA;          // +0x20
    void* m_pExtraB;          // +0x28
    uint64_t m_nTail;         // +0x30

    EntityTagTable_t() {
        m_pMem = nullptr;
        m_pExtraA = nullptr;
        m_pExtraB = nullptr;
        m_nBucketCount = 0x40;
        m_nUsed = 0;
        m_nFirstFree = -1;
        m_nLastFree = -2;
        m_pBuckets = nullptr;
    }

    void Insert(uint32_t nToken, void* pArg0, void* pArg1);
};

static_assert(sizeof(EntityTagTable_t) == 0x38, "EntityTagTable_t must be 0x38 bytes");

struct CEntityIdentity {
    void* m_pInstance;             // +0x00
    void* m_pClass;                // +0x08
    uint32_t m_EHandle;            // +0x10
    int32_t m_nameStringableIndex; // +0x14
    const char* m_name;            // +0x18
    const char* m_designerName;    // +0x20
    uint64_t m_nNameHash;          // +0x28
    uint32_t m_flags;              // +0x30
    uint32_t m_nFlagsHigh;         // +0x34
    uint32_t m_fDataObjectTypes;   // +0x38
    int32_t m_nPathIndex;          // +0x3c
    EntityTagTable_t* m_pTagTable; // +0x40
};

static_assert(offsetof(CEntityIdentity, m_pTagTable) == 0x40, "m_pTagTable must be at +0x40");

class CEntityInstance {
public:
    void AddEntityTag(const char* pszTag);

    void* m_pVTable;               // +0x00
    void* m_pPrivate;              // +0x08
    CEntityIdentity* m_pEntity;    // +0x10
};

void CEntityInstance::AddEntityTag(const char* pszTag) {
    CUtlStringToken token(pszTag);
    CEntityIdentity* pEntity = m_pEntity;
    EntityTagTable_t* pTable = pEntity->m_pTagTable;
    if (!pTable) {
        pTable = new EntityTagTable_t();
        pEntity->m_pTagTable = pTable;
    }
    pTable->Insert(token.m_nHashCode, nullptr, nullptr);
}