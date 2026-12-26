#pragma once
// src: RTTI (.?AVCCommentarySystem@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CCommentarySystem 0x80 [14 fields]);
//      str ("playing_commentary", "maps/%s_commentary.txt");
//      imp (tier0.dll!V_snprintf);
//      reads server_entities.h read-only.
// Standalone Source 2 server CCommentarySystem header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}

class ICommentaryGameEvent;

class ICommentaryGameEventManager {
public:
    virtual void Em0(); virtual void Em1(); virtual void Em2(); virtual void Em3();
    virtual void Em4(); virtual void Em5();
    virtual ICommentaryGameEvent* CreateEvent(const char* pszName, bool bForce, void* pCookie); // slot 6 (+0x30)
    virtual void Em7();
    virtual bool FireEventClientSide(ICommentaryGameEvent* pEvent); // slot 8 (+0x40)
};

class ICommentaryEngineServer {
public:
    virtual void Es0(); virtual void Es1(); virtual void Es2(); virtual void Es3(); virtual void Es4();
    virtual void Es5(); virtual void Es6(); virtual void Es7(); virtual void Es8(); virtual void Es9();
    virtual void Es10(); virtual void Es11(); virtual void Es12(); virtual void Es13(); virtual void Es14();
    virtual void Es15(); virtual void Es16(); virtual void Es17(); virtual void Es18(); virtual void Es19();
    virtual void Es20(); virtual void Es21(); virtual void Es22(); virtual void Es23(); virtual void Es24();
    virtual void Es25(); virtual void Es26(); virtual void Es27(); virtual void Es28(); virtual void Es29();
    virtual void Es30(); virtual void Es31(); virtual void Es32(); virtual void Es33(); virtual void Es34();
    virtual void Es35(); virtual void Es36(); virtual void Es37(); virtual void Es38(); virtual void Es39();
    virtual void Es40(); virtual void Es41(); virtual void Es42(); virtual void Es43(); virtual void Es44();
    virtual void Es45(); virtual void Es46(); virtual void Es47(); virtual void Es48(); virtual void Es49();
    virtual void Es50(); virtual void Es51(); virtual void Es52(); virtual void Es53(); virtual void Es54();
    virtual void Es55(); virtual void Es56(); virtual void Es57(); virtual void Es58(); virtual void Es59();
    virtual void Es60(); virtual void Es61(); virtual void Es62(); virtual void Es63(); virtual void Es64();
    virtual void Es65();
    virtual int32_t IsInCommentaryMode(); // slot 66 (+0x210)
};

class ICommentaryFileSystemInner {
public:
    virtual void Fs0(); virtual void Fs1(); virtual void Fs2(); virtual void Fs3(); virtual void Fs4();
    virtual void Fs5(); virtual void Fs6(); virtual void Fs7(); virtual void Fs8(); virtual void Fs9();
    virtual bool FileExists(const char* pszFileName, const char* pPathID); // slot 10 (+0x50)
};

class CCommentaryFileSystemOuter {
public:
    virtual ~CCommentaryFileSystemOuter();
    ICommentaryFileSystemInner m_BaseFileSystem; // +0x08
};

class ICommentaryConVarSetter {
public:
    virtual void Cv0();
    virtual void SetValueInt(int32_t nValue); // slot 1 (+0x08)
    virtual void Cv2();
    virtual void SetValue(const char* pszValue); // slot 3 (+0x18) src: server.dll:0x80ca79
};

struct CCommentaryCheatConVar {
    void* m_pHead00;                      // +0x00
    uint64_t m_nField08;                  // +0x08
    uint64_t m_nField10;                  // +0x10
    uint64_t m_nField18;                  // +0x18
    uint64_t m_nField20;                  // +0x20
    uint64_t m_nField28;                  // +0x28
    ICommentaryConVarSetter m_Setter;     // +0x30
    ConVar* m_pParent;                    // +0x38
};
static_assert(offsetof(CCommentaryCheatConVar, m_Setter) == 0x30, "CCommentaryCheatConVar::m_Setter");
static_assert(offsetof(CCommentaryCheatConVar, m_pParent) == 0x38, "CCommentaryCheatConVar::m_pParent");

struct CCommentaryConVarRef {
    void SetValue(int32_t nValue); // src: server.dll:0xbdc3d0
};

extern bool g_bInCommentaryMode;                           // src: server.dll:0x12b4308
extern ConVar* g_pCommentaryConVar;                        // src: server.dll:0x1281328
extern ConVar* g_pCommentaryFirstrunConVar;                // src: server.dll:0x12813b8
extern CCommentaryConVarRef g_CommentaryAvailableConVar;   // src: server.dll:0x1281290
extern CCommentaryCheatConVar* g_pSvCheatsConVar;          // src: server.dll:0x12b5660
extern ICommentaryGameEventManager* g_pCommentaryEventMgr; // src: server.dll:0x12b3870
extern ICommentaryEngineServer* g_pCommentaryEngineServer; // src: server.dll:0x12b5fb8
extern CCommentaryFileSystemOuter* g_pCommentaryFileSys;   // src: server.dll:0x12b5f90

