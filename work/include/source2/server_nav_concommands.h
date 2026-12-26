#pragma once
// src: str (18 server.dll nav_* ConCommands: 0x9dfa00..0xa18030, 18 rows / 1,813 B;
//           "ERROR: Navigation Mesh load failed.\n", "Needs a hull\n",
//           "Navigation map '%s' saved.\n", "ERROR: Cannot save navigation map '%s'.\n",
//           "Ambiguous\n", "Current place set to '%s'\n", "force", "quit\n");
//      imp (tier0.dll!Msg, tier0.dll!V_atoi, tier0.dll!V_stricmp_fast);
//      reads frozen client_command_args.h & server_entities.h read-only.
// Standalone Source 2 server navigation mesh ConCommand handlers header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_command_args.h"
#include "source2/server_entities.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
extern "C" __declspec(dllimport) int V_atoi(const char* pStr);
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2);
extern "C" int atoi(const char* pStr);

// src: RTTI (type descriptors server.dll:0x1217190 .?AVCNavGeneratorBase@@, 0x1217160 .?AVCNavGeneratorAAQuad@@)
class CNavGeneratorBase {
public:
    virtual void Ng00();
    virtual void Ng01();
    virtual void Generate(bool bIncremental); // slot 2 (+0x10)
    virtual void Analyze(bool bQuick);        // slot 3 (+0x18)
    virtual void Ng04();
    virtual void Ng05();
    virtual void Ng06();
    virtual void Ng07();
    virtual void ClearWalkableMarks();        // slot 8 (+0x40)
};

// src: RTTI class hierarchy at server.dll:0xfac868
class CNavGenerator : public CNavGeneratorBase {};
class CNavGeneratorAAQuad : public CNavGenerator {
public:
    void SimplifySelectedAreas(); // src: server.dll:0xa14960; guess: name (public Source SDK nav_simplify.cpp CNavMesh::SimplifySelectedAreas)
};

namespace ServerNavCmdDetail {

struct CNavDragConVar {
    void SetValue(int32_t nValue); // src: server.dll:0xbdc3d0
};

using INavMeshGenerator = CNavGeneratorBase;

class INavEngineServer {
public:
    virtual void En00(); virtual void En01(); virtual void En02(); virtual void En03();
    virtual void En04(); virtual void En05(); virtual void En06(); virtual void En07();
    virtual void En08(); virtual void En09(); virtual void En10(); virtual void En11();
    virtual void En12(); virtual void En13(); virtual void En14(); virtual void En15();
    virtual void En16(); virtual void En17(); virtual void En18(); virtual void En19();
    virtual bool IsDedicatedServer(); // slot 20 (+0xa0): public Source SDK eiface.h name (server.dll:0x9e2a62)
    virtual void En21(); virtual void En22(); virtual void En23();
    virtual void En24(); virtual void En25(); virtual void En26(); virtual void En27();
    virtual void En28(); virtual void En29(); virtual void En30(); virtual void En31();
    virtual void En32(); virtual void En33(); virtual void En34();
    virtual void ServerCommand(const char* pszCmd); // slot 35 (+0x118)
};

class CNavAreaRef;

// The place names of the nav mesh. src: public Source SDK 2013 game/server/nav_file.cpp (members of CNavMesh there)
struct CNavPlaceDirectory {
    uint32_t FindPlaceByName(const char* pszName);  // src: server.dll:0xbbeb20
    const char* PlaceToName(uint32_t nPlace);       // src: server.dll:0xbbede0
    uint32_t NameToPlace(const char* pszName) const; // public SDK CNavMesh::NameToPlace; expanded in server.dll:0xbbee00
    void PrintPlace(uint32_t nPlace);               // src: server.dll:0xbbee00; frozen name (public SDK CNavMesh::PrintAllPlaces)

    const char** m_placeName; // +0x00
    uint32_t m_placeCount;    // +0x08
};

struct CNavMeshHost;

struct CNavEditorContext {
    virtual ~CNavEditorContext();
    void CommandDelete();                  // src: server.dll:0x9f6b20
    void CommandDeleteMarked();            // src: server.dll:0x9f70d0
    void CommandDeleteAllHull(int32_t n);  // src: server.dll:0x9f72a0
    void CommandSelectBlockedAreas();      // src: server.dll:0x9f8c00
    void CommandMarkWalkable();            // src: server.dll:0x9ff5e0
    void CommandNavTogglePlaceMode();      // src: server.dll:0x9fdd70 (public SDK CNavMesh name)

