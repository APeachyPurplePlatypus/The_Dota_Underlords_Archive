// src: RTTI (.?AVCEconItemSchema@@ in client.dll & server.dll;
//      str "No default item definition set up for item schema (m_pDefaultItemDefinition == NULL).\n" @ 0xeb4090,
//      str "CEconItemSchema" @ 0xeb3488, str "No %s file found. May be unable to create items.\n" @ 0xeb3498;
//      imp:tier0.dll!Warning)
// Reconstructed Source 2 CEconItemSchema straight-line methods (3 RVAs in client.dll + 3 exact 1:1 twins in server.dll):
//   GetItemDefinition (0x6670a0, 114 B), BInitFromFile (0x9080d0, 261 B),
//   GetAttributeDefinitionByName (0x90dd20, 143 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../../include/source2/legacy/econ_item_schema.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

struct SchemaStringSymbol_t {
    int64_t m_nSymbol;
    SchemaStringSymbol_t() {}
    SchemaStringSymbol_t(const SchemaStringSymbol_t& rhs) : m_nSymbol(rhs.m_nSymbol) {}
};

struct CSchemaStringTable {
    SchemaStringSymbol_t FindOrInsert(const char* pszStr, uint32_t nLen); // src: client.dll:0x930a40
};
extern CSchemaStringTable* g_pSchemaStringTable; // src: client.dll:0x118fcc0

static inline SchemaStringSymbol_t LookupSchemaSymbol(const char* pszName, uint32_t nLen) {
    return g_pSchemaStringTable->FindOrInsert(pszName, nLen);
}

struct SchemaConVar {
    uint8_t m_OpaqueHeader[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque ConVar prefix before m_nIntValue (+0x58)
    int32_t m_nIntValue;          // +0x58
};
static_assert(offsetof(SchemaConVar, m_nIntValue) == 0x58, "SchemaConVar::m_nIntValue offset");
extern SchemaConVar* g_pSchemaUseTextFilesCVar; // src: client.dll:0x1180648

class ISchemaFileLoader {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual SchemaKeyValues* LoadKeyValuesFile(const char* pszFile, bool bFlag, const char* pszTag, const char* pszPathID); // slot 11 (+0x58)
};
extern ISchemaFileLoader* g_pSchemaFileLoader; // src: client.dll:0x111bf68

class ISchemaVPKBase {
public:
    virtual void v00();
};
class ISchemaVPKFileSystem {
public:
    virtual void v00();
};
class CSchemaFullFileSystem : public ISchemaVPKBase, public ISchemaVPKFileSystem {};
extern CSchemaFullFileSystem* g_pSchemaFullFileSystem; // src: client.dll:0x111bc20

struct CSchemaKVHolder {
    SchemaKeyValues* m_pKV; // +0x00
    void* m_pOwner;         // +0x08

    ~CSchemaKVHolder();                                  // src: client.dll:0xbfc810
    static void operator delete(void* p, size_t nSize);  // src: client.dll:0xacbeb0
};
static_assert(sizeof(CSchemaKVHolder) == 0x10, "CSchemaKVHolder size");

struct SchemaKVLoaderHelpers {
    static CSchemaKVHolder* LoadKVHolderFromDisk(
        bool bFlag,
        ISchemaVPKFileSystem* pFS,
        const char* pszFile,
        const char* pszPathID,
        void* pA,
        void* pB); // src: client.dll:0xc00510
};

// client.dll:0x6670a0 (114 B), server.dll:0x296ef0 (114 B)
void* CEconItemSchema::GetItemDefinition(int32_t iItemIndex) {
    int32_t nKey = iItemIndex;
    if (!m_pDefaultItemDefinition) {
        static int32_t s_nWarnCount = 0;
        if (s_nWarnCount < 1) {
            ++s_nWarnCount;
            Warning("No default item definition set up for item schema (m_pDefaultItemDefinition == NULL).\n");
        }
    }
    int32_t idx = m_mapItems.Find(nKey);
    if (idx >= 0 && idx < m_mapItems.m_nMaxIndex && m_mapItems.m_pNodes[idx].m_nParent >= -1) {
        return m_mapItems.m_pNodes[idx].m_pItemDef;
    }
    return nullptr;
}

// client.dll:0x9080d0 (261 B), server.dll:0x9af8c0 (261 B)
bool CEconItemSchema::BInitFromFile(const char* pszFile, const char* pszPathID, void* pErrors) {
    Reset();
    CSchemaKVHolder* pHolder = nullptr;
    SchemaKeyValues* pKV;
    if (g_pSchemaUseTextFilesCVar->m_nIntValue == 0) {
        pKV = g_pSchemaFileLoader->LoadKeyValuesFile(pszFile, true, "CEconItemSchema", pszPathID);
        m_pSchemaKV = pKV;
        m_bOwnsSchemaKV = true;
    } else {
        pHolder = SchemaKVLoaderHelpers::LoadKVHolderFromDisk(
            true,
            static_cast<ISchemaVPKFileSystem*>(g_pSchemaFullFileSystem),
            pszFile,
            pszPathID,
            nullptr,
            nullptr);
        pKV = pHolder->m_pKV;
    }
    bool bSuccess = false;
    if (pKV) {
        bSuccess = BInitFromKeyValues(pKV, pErrors);
    } else {
        Warning("No %s file found. May be unable to create items.\n", pszFile);
    }
    if (pHolder) {
        delete pHolder;
    }
    return bSuccess;
}

// client.dll:0x90dd20 (143 B), server.dll:0x9b5500 (143 B)
void* CEconItemSchema::GetAttributeDefinitionByName(const char* pszName) {
    uint32_t nLen = pszName ? static_cast<uint32_t>(strlen(pszName)) : 0u;
    SchemaStringSymbol_t sym = LookupSchemaSymbol(pszName, nLen);
    int32_t i = m_nAttrNameRoot;
    while (i != -1) {
        int64_t key = m_pAttrNameNodes[i].m_nKey;
        if (sym.m_nSymbol < key) {
            i = m_pAttrNameNodes[i].m_nLeft;
        } else if (sym.m_nSymbol > key) {
            i = m_pAttrNameNodes[i].m_nRight;
        } else {
            break;
        }
    }
    if (i == -1) {
        return nullptr;
    }
    return m_pAttrNameNodes[i].m_pValue;
}
