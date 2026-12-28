#pragma once
// src: RTTI (.?AVCGameConfiguration@@, .?AVIGameConfiguration@@,
//            .?AVISource2ClientConfig@@, .?AVISource2ServerConfig@@, .?AVIAppSystem@@
//            in client.dll & server.dll)
//      str "-tickrate" @ 0xd6dc20
// Canonical Source 2 CGameConfiguration header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>
#include "tier1/kv3.h"

typedef void* (*CreateInterfaceFn)(const char*, int*);

// src: guess - same registration sequence as CSaveRestoreDataMgr::Connect.
void ConnectTier1Libraries(CreateInterfaceFn* factories, int count); // server.dll:0xbeaad0
void ConnectSchemaModuleBase(CreateInterfaceFn* factories, int count); // server.dll:0xbff040
// names as in server_gameinterface.h
void Tier2_DisconnectExtra(void* pMemory, int32_t nCount); // src: server.dll:0xbff0d0
void Tier2_DisconnectLibraries();                          // src: server.dll:0xbff080
void Tier1_DisconnectLibraries();                          // src: server.dll:0xbeaae0

#include "appframework/iappsystem.h"
#include "tier1/utlstring.h"

class ISource2ClientConfig : public IAppSystem {};
class ISource2ServerConfig : public IAppSystem {
public:
    virtual const char* GetGameDescription() = 0;  // slot 11 (+0x58), src: server.dll:0x3d63b0 ("Default Game Description"), 0x1a2e70 ("Dota Underlords")
    virtual bool AllowDedicatedServers() = 0;      // slot 12 (+0x60), guess: name (src: server.dll:0xa1640 returns 1)
    virtual float GetTickInterval() const = 0;     // slot 13 (+0x68), src: server.dll:0x3d6400 / 0x1a32a0 (reads m_flTickInterval)
    virtual void GetPlayerLimits(int& nMinPlayers, int& nMaxPlayers, int& nDefaultMaxPlayers, bool& bMultiplayer) const = 0; // slot 14 (+0x70), src: server.dll:0x3d6420 / 0x3d64a8
};

class IGameConfiguration : public ISource2ClientConfig, public ISource2ServerConfig {};

template <typename IInterface>
class CBaseAppSystem : public IInterface {};

template <typename IInterface>
class CTier0AppSystem : public CBaseAppSystem<IInterface> {};

template <typename IInterface>
class CTier1AppSystem : public CTier0AppSystem<IInterface> {
public:
    bool Connect(CreateInterfaceFn factory) {
        ConnectTier1Libraries(&factory, 1);
        return true;
    }
};

template <typename IInterface>
class CTier2AppSystem : public CTier1AppSystem<IInterface> {};

template <typename IInterface>
class CTier3AppSystem : public CTier2AppSystem<IInterface> {};

template <typename IInterface, int32_t N>
class CTier4AppSystem : public CTier3AppSystem<IInterface> {
public:
    // src: guess - Disconnect (server.dll:0x1dd6a0) reads count, entries and depth.
    CUtlVectorKV3<void*> m_vecSchemaEntries;
    int m_nSchemaConnectCount;
};

class IGameConfigCmdLine {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual const char* FindParm(const char* pszArg, const char* pszDefault = nullptr) const; // slot 3 (+0x18)
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual int32_t ParmValue(const char* pszArg, int32_t nDefaultVal) const; // slot 12 (+0x60)
};

extern "C" __declspec(dllimport) IGameConfigCmdLine* CommandLine();

struct GameConfigRule_t {
    int32_t m_nType;     // +0x00
    int32_t m_nPriority; // +0x04
    int32_t m_nFlags;    // +0x08
    uint64_t m_nLoopId;  // +0x10
    uint32_t m_nGroup;   // +0x18
    int32_t m_nSubId;    // +0x1c
    int32_t m_nStage;    // +0x20