    // src: public Source SDK nav_mesh.h EditModeType / CNavMesh::IsEditMode (server.dll:0x9e1a7b compares m_nEditMode with 1)
    enum { PLACE_PAINTING = 1 };
    bool IsEditMode(uint32_t nMode) const { return m_nEditMode == nMode; }

    CNavMeshHost* m_pMesh;                 // +0x08
    uint32_t m_nEditorFlags10;             // +0x10
    uint32_t m_nEditMode;                  // +0x14
    uint32_t m_aEditorFields18[7];         // +0x18..+0x34
    uint32_t m_nCurrentPlace;              // +0x34
    uint64_t m_aEditorFields38[3];         // +0x38..+0x50
    CNavAreaRef* m_pMarkedArea;            // +0x50
    uint64_t m_aEditorFields58[27];        // +0x58..+0x130
    bool m_bIsSelecting;                   // +0x130
    bool m_bIsDeselecting;                 // +0x131
    uint16_t m_nSelectFlags;               // +0x132
    int32_t m_nDragVolumeMaxZ;             // +0x134
    int32_t m_nDragVolumeMinZ;             // +0x138
};
static_assert(offsetof(CNavEditorContext, m_pMesh) == 0x08, "CNavEditorContext::m_pMesh");
static_assert(offsetof(CNavEditorContext, m_nEditMode) == 0x14, "CNavEditorContext::m_nEditMode");
static_assert(offsetof(CNavEditorContext, m_nCurrentPlace) == 0x34, "CNavEditorContext::m_nCurrentPlace");
static_assert(offsetof(CNavEditorContext, m_pMarkedArea) == 0x50, "CNavEditorContext::m_pMarkedArea");
static_assert(offsetof(CNavEditorContext, m_bIsSelecting) == 0x130, "CNavEditorContext::m_bIsSelecting");
static_assert(offsetof(CNavEditorContext, m_nDragVolumeMaxZ) == 0x134, "CNavEditorContext::m_nDragVolumeMaxZ");
static_assert(offsetof(CNavEditorContext, m_nDragVolumeMinZ) == 0x138, "CNavEditorContext::m_nDragVolumeMinZ");

struct CNavMeshHost {
    bool Save(const char* pszMapName);               // src: server.dll:0xbc4a20
    const char* GetFilename(const char* pszMapName); // src: server.dll:0xbbfd10

    void* m_pNavSlots[5];                  // +0x00..+0x28
    CNavEditorContext* m_pEditor;          // +0x28
    void* m_pNavAux30;                     // +0x30
    INavMeshGenerator* m_pGen;             // +0x38
    uint64_t m_aNavFields40[5];            // +0x40..+0x68
    int32_t m_nSelectedCount;              // +0x68
    uint32_t m_nSelectedReserved;          // +0x6c
    CNavAreaRef** m_ppSelectedAreas;       // +0x70
    uint64_t m_nSelectedCap78;             // +0x78
    CNavPlaceDirectory m_PlaceDir;         // +0x80
    uint8_t m_aPlaceBytes[0x61];           // +0x90..+0xf1
    bool m_bIsAnalyzed;                    // +0xf1
};
static_assert(offsetof(CNavMeshHost, m_pEditor) == 0x28, "CNavMeshHost::m_pEditor");
static_assert(offsetof(CNavMeshHost, m_pGen) == 0x38, "CNavMeshHost::m_pGen");
static_assert(offsetof(CNavMeshHost, m_nSelectedCount) == 0x68, "CNavMeshHost::m_nSelectedCount");
static_assert(offsetof(CNavMeshHost, m_ppSelectedAreas) == 0x70, "CNavMeshHost::m_ppSelectedAreas");
static_assert(offsetof(CNavMeshHost, m_PlaceDir) == 0x80, "CNavMeshHost::m_PlaceDir");
static_assert(offsetof(CNavMeshHost, m_bIsAnalyzed) == 0xf1, "CNavMeshHost::m_bIsAnalyzed");

struct CNavSubdivideContext {
    void SubdivideArea(CNavAreaRef* pArea, bool bSplitX, bool bSplitY, int32_t nDepth); // src: server.dll:0xa17ca0

