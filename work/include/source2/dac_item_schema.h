#pragma once
// src: RTTI (.?AVCDACItemSchema@@ in server.dll & client.dll; inherits CEconItemSchema);
//      str "No %s file found. May be unable to create items.\n", "CEconItemSchema";
//      disasm server.dll:0x287a10 & client.dll:0x6a8260 (263 B, 68 insns, 2-DLL twin).
// Canonical Source 2 CDACItemSchema header.

#include "source2/econ_item_schema.h"

extern "C" __declspec(dllimport) void Warning(const char* fmt, ...);

struct CDACSchemaEngineMode {
    uint8_t m_OpaqueHead[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque engine mode state before m_nMode (+0x58)
    int32_t m_nMode;            // +0x58
};
static_assert(offsetof(CDACSchemaEngineMode, m_nMode) == 0x58, "CDACSchemaEngineMode::m_nMode offset");
extern CDACSchemaEngineMode* g_pSchemaEngineMode;

struct IDACSchemaKVLoader {
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v10() = 0;
    virtual KeyValues* LoadKV(const char* pszFile, bool bFlag, const char* pszTag, const char* pszPathID) = 0; // slot 11 (+0x58)
};
extern IDACSchemaKVLoader* g_pSchemaKVLoader;

struct CDACSchemaFSBaseA { virtual void a0() = 0; };
struct CDACSchemaFSBaseB { virtual void b0() = 0; };
struct CDACSchemaFileSystem : public CDACSchemaFSBaseA, public CDACSchemaFSBaseB {};
extern CDACSchemaFileSystem* g_pSchemaFileSystem;

struct CDACLoadedSchemaKV {
    KeyValues* m_pKV; // +0x00
    uint64_t m_nMeta;       // +0x08
    ~CDACLoadedSchemaKV();
};
static_assert(sizeof(CDACLoadedSchemaKV) == 0x10, "CDACLoadedSchemaKV size");
extern CDACLoadedSchemaKV* LoadSchemaKVBinary(bool bFlag, CDACSchemaFSBaseB* pFS, const char* pszFile, const char* pszPathID, void* p0, void* p1);

// Shared map destructor emitted separately at server 0x1dd410 / client 0xb8940.
extern template CUtlHashMapLarge<int, CEconItemDefinition*>::~CUtlHashMapLarge();

class CDACItemSchema : public CEconItemSchema {
public:
    // slot 0 override (public SDK 2013 name of the base virtual; cl2 2026-11-30: was a non-virtual BInitFromFile)
    bool BInit(const char* fileName, const char* pathID, CUtlVector<CUtlString>* pVecErrors = nullptr) override; // src: server.dll:0x287a10, client.dll:0x6a8260

    ~CDACItemSchema() override; // slot 58, server 0x287990 / client 0x6a81e0

#ifdef CLIENT_DLL
    CUtlVector<item_definition_index_t> GetItemDefsForGlobalLoadoutSlot(int32_t globalLoadoutSlot) const;
#endif

    // Client has an extra base-class map at +0x548, moving this member to +0x6c0 (0x6a821e).
    // src: guess - DAC item lookup. Same destructor as m_mapItems, server 0x1dd410.
    CUtlHashMapLarge<int, CEconItemDefinition*> m_mapDACItems;
};
#ifdef CLIENT_DLL
static_assert(offsetof(CDACItemSchema, m_mapDACItems) == 0x6c0, "client DAC item map");
static_assert(sizeof(CDACItemSchema) == 0x718, "client CDACItemSchema size");
#else
static_assert(offsetof(CDACItemSchema, m_mapDACItems) == 0x690, "DAC item map");
static_assert(sizeof(CDACItemSchema) == 0x6e8, "CDACItemSchema size");
#endif
