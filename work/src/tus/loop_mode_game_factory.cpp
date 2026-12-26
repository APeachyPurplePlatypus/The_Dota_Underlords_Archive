// game/shared/loopmodegame.cpp: the constructor (expanded in the factory) and the destructor of CLoopModeGame.
// src: str "groups" / "cl_groups", "SV" / "CL", "Show status of all spawn groups.", "%s:  CLoopModeGame constructed\n", "%s:  CLoopModeGame destructed\n"
// Built as a link: the shipped code loads the log channel before the constructor's stores, which the compiler does only when it
// knows that nobody takes the channel's address.
#define SOURCE2_NO_GLOBAL_DELETE // the destructor calls the sized operator delete, server.dll:0xb7f090, client.dll:0xacbeb0
#include "source2/loop_mode_game_class.h"

#ifdef CLIENT_DLL
#define LOOPMODE_SIDE_NAME "CL"
#define PRINT_GROUPS_COMMAND "cl_groups"
#else
#define LOOPMODE_SIDE_NAME "SV"
#define PRINT_GROUPS_COMMAND "groups"
#endif

CLoopModeGame::CLoopModeGame()
    : m_PrintGroupsCommand(this, PRINT_GROUPS_COMMAND, &CLoopModeGame::PrintSpawnGroups, "Show status of all spawn groups."),
      m_pWorldSession(nullptr),
      m_nGameMode(0),
      m_bNoLoadMap(false),
      m_bBackgroundMap(false),
      m_bActivated(false),
      m_bPaused(false),
      m_bSinglePlayer(false),
      m_bHasLoadedMap(false),
      m_nWorldGroupId(0),
      m_pManifestPrerequisite(nullptr),
      m_vecViewportRect(vec4_origin),
      m_pSpawnGroupMgr(nullptr),
      m_nInitStage(0),
      m_pSceneViewHelper(nullptr) {
    if (LoggingSystem_IsChannelEnabled(LOG_LOOPMODE_GAME, LS_MESSAGE)) {
        LoggingSystem_Log(LOG_LOOPMODE_GAME, LS_MESSAGE, "%s:  CLoopModeGame constructed\n", LOOPMODE_SIDE_NAME);
    }
    g_pLoopModeGameSharedState = this;
}

// server.dll:0x75fe70, client.dll:0x73a080
CLoopModeGame::~CLoopModeGame() {
    g_pLoopModeGameSharedState = nullptr;
    if (m_pWorldSession) {
        m_pWorldSession->Release("--CLoopModeGame::~CLoopModeGame");
        m_pWorldSession = nullptr;
    }
    if (m_pManifestPrerequisite) {
        m_pManifestPrerequisite->Release();
        m_pManifestPrerequisite = nullptr;
    }
    if (LoggingSystem_IsChannelEnabled(LOG_LOOPMODE_GAME, LS_MESSAGE)) {
        LoggingSystem_Log(LOG_LOOPMODE_GAME, LS_MESSAGE, "%s:  CLoopModeGame destructed\n", LOOPMODE_SIDE_NAME);
    }
}

// server.dll:0x767e60, client.dll:0x777ee0
template ILoopMode* CLoopModeFactory<CLoopModeGame>::CreateLoopMode();
