#pragma once
// src: RTTI (.?AVCSource2Server@@, .?AVCSource2GameEntities@@, .?AVISource2GameEntities@@ in server.dll);
//      str (`"Forcing S1 g_pNetworkStringTable to use version from engine.dll\n"`, `"error"`);
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log;
//      schema (work/schemas/server.dll.json via work/include/source2/server_entities.h)
// Standalone Source 2 server game-interface header (reads server_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "appframework/tier_app_systems.h"

extern int LOG_SPAWNGROUP_MGR; // src: server.dll:0x127ebec

class INetworkStringTableInitHelper {
public:
    virtual void CreateTables();   // slot 0 (+0x00)
    virtual void NstSlot1();
    virtual void PopulateTables(); // slot 2 (+0x10)
};

class IServerNetworkStringTableOps {
public:
    virtual void OpSlot0(); virtual void OpSlot1(); virtual void OpSlot2(); virtual void OpSlot3();
    virtual void OpSlot4(); virtual void OpSlot5(); virtual void OpSlot6();
    virtual void RegisterTable(bool bServer, const char* pszName, int nFlags, void* pExtra); // slot 7 (+0x38)
};

class CUtlStringOwnedVector {
public:
    CUtlStringOwnedVector() : m_Size(0), m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}
    ~CUtlStringOwnedVector(); // src: server.dll:0x76c6e0

    int32_t m_Size;
    CUtlStringOwned* m_pMemory;
    int32_t m_nAllocationCount;
    uint32_t m_nGrowSize;
};
static_assert(sizeof(CUtlStringOwnedVector) == 0x18, "CUtlStringOwnedVector size");

class IEntitySystemAuxServer {
public:
    virtual void AuxSlot0(); virtual void AuxSlot1(); virtual void AuxSlot2(); virtual void AuxSlot3();
    virtual void AuxSlot4(); virtual void AuxSlot5(); virtual void AuxSlot6();
    virtual void QuerySpawnGroupEntities(
        void* pArg1,
        CUtlStringOwnedVector* pVecOut,
        void* pArg3,
        bool bFlag,
        int32_t nMode,
        CUtlStringOwned* pStrOut); // slot 7 (+0x38)
};

typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);

void ConnectTier1Libraries(CreateInterfaceFn* factories, int count); // server.dll:0xbeaad0
void ConnectSchemaModuleBase(CreateInterfaceFn* factories, int count); // server.dll:0xbff040
void ConnectTier3Libraries(CreateInterfaceFn* factories, int count, int mode); // src: guess - server.dll:0xb3f0a0

// A network string table, as far as the entity interface uses it. guess: class name
class INetworkStringTableName {
public:
    virtual void TableSlot0();
    virtual const char* GetTableName() const; // slot 1 (+0x08) SDK INetworkStringTable name
};

// The transmit information of one client. guess: class name
struct CCheckTransmitInfoView {
    uint8_t m_Opaque00[0x48]; // RULE-EXCEPTION: filler-member, transmit state not used here
    int32_t m_nClient;        // +0x48 guess: name
};

class ISource2GameEntities {
public:
    virtual bool Connect(CreateInterfaceFn factory); // slot 0
    virtual void Disconnect(); // slot 1 (+0x08)
    virtual void EntitiesSlot2(); virtual void EntitiesSlot3(); virtual void EntitiesSlot4(); virtual void EntitiesSlot5();
    virtual void EntitiesSlot6(); virtual void EntitiesSlot7(); virtual void EntitiesSlot8(); virtual void EntitiesSlot9();
    virtual void EntitiesSlot10(); virtual void EntitiesSlot11(); virtual void EntitiesSlot12(); virtual void EntitiesSlot13();
    virtual void EntitiesSlot14();
    // slot 15 (+0x78): server.dll:0x84d9a0; name from its warning
    virtual bool ShouldClientReceiveStringTableUserData(const INetworkStringTableName* pTable, int nStringIndex, const CCheckTransmitInfoView* pInfo);
};

