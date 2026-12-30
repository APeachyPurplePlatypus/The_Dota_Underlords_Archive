#pragma once
// src: RTTI (.?AVCGameConfigurationDAC@@, .?AVCBaseConfiguration@@ in client.dll;
//      client.dll:0x699500, 0x6998f0, 0x699880, 0x2931b0)
// Canonical Source 2 CGameConfigurationDAC header shared across
// 0x699500_CGameConfigurationDAC_Init.cpp and 0x699880_CGameConfigurationDAC.cpp.

#include <stddef.h>
#include <stdint.h>

struct RendererToken_t {
    uint32_t m_nHash;
};
static_assert(sizeof(RendererToken_t) == 4, "RendererToken_t size");

struct ConfigUtlString_t;
struct ConfigKeyValues_t;
class CEntityInstance;
class CSVCMsg_GameSessionConfiguration;
class IPrerequisiteRegistry;

template <class T, class I>
class CUtlMemory;
template <class T, class A>
class CUtlVector;

namespace entity2_stringtables {
struct CNetworkStringTableDesc;
}

class CBaseConfiguration {
public:
    void BaseInit(); // src: client.dll:0xad96c0
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual CEntityInstance* FindProceduralEntity(const char* pszName); // slot 19 (+0x98): server.dll:0x7457ed, client.dll:0x704840 // guess: name
    virtual void v20();
    virtual bool OnServerInfo(const CSVCMsg_GameSessionConfiguration& config); // slot 21 (+0xa8): client.dll:0x73b986, server.dll:0x761dd0 // guess: name
    virtual void ResetServerState();
    virtual void v23();
    virtual bool IsSpecialEntityClass(const char* pszClassName); // slot 24 guess: name (player, worldent, soundent, player_manager). src: server.dll:0x3d70d0, client.dll:0x2931b0
    virtual bool AddPrerequisites(const CSVCMsg_GameSessionConfiguration& config, IPrerequisiteRegistry* pRegistry); // slot 25 (+0xc8): client.dll:0x73b9dc, server.dll:0x761e1c // guess: name
    virtual void OnPostBaseInit(); // slot 26 (+0xd0)
    virtual void ParseQueryOptions(const char* pszQuery); // slot 27 (+0xd8) // src: guess - strips '?' and '/' query tokens (client.dll:0x2936b0)
    virtual void OnPreBuildStringTables();                // slot 28 (+0xe0) // src: guess - empty base hook (client.dll:0x74100)
    virtual void BuildNetworkStringTableDescs(
        CUtlVector<entity2_stringtables::CNetworkStringTableDesc,
                   CUtlMemory<entity2_stringtables::CNetworkStringTableDesc, int>>* pOutTables); // slot 29 (+0xe8) // src: guess - matches IStringTableRegistrationHost::BuildNetworkStringTableDescs

    uint8_t m_OpaqueBaseConfig[0x20]; // +0x08..+0x28 // RULE-EXCEPTION: filler-member, opaque CBaseConfiguration fields before m_nLoopRegCount (+0x28)
    int32_t m_nLoopRegCount;          // +0x28
    int32_t m_nBaseConfigPad;         // +0x2c
};
static_assert(offsetof(CBaseConfiguration, m_nLoopRegCount) == 0x28, "CBaseConfiguration::m_nLoopRegCount offset");
static_assert(sizeof(CBaseConfiguration) == 0x30, "CBaseConfiguration size");

class CGameConfigurationDAC : public CBaseConfiguration {
public:
    int Init();
    // slot 22. src: guess - server.dll:0x790400, client.dll:0x777880 (the client body follows the calls of the Source SDK
    // CHLClient::LevelShutdown, so LevelShutdown is the likely original name)
    void ResetServerState() override;
    RendererToken_t GetRendererToken();
    void OnPostBaseInit() override; // slot 26: server.dll:0x1a2fa0, client.dll:0x699760
    bool PostInitClientCore(void* pUnused);
    bool IsSpecialEntityClass(const char* pszClassName) override;
    void GetInitialLoopMode(int32_t eMode, ConfigUtlString_t* pOutLoopMode, ConfigKeyValues_t** ppOutOptions);
    // slot 29 (+0xe8): client.dll:0x777930, server.dll:0x790440 (521 B x2)
    void BuildNetworkStringTableDescs(
        CUtlVector<entity2_stringtables::CNetworkStringTableDesc,
                   CUtlMemory<entity2_stringtables::CNetworkStringTableDesc, int>>* pOutTables) override;

    float m_flTickInterval; // +0x30
};
static_assert(offsetof(CGameConfigurationDAC, m_flTickInterval) == 0x30, "CGameConfigurationDAC::m_flTickInterval offset");

// src: guess - server.dll 0x8498c0 collects eight SteamInternal_ContextInit
// interface pointers. 0x84b28e checks the initialization flag before calling it.
struct ServerSteamContext_t {
    void* m_pInterfaces[8];
};
extern ServerSteamContext_t g_ServerSteamContext; // server.dll:0x1283310
extern bool g_bServerSteamInitialized; // server.dll:0x1283350

// src: str - querycache.cpp, server.dll:0x92cbc0 clears entries under write lock.
void ResetQueryCache();
