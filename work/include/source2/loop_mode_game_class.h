#pragma once
// The class of game/shared/loopmodegame.cpp with its members; the same layout in both modules.
// src: RTTI .?AVCLoopModeGame@@ (vtables server.dll:0xef1c28 and, for +0x10, 0xef1be8, client.dll:0xe59500 and 0xe59550; bases
//      CLoopModeBase, ILoopMode, ILoopModeGameSharedState), .?AV?$CLoopModeFactory@VCLoopModeGame@@@@
// source2/loopmodegame.h describes the same class for other functions without its members; do not include both.
#include <stddef.h>
#include <stdint.h>

#include "concommand_member_accessor.h"
#include "entity_common.h"
#include "mathlib/vector4d.h"
#include "render_attributes.h"

extern int LOG_LOOPMODE_GAME; // src: server.dll:0x127ebec, client.dll:0x115ac8c, the general channel of the module; guess: name

class IWorldSession {
public:
    virtual void AddRef(const char* pszContext) = 0;                       // slot 0 (+0x00, str "++CLoopModeGame::SetWorldSession")
    virtual void Release(const char* pszContext) = 0;                      // slot 1 (+0x08, str "--CLoopModeGame::~CLoopModeGame")
    virtual int GetWorldGroupId() const = 0;                               // slot 2 (+0x10) guess: name
    virtual void* GetWorld() = 0;                                          // slot 3 (+0x18) guess: name
    virtual void Activate(void* pEvent, void* pContext, bool bServer) = 0; // slot 4 (+0x20, server.dll:0x761683) guess: name
};

class IResourceManifestPrerequisite {
public:
    virtual ~IResourceManifestPrerequisite() {}
    virtual void Init() = 0;    // slot 1 (+0x08)
    virtual void Release() = 0; // slot 2 (+0x10)
};

class ILoopMode {
public:
    virtual bool LoopInit(void* pKeyValues, void* pRegistry) = 0;
    virtual void LoopShutdown() = 0;
    virtual void LoopActivate(void* pEvent, void* pContext) = 0;
    virtual void LoopDeactivate(void* pEvent, void* pContext) = 0;
    virtual void RegisterEventMapInternal(void* pEventMap, int nFlags) = 0;
    virtual bool IsDebugLoopMode() const = 0;
    virtual void AddViewsToSceneSystem(void* pWorld, void* pLayer, void* pCamera, void* pView) = 0;
    virtual bool AllowClientSimulation() const = 0;
};

class CLoopModeBase : public ILoopMode {
public:
    CLoopModeBase() : m_pPrerequisiteRegistry(nullptr) {}

    void* m_pPrerequisiteRegistry; // +0x08 (src: server.dll:0x767e8d, 0x760f99)
};
static_assert(sizeof(CLoopModeBase) == 0x10, "CLoopModeBase size");

class ILoopModeGameSharedState {
public:
    virtual IWorldSession* GetWorldSession() const = 0;
    virtual int GetGameMode() const = 0;
    virtual bool ReceivedServerInfo(void* pInfo, void* pManifest) = 0;
    virtual bool IsBackgroundMap() const = 0;
    virtual void SetViewportRect(const float* pRect) = 0;
    virtual bool IsPaused() const = 0;
    virtual bool IsSinglePlayer() const = 0;
};
static_assert(sizeof(ILoopModeGameSharedState) == 0x08, "ILoopModeGameSharedState size");

extern ILoopModeGameSharedState* g_pLoopModeGameSharedState; // src: server.dll:0x12b3878, client.dll:0x118dae0

class CLoopModeGame : public CLoopModeBase, public ILoopModeGameSharedState {
public:
    CLoopModeGame();           // expanded in the factory

    bool LoopInit(void* pKeyValues, void* pRegistry) override;
    void LoopShutdown() override;
    void LoopActivate(void* pEvent, void* pContext) override;
    void LoopDeactivate(void* pEvent, void* pContext) override;
    void RegisterEventMapInternal(void* pEventMap, int nFlags) override;
    bool IsDebugLoopMode() const override;
    void AddViewsToSceneSystem(void* pWorld, void* pLayer, void* pCamera, void* pView) override;
    bool AllowClientSimulation() const override;

    // slot 8, the first after the interface: the destructor stores no vtable of a base class, so none declares one
    virtual ~CLoopModeGame(); // server.dll:0x75fe70, client.dll:0x73a080 (260 B, scalar deleting destructor)

    IWorldSession* GetWorldSession() const override;
    int GetGameMode() const override;
    bool ReceivedServerInfo(void* pInfo, void* pManifest) override;
    bool IsBackgroundMap() const override;
    void SetViewportRect(const float* pRect) override;
    bool IsPaused() const override;
    bool IsSinglePlayer() const override;

    void PrintSpawnGroups(const CCommandContext& context, const CCommand& args); // src: server.dll:0x762000, client.dll:0x73ca90; guess: name

    void* m_pLoopModeContext;                                      // +0x18 not set by the constructor; guess: name
    CConCommandMemberAccessor<CLoopModeGame> m_PrintGroupsCommand; // +0x20 str "groups", "cl_groups"
    IWorldSession* m_pWorldSession;                                // +0xb8 str "--CLoopModeGame::SetWorldSession"
    int32_t m_nGameMode;                                           // +0xc0 1=dedicated, 2=remoteclient, 3=listenserver
    bool m_bNoLoadMap;                                             // +0xc4 !loadmap
    bool m_bBackgroundMap;                                         // +0xc5
    bool m_bActivated;                                             // +0xc6
    bool m_bPaused;                                                // +0xc7
    bool m_bSinglePlayer;                                          // +0xc8
    bool m_bHasLoadedMap;                                          // +0xc9
    CRenderAttributes m_RenderAttributes;                          // +0xd0..+0x460
    int32_t m_nWorldGroupId;                                       // +0x460
    IResourceManifestPrerequisite* m_pManifestPrerequisite;        // +0x468
    Vector4D m_vecViewportRect;                                    // +0x470
    void* m_pSpawnGroupMgr;                                        // +0x480
    int32_t m_nInitStage;                                          // +0x488
    void* m_pSceneViewHelper;                                      // +0x490
};
static_assert(offsetof(CLoopModeGame, m_PrintGroupsCommand) == 0x20, "CLoopModeGame::m_PrintGroupsCommand");
static_assert(offsetof(CLoopModeGame, m_pWorldSession) == 0xb8, "CLoopModeGame::m_pWorldSession");
static_assert(offsetof(CLoopModeGame, m_RenderAttributes) == 0xd0, "CLoopModeGame::m_RenderAttributes");
static_assert(offsetof(CLoopModeGame, m_pManifestPrerequisite) == 0x468, "CLoopModeGame::m_pManifestPrerequisite");
static_assert(sizeof(CLoopModeGame) == 0x4a0, "CLoopModeGame size");

class ILoopModeServiceFactory;

template <class T>
class CLoopModeFactory {
public:
    virtual bool StaticInit(ILoopModeServiceFactory* pFactory); // server.dll:0x768090, client.dll:0x778110
    virtual void StaticShutdown();                              // server.dll:0x768020, client.dll:0x7780a0
    virtual ILoopMode* CreateLoopMode() { return new T; }       // server.dll:0x767e60, client.dll:0x777ee0
};