class CSource2GameEntities : public ISource2GameEntities {
public:
    bool Connect(CreateInterfaceFn factory) override; // server.dll:0x867c60
    void Disconnect() override; // server.dll:0x769e70 (56 B, slot 1)

    bool ShouldClientReceiveStringTableUserData(const INetworkStringTableName* pTable, int nStringIndex, const CCheckTransmitInfoView* pInfo) override; // server.dll:0x84d9a0
    void RemoveEntityByIndex(int index); // src: guess - server.dll:0x84da40

    CUtlVectorRaw m_vecEntityListeners; // +0x08..+0x20
    int32_t m_nConnectRefCount;                     // +0x20
    int32_t m_nReserved24;                          // +0x24
    uint64_t m_nReserved28;                         // +0x28
};
static_assert(offsetof(CSource2GameEntities, m_vecEntityListeners) == 0x08, "CSource2GameEntities::m_vecEntityListeners");
static_assert(offsetof(CSource2GameEntities, m_nConnectRefCount) == 0x20, "CSource2GameEntities::m_nConnectRefCount");
static_assert(sizeof(CSource2GameEntities) == 0x30, "CSource2GameEntities size");

// RTTI vtable server.dll:0xf2bcd0 (70 slots; bases CGameAppSystem<ISource2Server> ... CBaseAppSystem<ISource2Server>,
// ISource2Server). Slots 0..10 are the public Source 2 IAppSystem methods (same order as IDACGameManager in
// server_gamemodes.h); the remaining ISource2Server slots keep numbered placeholders until a body is reconstructed.
class CUtlString;
class ISource2Server : public IAppSystem {};

// src: RTTI at server.dll:0xf2bcc0 identifies the secondary base at +0x28.
class IStreamEntitiesFromFileCompletion {
public:
    virtual void OnEntitiesStreamed(void* result) = 0; // src: guess - server.dll:0x84abd0 saves the second argument
};

class CSource2Server : public CGameAppSystem<ISource2Server>, public IStreamEntitiesFromFileCompletion {
public:
    virtual bool Connect(CreateInterfaceFn factory);                     // slot 0 (+0x00): server.dll:0x84a040
    virtual void Disconnect();                                           // slot 1 (+0x08): 0x84a000
    virtual void* QueryInterface(const char* pszInterfaceName);          // slot 2 (+0x10): 0x95270 returns nullptr
    virtual int Init();                                      // slot 3 (+0x18): 0x84a4c0
    virtual void Shutdown();                                             // slot 4 (+0x20): 0x84a830
    virtual void PreShutdown();                                          // slot 5 (+0x28): 0x95180 empty
    virtual const AppSystemInfo_t* GetDependencies();                    // slot 6 (+0x30): server.dll:0x849da0 (str "SoundSystem001" ... "Source2ServerConfig001")
    virtual int GetTier();                                   // slot 7 (+0x38): 0x1a4070
    virtual void Reconnect(CreateInterfaceFn factory, const char* pszInterfaceName); // slot 8 (+0x40): 0x769e10
    virtual bool IsSingleton();                                          // slot 9 (+0x48): 0x951f0 returns true
    virtual int GetBuildType();                                  // slot 10 (+0x50): 0xa2430
    virtual bool Unk_11();                                               // slot 11 (+0x58): 0x95290 returns false
    virtual void Unk_12();                                               // slot 12 (+0x60): 0x84c1d0
    virtual void CreateNetworkStringTables();                            // slot 13 (+0x68): server.dll:0x84bb50 (168 B)
    virtual void Unk_14(); virtual void Unk_15(); virtual void Unk_16(); virtual void Unk_17(); virtual void Unk_18(); virtual void Unk_19();
    virtual void Unk_20(); virtual void Unk_21(); virtual void Unk_22(); virtual void Unk_23(); virtual void Unk_24();
    virtual void GetGameTag(char* buffer, size_t capacity);              // slot 25 (+0xc8): 0x84bf90
    virtual void Unk_26(); virtual void Unk_27(); virtual void Unk_28(); virtual void Unk_29(); virtual void Unk_30(); virtual void Unk_31();
    virtual void Unk_32(); virtual void Unk_33(); virtual void Unk_34(); virtual void Unk_35(); virtual void Unk_36(); virtual void Unk_37();
    virtual void Unk_38();
    virtual void GetAllActivities(CUtlVector<CUtlString>& vecActivities); // slot 39 (+0x138): server.dll:0x84c280 guess: name
    virtual void GetAnimEventList(CUtlVector<CUtlString>& outList);      // slot 40 (+0x140): server.dll:0x84c3f0; guess: name (enumerates animation event names via g_pAnimationSystem)
    virtual void Unk_41(); virtual void Unk_42(); virtual void Unk_43();
    virtual void NotifyHostnameChanged(const char* pszHostname); // slot 44 (+0x160): server.dll:0x84d640 (327 B), guess: name
    virtual void Unk_45(); virtual void Unk_46(); virtual void Unk_47(); virtual void Unk_48(); virtual void Unk_49();
    virtual void Unk_50(); virtual void Unk_51(); virtual void Unk_52(); virtual void Unk_53(); virtual void Unk_54(); virtual void Unk_55();
    virtual void Unk_56(); virtual void Unk_57(); virtual void Unk_58(); virtual void Unk_59(); virtual void Unk_60(); virtual void Unk_61();
    virtual bool GetSaveFilePath(const char* pszSaveName, CUtlString* pOutPath); // slot 62 (+0x1f0): server.dll:0x84bd60; guess: name
    virtual bool QueryEntityKeyValues(void* pArg1, void* pArg2);         // slot 63 (+0x1f8): server.dll:0x84be00 (110 B)
    virtual void Unk_64(); virtual void Unk_65(); virtual void Unk_66(); virtual void Unk_67(); virtual void Unk_68(); virtual void Unk_69();

