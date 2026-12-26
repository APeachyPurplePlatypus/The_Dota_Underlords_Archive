// src: str "CNavGameSystem::PreSpawnGroupLoad (%s)\n";
//      RTTI (.?AVCNavGameSystem@@);
//      server.dll:0xa03c30 (504 B, 5 chunks) + server.dll:0xa42de0 (378 B, CUtlRBTree::Insert)
// Reconstructed Source 2 LTCG Unity Group: game/server/nav_mesh/nav_gamesystem.cpp
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/GL /Ob3 /d2OptimizeMagicStatics- /fp:fast`).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <stddef.h>
#include <stdint.h>

#include "source2/server_nav_gamesystem.h"
#include "source2/tier1/convar.h"
#include "source2/mathlib_types.h"
#include "utlrbtree_insert_mode.h"

struct CNavPreSpawnGroupLoadEvent { // src: server.dll:0xa03c30 event arg layout (+0x00 map, +0x08 lump, +0x14 handle)
    const char* m_pszMapName;
    const char* m_pszEntityLumpName;
    uint32_t m_nFlags;
    uint32_t m_hSpawnGroup;
};

class ISpawnGroupNav { // src: guess: interface returned by CSpawnGroupMgrNav::FindSpawnGroup (slots 0, 4)
public:
    virtual const char* GetMapName() const = 0;         // slot 0 (+0x00)
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual const matrix3x4_t& GetWorldOffset() const = 0; // slot 4 (+0x20)
};

struct SpawnGroupEntryNav { // src: guess: CSpawnGroupMgrNav map entry wrapper
    ISpawnGroupNav* m_pSpawnGroup;
};

class CSpawnGroupMgrNav { // src: server.dll:0xa03d14..0xa03d93
public:
    SpawnGroupEntryNav* FindSpawnGroup(uint32_t hSpawnGroup);
    const char* GetSpawnGroupMapName(uint32_t hSpawnGroup) {
        SpawnGroupEntryNav* p = FindSpawnGroup(hSpawnGroup);
        return p ? p->m_pSpawnGroup->GetMapName() : "";
    }
    const matrix3x4_t& GetSpawnGroupTransform(uint32_t hSpawnGroup) {
        SpawnGroupEntryNav* p = FindSpawnGroup(hSpawnGroup);
        return p ? p->m_pSpawnGroup->GetWorldOffset() : g_matIdentity;
    }
    static const matrix3x4_t g_matIdentity;
};

struct CNavGlobalVars { // src: server.dll:0xa03d00 gpGlobals->mapname at +0x38
    uint64_t m_aReserved[7];
    const char* mapname;
};

class CNavMesh { // src: navlib
public:
    void ShiftAllAreas(const Vector& offset);
};

class INavMeshListener { // src: server.dll:0xa03dc0..0xa03ddf vslot 0 callback
public:
    virtual void OnNavMeshLoaded() = 0;
};

struct NavListenerRegistry { // src: server.dll:0xa03dc0 count at +0x04, entries at +0x10
    uint32_t m_nReserved00;
    int m_nCount;
    uint64_t m_nReserved08;
    INavMeshListener* m_pList[16];
};

extern ConVar g_NavDisable;
extern CNavGlobalVars* gpGlobals;
extern CSpawnGroupMgrNav* g_pSpawnGroupMgr;
extern CNavMesh* g_pTheNavMesh;
extern NavListenerRegistry g_NavListeners;

extern CNavMesh* NavLoadFromDisk(const char* pszMapName, CNavMesh* (*pfnFactory)());
extern void SetCurrentNavMesh(CNavMesh* pMesh);

CSpawnGroupMgrNav** const g_ppSpawnGroupMgrSlot = &g_pSpawnGroupMgr;

struct NavEntryInit { // src: server.dll:0xa03cb8 8-byte allocation zero-init
    CNavMesh* m_pNavMesh;
    NavEntryInit() : m_pNavMesh(nullptr) {}
    static void* operator new(size_t n) { return g_pMemAlloc->Alloc(n); }
};

inline void MatrixGetColumn(const matrix3x4_t& in, int col, Vector& out) {
    out = Vector(in[0][col], in[1][col], in[2][col]);
}

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::Insert(const T& insert, int nMode) {
    return static_cast<CUtlRBTreeInsertable<T, I, L, M>*>(this)->Insert(insert, nMode);
}

void CNavGameSystem::PreSpawnGroupLoad(const CNavPreSpawnGroupLoadEvent* pEvent) { // src: server.dll:0xa03c30 (504 B, 5 chunks)
    if (LoggingSystem_IsChannelEnabled(g_LogChannelNav, LS_MESSAGE)) {
        const char* pszName = pEvent->m_pszMapName ? pEvent->m_pszMapName : "";
        LoggingSystem_Log(g_LogChannelNav, LS_MESSAGE, "CNavGameSystem::PreSpawnGroupLoad (%s)\n", pszName);
    }
    if (!pEvent->m_pszMapName || !*pEvent->m_pszMapName)
        return;
    if (pEvent->m_pszEntityLumpName && *pEvent->m_pszEntityLumpName)
        return;

    NavMeshSpawnGroupEntry_t* pEntry = reinterpret_cast<NavMeshSpawnGroupEntry_t*>(new NavEntryInit());
    m_mapSpawnGroupNavMeshes.Insert(pEvent->m_hSpawnGroup, pEntry);

    if (g_NavDisable.GetBool())
        return;

    CNavMesh* pOldNavMesh = g_pTheNavMesh;
    const char* pszOldMapName = gpGlobals->mapname;
    uint32_t hSpawnGroup = pEvent->m_hSpawnGroup;
    const char* pszMap = g_pSpawnGroupMgr->GetSpawnGroupMapName(hSpawnGroup);
    gpGlobals->mapname = pszMap;

    CNavMesh* pNewMesh = NavLoadFromDisk(pszMap, &NavMeshFactory);
    if (pNewMesh) {
        pEntry->m_pNavMesh = pNewMesh;
        Vector vOrigin;
        MatrixGetColumn(g_pSpawnGroupMgr->GetSpawnGroupTransform(hSpawnGroup), 3, vOrigin);
        pNewMesh->ShiftAllAreas(vOrigin);
        for (int i = 0; i < g_NavListeners.m_nCount; ++i) {
            g_NavListeners.m_pList[i]->OnNavMeshLoaded();
        }
    } else {
        pEntry->m_pNavMesh = m_pDefaultNavMesh;
    }
    SetCurrentNavMesh(pOldNavMesh);
    gpGlobals->mapname = pszOldMapName;
}
