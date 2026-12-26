#pragma once
// src: RTTI (`.?AVCLoopModeGame@@`, `.?AV?$CLoopModeFactory@VCLoopModeGame@@@@`,
//            `.?AVCLoopModeGameHostBase@@`, `.?AV?$CLoopModeFactory@VCLoopModeGameHostDAC@@@@`);
//      str `"CLoopModeGame::StaticInit-start"`, `"CLoopModeGame::InitAllSystems()"`,
//          `"CBaseTempEntity::StaticInitTempEnts()"`, `"CLoopModeGame::StaticInit-finish"`,
//          `"AddViewsToSceneSystem"`, `"Client Rendering"`;
//      imp:tier0.dll!COM_TimestampedLog, tier0.dll!g_VProfCurrentProfile,
//          tier0.dll!?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z, tier0.dll!?ExitScope@CVProfile@@QEAAXXZ;
//      verified against server.dll, client.dll, and host.dll on canonical MSVC 14.29.30037 --profile valve (0 extra flags).
// Reconstructed Source 2 CLoopModeGame / CLoopModeFactory / CLoopModeGameHostBase header.

#include "base_temp_entity_list_node.h"
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/entity_common.h"

extern "C" {
__declspec(dllimport) void COM_TimestampedLog(const char* pszFmt, ...);
}

// src: public/tier0/vprof.h + imp:tier0.dll!g_VProfCurrentProfile (+0x1020 m_nEnabled verified in server.dll:0x761e80)
struct CVProfNodeState {
    const char* m_pszName;
    int m_nCurCalls;
    int m_nPrevCalls;
    int m_nRecursions;
    int m_nBudgetGroupID;
    int64_t m_CurTime;
    int64_t m_PrevTime;
    int64_t m_TotalTime;
    int64_t m_PeakTime;
    void* m_pParent;
    void* m_pChild;
    void* m_pSibling;
    int64_t m_CurTimeLessChildren;
    int64_t m_PrevTimeLessChildren;
    int64_t m_TotalTimeLessChildren;
    int64_t m_L2CacheMisses;
};
static_assert(sizeof(CVProfNodeState) == 0x70, "CVProfNodeState size");

struct CVProfBudgetGroupEntry {
    const char* m_pName;
    int m_BudgetFlags;
    int m_nReserved;
};
static_assert(sizeof(CVProfBudgetGroupEntry) == 0x10, "CVProfBudgetGroupEntry size");

class CVProfile {
public:
    CVProfNodeState m_Root;                         // +0x0000..+0x0070
    CVProfNodeState* m_pCurNode;                    // +0x0070
    int m_nFrames;                                  // +0x0078
    int m_nBudgetGroupNames;                        // +0x007c
    CVProfBudgetGroupEntry m_BudgetGroups[250];     // +0x0080..+0x1020
    int m_nEnabled;                                 // +0x1020

    __declspec(dllimport) void EnterScope(const char* pszName, int nDetailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int nBudgetFlags);
    __declspec(dllimport) void ExitScope();
};
static_assert(offsetof(CVProfile, m_nEnabled) == 0x1020, "CVProfile::m_nEnabled offset");
extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

struct CGameSystemShutdownList {
    void ShutdownAllSystems();
};
extern CGameSystemShutdownList g_GameSystemShutdownList;
extern int g_nGameSystemShutdownCount;
extern uint16_t* g_pGameSystemShutdownOrder;
extern IGameSystem** g_pGameSystemArray;
extern bool InitAllGameSystems();

class ILoopModeServiceFactory {
public:
    virtual void* CreateInterface(const char* pName) = 0;
};

// src: RTTI CLoopModeGame::AddViewsToSceneSystem (server.dll:0x761e80, 108 B, exact-refs)
struct SceneViewResult_t {
    uint64_t m_nFirst;
    uint64_t m_nSecond;
};

struct EventPreDataUpdate_t; // client: client_entities.h
struct EventClientPreSimulate_t;   // schema (work/src/host.dll/0x1eeb50_EngineEvent_SchemaClassOps.cpp)
struct EventClientPauseSimulate_t;

class CLoopModeGame {
public:
    // src: mac552 __PRETTY_FUNCTION__ "void CLoopModeGame::OnPreDataUpdate(const EventPreDataUpdate_t &)" (client.dll:0x73c720)
    void OnPreDataUpdate(const EventPreDataUpdate_t& msg);
    // src: str "CLoopModeGame::OnClientPreSimulate", "CLoopModeGame::OnClientPauseSimulate", registered with these two functions in
    //      client.dll:0x73993d (the name follows the function in each registration)
    void OnClientPreSimulate(const EventClientPreSimulate_t& msg);     // client.dll:0x73cb20
    void OnClientPauseSimulate(const EventClientPauseSimulate_t& msg); // client.dll:0x73cab0
    SceneViewResult_t AddViewsToSceneSystem(void* pWorld, void* pLayer, void* pCamera, void* pView, const SceneViewResult_t& inResult);

    // The members of the client class are listed in source2/loop_mode_game_class.h.
    uint8_t m_Unlisted00[0xc9];     // +0x00 // RULE-EXCEPTION: filler-member, the two vptrs, the console command and the map state
    bool m_bClientSimulationPaused; // +0xc9 guess: name; set by OnClientPauseSimulate, cleared by OnClientPreSimulate
};

// src: RTTI CLoopModeGameHostBase (host.dll:0x1e47b0 ShutdownHost) & CLoopModeGameHostDAC (host.dll:0x1e4820 CreateLoopMode)
class IResourceManifestPrerequisite {
public:
    virtual void v0() = 0;
    virtual void Init() = 0;
    virtual void Release() = 0;
};

class CLoopModeGameHostBase {
public:
    virtual ~CLoopModeGameHostBase() {}
    virtual void ShutdownHost(); // src: host.dll:0x1e47b0 (38 B, exact-refs)

    IResourceManifestPrerequisite* m_pPrereq; // +0x08
};

class CLoopModeGameHostDAC : public CLoopModeGameHostBase {
public:
    CLoopModeGameHostDAC() { m_pPrereq = nullptr; }
    void* m_pHostData; // +0x10
};
static_assert(sizeof(CLoopModeGameHostDAC) == 0x18, "CLoopModeGameHostDAC size");

template <typename T>
class CLoopModeFactory {
public:
    virtual bool StaticInit(ILoopModeServiceFactory* pFactory);
    virtual void StaticShutdown();
    virtual T* CreateLoopMode();
};
