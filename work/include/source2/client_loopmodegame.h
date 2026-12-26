#pragma once
// The client's CLoopModeGame with all its members. The class is the one of work/src/tus/client_loopmodegame_dtor.cpp; the flags are named
// after the fields of CSVCMsg_GameSessionConfiguration that client.dll:0x73b820 copies into them.
// src: RTTI .?AVCLoopModeGame@@, .?AVCLoopModeBase@@, .?AVILoopMode@@, .?AVILoopModeGameSharedState@@ (vtables client.dll:0xe59500, 0xe59550),
#include <stddef.h>
#include <stdint.h>

#include "concommand_member_accessor.h"
#include "render_attributes.h"
#include "resource_manifest_prerequisite.h"
#include "world_group_id.h"

class CSVCMsg_GameSessionConfiguration; // networkbasetypes.proto

class IRenderingPipeline; // guess: name

// What a world group is drawn with. guess: class name
class IWorldGroupRenderer {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0;
    virtual void v05() = 0; virtual void v06() = 0;
    virtual void ResetToneMapping(float flScale) = 0; // slot 7 (+0x38) guess: name, from the public SDK's LevelInitPreEntity
};

class IWorldSession {
public:
    virtual void AddRef(const char* pszContext) = 0;  // slot 0 (+0x00), str "++CLoopModeGame::SetWorldSession"
    virtual void Release(const char* pszContext) = 0; // slot 1 (+0x08), str "--CLoopModeGame::SetWorldSession"
    virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void SetRenderingPipelines(IRenderingPipeline* pGame, IRenderingPipeline* pSecond) = 0; // slot 8 (+0x40) guess: name
    virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual IWorldGroupRenderer* GetWorldGroupRenderer(WorldGroupId_t worldGroupId) = 0; // slot 14 (+0x70) guess: name
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0;
    virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void SetSceneListener(void* pListener) = 0; // slot 34 (+0x110) guess: name; null at client.dll:0x73b921
};

// Both are looked up by token when the loop starts (client.dll:0x73a2a6, 0x73a2c2). guess: names
extern IRenderingPipeline* g_pGameRenderingPipeline;   // src: client.dll:0x11420a0, token of "game"
extern IRenderingPipeline* g_pSecondRenderingPipeline; // src: client.dll:0x11420a8, token 0xee14975d

class __declspec(novtable) ILoopMode {
public:
    virtual bool LoopInit(void* pKeyValues, void* pRegistry) = 0;
    virtual void LoopShutdown() = 0;
    virtual void LoopActivate(void* pEvent, void* pContext) = 0;
    virtual void LoopDeactivate(void* pEvent, void* pContext) = 0;
    virtual void RegisterEventMapInternal(void* pEventMap, int nFlags) = 0;
    virtual bool IsDebugLoopMode() const = 0;
    virtual void AddViewsToSceneSystem(void* pWorld, void* pLayer, void* pCamera, void* pView) = 0;
    virtual bool AllowClientSimulation() const = 0;
    virtual ~ILoopMode() {} // slot 8 (+0x40)
};

class __declspec(novtable) CLoopModeBase : public ILoopMode {
public:
    ~CLoopModeBase() override {}
    void* m_pPrerequisiteRegistry; // +0x08 (src: client.dll:0x777f0d)
};
static_assert(sizeof(CLoopModeBase) == 0x10, "CLoopModeBase size");

class ILoopModeGameSharedState {
public:
    virtual IWorldSession* GetWorldSession() const = 0;
    virtual int GetGameMode() const = 0;
    virtual bool ReceivedServerInfo(const CSVCMsg_GameSessionConfiguration& config, IPrerequisiteRegistry* pRegistry) = 0;
    virtual bool IsHeadless() const = 0;
    virtual void SetViewportRect(const float* pRect) = 0;
    virtual bool IsBackgroundMap() const = 0;
    virtual bool IsTransition() const = 0;
};
static_assert(sizeof(ILoopModeGameSharedState) == 0x08, "ILoopModeGameSharedState size");

extern ILoopModeGameSharedState* g_pLoopModeGameSharedState; // src: client.dll:0x118dae0

class CLoopModeGame : public CLoopModeBase, public ILoopModeGameSharedState {
public:
    CLoopModeGame();
    ~CLoopModeGame() override; // src: client.dll:0x73a080 (260 B, scalar deleting dtor)
    bool ReceivedServerInfo(const CSVCMsg_GameSessionConfiguration& config, IPrerequisiteRegistry* pRegistry) override; // src: client.dll:0x73b820

    void SetWorldSession(IWorldSession* pWorldSession); // name: str at client.dll:0xe5a980

    void* m_pLoopModeContext;                                      // +0x18 src: guess - base state before m_PrintGroupsCommand
    CConCommandMemberAccessor<CLoopModeGame> m_PrintGroupsCommand; // +0x20 str "cl_groups"
    IWorldSession* m_pWorldSession;                                // +0xb8 str "--CLoopModeGame::SetWorldSession"
    int32_t m_nGameMode;                                           // +0xc0 1=dedicated, 2=remoteclient, 3=listenserver
    bool m_bNoLoadMap;                                             // +0xc4 !loadmap
    bool m_bHeadless;                                              // +0xc5 is_headless
    bool m_bActivated;                                             // +0xc6
    bool m_bBackgroundMap;                                         // +0xc7 is_background_map
    bool m_bTransition;                                            // +0xc8 is_transition
    bool m_bHasLoadedMap;                                          // +0xc9
    CRenderAttributes m_RenderAttributes;                          // +0xd0..+0x460
    int32_t m_nWorldGroupId;                                       // +0x460
    CResourceManifestPrerequisite* m_pManifestPrerequisite;        // +0x468
    float m_flViewportRect[4];                                     // +0x470
    void* m_pSpawnGroupMgr;                                        // +0x480
    int32_t m_nInitStage;                                          // +0x488
    void* m_pSceneViewHelper;                                      // +0x490
};
static_assert(sizeof(CConCommandMemberAccessor<CLoopModeGame>) == 0x98, "CConCommandMemberAccessor<CLoopModeGame> size");
static_assert(offsetof(CLoopModeGame, m_PrintGroupsCommand) == 0x20, "CLoopModeGame::m_PrintGroupsCommand");
static_assert(offsetof(CLoopModeGame, m_pWorldSession) == 0xb8, "CLoopModeGame::m_pWorldSession");
static_assert(offsetof(CLoopModeGame, m_RenderAttributes) == 0xd0, "CLoopModeGame::m_RenderAttributes");
static_assert(offsetof(CLoopModeGame, m_pManifestPrerequisite) == 0x468, "CLoopModeGame::m_pManifestPrerequisite");
static_assert(sizeof(CLoopModeGame) == 0x4a0, "CLoopModeGame size");