    GameConfigRule_t(int32_t nType, int32_t nPriority, int32_t nFlags,
                     uint64_t nLoopId, uint32_t nGroup, int32_t nSubId, int32_t nStage) {
        m_nType = nType;
        m_nPriority = nPriority;
        m_nFlags = nFlags;
        m_nLoopId = nLoopId;
        m_nSubId = nSubId;
        m_nGroup = nGroup;
        m_nStage = nStage;
    }
};
static_assert(offsetof(GameConfigRule_t, m_nLoopId) == 0x10, "GameConfigRule_t::m_nLoopId");
static_assert(offsetof(GameConfigRule_t, m_nGroup) == 0x18, "GameConfigRule_t::m_nGroup");
static_assert(offsetof(GameConfigRule_t, m_nStage) == 0x20, "GameConfigRule_t::m_nStage");
static_assert(sizeof(GameConfigRule_t) == 0x28, "GameConfigRule_t size");

class IGameConfigNetSystem {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void RegisterRules(uint32_t nTag, int32_t nFlags, int32_t nCount, const GameConfigRule_t* pRules); // slot 65 (+0x208)
    virtual void v066(); virtual void v067();
    virtual void BeginRuleSetup(); // slot 68 (+0x220)
};

class IGameConfigWorldSystem {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081();
    virtual uint32_t GetWorldGroupId(uint64_t nLoopId); // slot 82 (+0x290)
};

extern void* g_pGameConfigSysA;                          // src: client.dll:0x111bbd0
extern void* g_pGameConfigSysB;                          // src: client.dll:0x111bb48
extern void GameConfigInitHelperA();                     // src: client.dll:0xc061f0
extern void GameConfigInitHelperB(int32_t a, int32_t b); // src: client.dll:0xbf9d30
extern IGameConfigNetSystem* g_pGameConfigNetSys;        // src: client.dll:0x111bd68
extern IGameConfigWorldSystem* g_pGameConfigWorldSys;    // src: client.dll:0x111bd10

#include <stdint.h>
class KeyValues;
struct GameSessionConfiguration_t;
class CSVCMsg_GameSessionConfiguration;
// guess: names. One key / value option of the configuration (0x10 bytes, client.dll:0x293b90).
struct GameConfigOption_t {
    CUtlString m_strName;  // +0x00
    CUtlString m_strValue; // +0x08
};
static_assert(sizeof(GameConfigOption_t) == 0x10, "GameConfigOption_t size");

class CGameConfiguration : public CTier4AppSystem<IGameConfiguration, 0> {
public:
    float m_flTickInterval;   // +0x30
    KeyValues* m_pBaseKeyValues; // +0x38 guess: name (str "Base_CmdKeyValues", the root key slot 21 server.dll:0x3d6e70 parses into it)

    bool Connect(CreateInterfaceFn factory);
    void Disconnect(); // vtable slot 1, src: server.dll:0x1dd6a0
    void BaseInit(); // src: client.dll:0xad96c0

    int32_t Init();
    void ComputeMaxClients(CSVCMsg_GameSessionConfiguration* pConfig); // src: str "CGameConfiguration::ComputeMaxClients", server.dll:0x3d6460, client.dll:0x292580
    bool SetGameInfo(GameSessionConfiguration_t* pConfig); // vtable slot 21, src: server.dll:0x3d6e70, client.dll:0x292f90; guess: name
    void ReleaseBaseKeyValues(); // vtable slot 22, src: client.dll:0x293160 / server.dll:0x3d7080; guess: name
    void SetupSimulationRules(uint64_t nLoopId, int32_t nUnused3, int32_t nMode);
    // vtable slot 32, client.dll:0x293b90. guess: name
    void RunCommandOptions(int32_t nOptions, const GameConfigOption_t* pOptions);
};
static_assert(offsetof(CGameConfiguration, m_flTickInterval) == 0x30, "CGameConfiguration::m_flTickInterval");
static_assert(offsetof(CGameConfiguration, m_pBaseKeyValues) == 0x38, "CGameConfiguration::m_pBaseKeyValues");
static_assert(offsetof(CGameConfiguration, m_nSchemaConnectCount) == 0x28, "schema connection depth");