    int32_t m_nDepth;      // +0x00
    CNavMeshHost* m_pMesh; // +0x08
};
static_assert(offsetof(CNavSubdivideContext, m_pMesh) == 0x08, "CNavSubdivideContext::m_pMesh");

extern int32_t g_nCommandClientIndex;         // src: server.dll:0x127eeb8
extern CNavMeshHost* g_pNavMesh;              // src: server.dll:0x1259f68
extern ConVar* g_pNavEditConVar;              // src: server.dll:0x1290df8
extern void* g_pNavGameRules;                 // src: server.dll:0x126e700
extern CGlobalVarsBase* g_pNavGlobals;        // src: server.dll:0x125e630
extern INavEngineServer* g_pNavEngineServer;  // src: server.dll:0x12b5fb8
extern CNavDragConVar g_NavDragVolumeMaxZ;    // src: server.dll:0x1291930
extern CNavDragConVar g_NavDragVolumeMinZ;    // src: server.dll:0x12919c0

bool IsDedicatedServer();                                           // src: server.dll:0xbfefc0
void NavEnsureReadyForEdit();                                       // src: server.dll:0xa04210
void NavLoadFromDisk(const char* pszMapName, void (*pfnCallback)());// src: server.dll:0xbbf350
void NavOnLoadComplete();                                           // src: server.dll:0xa18ae0

// forceinline: server.dll:0x9dfa00..0xa18030 inlines UTIL_IsCommandIssuedByServerAdmin into every nav_* handler
static __forceinline bool IsCommandIssuedByServerAdmin() {
    int32_t nPlayerIndex = g_nCommandClientIndex + 1;
    if (IsDedicatedServer() && nPlayerIndex > 0) {
        return false;
    }
    if (nPlayerIndex > 1) {
        return false;
    }
    return true;
}

} // namespace ServerNavCmdDetail

void CC_Nav_Delete(const CCommandContext& ctx, const CCommand& args);                // server.dll:0x9dfa00 (72 B)
void CC_Nav_DeleteMarked(const CCommandContext& ctx, const CCommand& args);          // server.dll:0x9dfa50 (72 B)
void CC_Nav_DeleteAllHull(const CCommandContext& ctx, const CCommand& args);         // server.dll:0x9dfaa0 (123 B)
void CC_Nav_RaiseDragVolumeMax(const CCommandContext& ctx, const CCommand& args);    // server.dll:0x9e0b90 (79 B)
void CC_Nav_LowerDragVolumeMax(const CCommandContext& ctx, const CCommand& args);    // server.dll:0x9e0be0 (86 B)
void CC_Nav_RaiseDragVolumeMin(const CCommandContext& ctx, const CCommand& args);    // server.dll:0x9e0c40 (86 B)
void CC_Nav_LowerDragVolumeMin(const CCommandContext& ctx, const CCommand& args);    // server.dll:0x9e0ca0 (79 B)
void CC_Nav_SelectBlockedAreas(const CCommandContext& ctx, const CCommand& args);    // server.dll:0x9e1080 (72 B)
void CC_Nav_Save(const CCommandContext& ctx, const CCommand& args);                  // server.dll:0x9e1650 (148 B)
void CC_Nav_Load(const CCommandContext& ctx, const CCommand& args);                  // server.dll:0x9e16f0 (90 B)
void CC_Nav_UsePlace(const CCommandContext& ctx, const CCommand& args);              // server.dll:0x9e1920 (206 B)
void CC_Nav_Generate(const CCommandContext& ctx, const CCommand& args);              // server.dll:0x9e1e00 (83 B)
void CC_Nav_GenerateIncremental(const CCommandContext& ctx, const CCommand& args);   // server.dll:0x9e1e60 (83 B)
void CC_Nav_Analyze(const CCommandContext& ctx, const CCommand& args);               // server.dll:0x9e1ec0 (96 B)
void CC_Nav_AnalyzeScripted(const CCommandContext& ctx, const CCommand& args);       // server.dll:0x9e1f20 (197 B)
void CC_Nav_MarkWalkable(const CCommandContext& ctx, const CCommand& args);          // server.dll:0x9e1ff0 (84 B)
void CC_Nav_ClearWalkableMarks(const CCommandContext& ctx, const CCommand& args);    // server.dll:0x9e2050 (66 B)
void CC_Nav_Subdivide(const CCommandContext& ctx, const CCommand& args);             // server.dll:0xa18030 (200 B)
