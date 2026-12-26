#pragma once
// src: RTTI (.?AVCNavVolumeBreadthFirstSearch@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CNavVolumeBreadthFirstSearch 0xc0 [2 fields]);
//      imp (vstdlib.dll!RandomInt);
//      reads client_entities.h & tier1_containers.h read-only.
// Standalone Source 2 server CNavVolumeBreadthFirstSearch engine header.

#include <stddef.h>
#include <stdint.h>

#include <functional>

#include "client_entities.h"

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iMinVal, int32_t iMaxVal);

class CNavArea; // navlib_volumes.h
class CNavMesh; // navlib_volumes.h
class IPathCost; // server_path_cost_recorder.h

// ---- CNavVolumeBreadthFirstSearch (schema server.dll.json: sizeof 0xc0, 2 fields) ----
class CNavVolumeBreadthFirstSearch {
public:
    virtual void Bfs0(); virtual void Bfs1(); virtual void Bfs2(); virtual void Bfs3();
    virtual void Bfs4();
    virtual void ForAllAreas(std::function<void(CNavArea&)> func); // slot 5 (+0x28): server.dll:0xa55fa0 (168 B) guess: name; the argument register holds the area pointer itself, so the parameter is a reference
    virtual void Bfs6(); virtual void Bfs7();
    virtual void Bfs8(); virtual void Bfs9();
    virtual void DebugDraw(float flDuration); // slot 10 (+0x50)
    virtual void PerformSearch();             // slot 11 (+0x58): server.dll:0xa563a0 (477 B)

    void FindStartArea();                         // server.dll:0xa56270 (293 B) guess: name

    void* GetRandomFoundArea();                   // server.dll:0xa55f00 (73 B)
    CUtlVector<void*>* GetFoundAreas();           // server.dll:0xa55f50 (69 B)

    CNavMesh* m_pMesh;             // +0x08 as CNavVolume (navlib_volumes.h)
    int32_t m_nHull;               // +0x10 the hull of the search; CNavVolume::m_nFlags there
    int32_t m_nMaxAreas;           // +0x14 CNavVolume::m_nSearchLimit there
    int32_t m_nDebugLevel;         // +0x18
    uint8_t m_Opaque1c[0x5c];      // +0x1c..+0x78 // RULE-EXCEPTION: filler-member, opaque CNavVolumeAll base fields between +0x1c and m_bSearched (+0x78)
    bool m_bSearched;              // +0x78
    CUtlVector<void*> m_FoundAreas;// +0x80..+0x98
    void* m_pReserved98;           // +0x98 not read by the functions of this class
    IPathCost* m_pPathCost;        // +0xa0 replaces the cost of the search when it is set. guess: name
    Vector m_vStartPos;            // +0xa8
    float m_flSearchDist;          // +0xb4
    CNavArea* m_pStartArea;        // +0xb8 the area nearest to m_vStartPos (server.dll:0xa56270). guess: name
};
static_assert(offsetof(CNavVolumeBreadthFirstSearch, m_nDebugLevel) == 0x18, "m_nDebugLevel");
static_assert(offsetof(CNavVolumeBreadthFirstSearch, m_bSearched) == 0x78, "m_bSearched");
static_assert(offsetof(CNavVolumeBreadthFirstSearch, m_FoundAreas) == 0x80, "m_FoundAreas");
static_assert(offsetof(CNavVolumeBreadthFirstSearch, m_vStartPos) == 0xa8, "m_vStartPos");
static_assert(sizeof(CNavVolumeBreadthFirstSearch) == 0xc0, "CNavVolumeBreadthFirstSearch size");