    void OnEntitiesStreamed(void* result) override;

    void RecordSchemaConnection() { ++m_nSchemaConnectCount; }

    CreateInterfaceFn m_Factory; // src: server.dll:0x84a4aa stores the Connect factory argument. Name inferred.
    // src: InputSaveDangerous (0x8868b0) and Source SDK CServerGameDLL.
    float m_flAutoSaveDangerousTime;
    float m_flAutoSaveDangerousMinHealthToCommit;
};
static_assert(sizeof(CGameAppSystem<ISource2Server>) == 0x28, "primary server base size");
static_assert(offsetof(CSource2Server, m_Factory) == 0x30, "Connect factory offset");
static_assert(offsetof(CSource2Server, m_flAutoSaveDangerousTime) == 0x38, "dangerous autosave time");
static_assert(offsetof(CSource2Server, m_flAutoSaveDangerousMinHealthToCommit) == 0x3c, "commit threshold");


extern CSource2Server* g_pServerGameDLL;                           // src: server.dll:0x11a4580
extern void* g_pNetworkStringTableEngine;                          // src: server.dll:0x12b62f0
extern void* g_pNetworkStringTableS1;                              // src: server.dll:0x1253da0
extern INetworkStringTableInitHelper g_NetworkStringTableHelper;   // src: server.dll:0x11f6d58
extern IServerNetworkStringTableOps* g_pServerStringTableOps;      // src: server.dll:0x12b3cb0
extern void* g_pServerStringTableAux;                              // src: server.dll:0x12b3cb8
extern void* g_pSavedServerStringTableAux;                         // src: server.dll:0x11f8968

void Tier3_DisconnectEntity2(CSource2GameEntities* pSelf);         // src: server.dll:0xb3f410
void Tier2_DisconnectExtra(void* pMemory, int32_t nCount);         // src: server.dll:0xbff0d0
void Tier2_DisconnectLibraries();                                  // src: server.dll:0xbff080
void Tier1_DisconnectLibraries();                                  // src: server.dll:0xbeaae0