// ---- CCommentarySystem (schema server.dll.json: sizeof 0x80, 14 fields) ----
class CCommentarySystem : public CAutoGameSystem {
public:
    CCommentarySystem();
    ~CCommentarySystem() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;

    virtual void v39();
    virtual void v40();
    virtual datamap_t* GetDataDescMap(); // src: guess - slot 41 supplies ReadAll at server.dll:0x810646

    void InitCommentary();         // src: server.dll:0x80b8c0
    void JumpToNextNode(CBasePlayer* pPlayer); // server.dll:0x80cab0; SDK commentarysystem.cpp name; the link dropped the player
    void ShutDownCommentary();     // src: server.dll:0x80c790; SDK commentarysystem.cpp name
    void SetCommentaryMode(bool bCommentaryMode); // expanded in the convar callback server.dll:0x80d2c0; SDK commentarysystem.cpp name
    void LevelInitPostEntity();    // server.dll:0x80abd0 (126 B)
    void LevelInitPreEntity();     // server.dll:0x80a660 (231 B)
    void OnRestore();              // slot 32, server.dll:0x80ca00 (171 B); SDK commentarysystem.cpp name

    uint32_t m_nSystemFlags;               // +0x10
    uint32_t m_afPlayersLastButtons;       // +0x14
    int32_t m_iCommentaryNodeCount;        // +0x18
    bool m_bCommentaryConvarsChanging;     // +0x1c
    alignas(4) int32_t m_iClearPressedButtons; // +0x20
    bool m_bCommentaryEnabledMidGame;      // +0x24
    alignas(4) float m_flNextTeleportTime; // +0x28
    int32_t m_iTeleportStage;              // +0x2c
    bool m_bCheatState;                    // +0x30
    bool m_bIsFirstSpawnGroupToLoad;       // +0x31
    alignas(8) void* m_pkvSavedModifications; // +0x38
    // src: guess - ConVar records use a 0x180 stride (server.dll:0x80b6c5).
    // Restore reads +0x100 (0x80c947), reapply reads +0x80 (0x80ca67).
    struct SavedModification {
        char m_szName[128];
        char m_szCommentaryValue[128];
        char m_szOriginalValue[128];
    };
    static_assert(sizeof(SavedModification) == 0x180, "SavedModification size");
    CUtlVector<SavedModification> m_SavedModifications;   // +0x40
    CUtlVector<CBaseHandle> m_hSpawnedEntities;      // +0x58..+0x70
    CBaseHandle m_hCurrentNode;            // +0x70
    CBaseHandle m_hActiveCommentaryNode;   // +0x74
    CBaseHandle m_hLastCommentaryNode;     // +0x78
};
static_assert(offsetof(CCommentarySystem, m_afPlayersLastButtons) == 0x14, "CCommentarySystem::m_afPlayersLastButtons");
static_assert(offsetof(CCommentarySystem, m_bCommentaryConvarsChanging) == 0x1c, "CCommentarySystem::m_bCommentaryConvarsChanging");
static_assert(offsetof(CCommentarySystem, m_bCommentaryEnabledMidGame) == 0x24, "CCommentarySystem::m_bCommentaryEnabledMidGame");
static_assert(offsetof(CCommentarySystem, m_bCheatState) == 0x30, "CCommentarySystem::m_bCheatState");
static_assert(offsetof(CCommentarySystem, m_bIsFirstSpawnGroupToLoad) == 0x31, "CCommentarySystem::m_bIsFirstSpawnGroupToLoad");
static_assert(offsetof(CCommentarySystem, m_pkvSavedModifications) == 0x38, "CCommentarySystem::m_pkvSavedModifications");
static_assert(offsetof(CCommentarySystem, m_hSpawnedEntities) == 0x58, "CCommentarySystem::m_hSpawnedEntities");
static_assert(offsetof(CCommentarySystem, m_hCurrentNode) == 0x70, "CCommentarySystem::m_hCurrentNode");
static_assert(offsetof(CCommentarySystem, m_hLastCommentaryNode) == 0x78, "CCommentarySystem::m_hLastCommentaryNode");
static_assert(sizeof(CCommentarySystem) == 0x80, "CCommentarySystem size");

// The global convar callback that records the modified convars (SDK commentarysystem.cpp name). src: server.dll:0x80d3f0
void CV_GlobalChange_Commentary(ConVar* pConVar, const char* pszOldString, float flOldValue);

extern CCommentarySystem* g_pCommentarySystem; // server.dll:0x126e618
extern CCommentaryConVarRef g_CommentaryFirstrunConVar; // server.dll:0x12813b0
