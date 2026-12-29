#pragma once
// src: RTTI (.?AVCNavGenerator@@ in server.dll);
//      imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!Plat_FloatTime;
//      schema (work/schemas/server.dll.json via work/include/source2/server_entities.h)
// Standalone Source 2 server CNavGenerator header (reads server_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "navlib_volumes.h"

extern "C" {
__declspec(dllimport) double Plat_FloatTime();
}

class CNavMesh;
class CNavArea;
class CNavNode;

// src: public Source SDK nav_mesh.h WalkableSeedSpot; server.dll:0x9ddb40 (sizeof 0x18)
struct WalkableSeedSpot {
    Vector pos;    // +0x00
    Vector normal; // +0x0c
};
static_assert(sizeof(WalkableSeedSpot) == 0x18, "WalkableSeedSpot size");

// src: server.dll:0xa0cdb0 (sizeof 0x4c, translation at +0x24/+0x34/+0x44, flags at +0x48); guess: struct and member names
struct NavGenSeedRegion_t {
    Vector m_vMins;             // +0x00
    Vector m_vMaxs;             // +0x0c
    float m_matTransform[3][4]; // +0x18..+0x48
    uint32_t m_nFlags;          // +0x48
};
static_assert(sizeof(NavGenSeedRegion_t) == 0x4c, "NavGenSeedRegion_t size");
static_assert(offsetof(NavGenSeedRegion_t, m_nFlags) == 0x48, "NavGenSeedRegion_t::m_nFlags");

// src: server.dll:0xa15220, 0xa17060 (4 corner CNavNode pointers per CNavArea in CNavGeneratorAAQuad); guess: name
struct NavQuadNodes_t {
    CNavNode* m_pCorner[4];
};
static_assert(sizeof(NavQuadNodes_t) == 0x20, "NavQuadNodes_t size");

class CNavGenerator {
public:
    virtual void NavGenSlot0(); virtual void NavGenSlot1(); virtual void NavGenSlot2();
    virtual void BeginGeneration(bool bFlag); // server.dll:0xa0c720 (62 B, slot 3)
    virtual void NavGenSlot4();
    virtual void OnAreaSplit(CNavArea* pOrigArea, CNavArea* pNewArea, NavDirType dir); // slot 5 (+0x28): CNavGeneratorAAQuad 0xa17060; guess: name
    virtual void NavGenSlot6(); virtual void NavGenSlot7();
    virtual void ClearDerivedData();          // slot 8 (+0x40)
    virtual void AddWalkableSeedSpot(const Vector& vPos, const Vector& vNormal); // slot 9 (+0x48); guess: name
    virtual void NavGenSlot10();
    virtual void Reset();                     // server.dll:0xa0b050 (74 B, slot 11)
    virtual void UpdateGenerationState();     // slot 12 (+0x60): 0xa10130; guess: name
    virtual void SampleWalkableSpace();       // slot 13 (+0x68): 0xa0dd80, str "Sampling walkable space..."; guess: name
    virtual void OnPreBuildAreas();           // slot 14 (+0x70): 0x95180; guess: name
    virtual void OnPostBuildAreas();          // slot 15 (+0x78): 0x95180; guess: name
    virtual void CollectPlayerStartSeeds();   // slot 16 (+0x80): 0xa0cfb0; guess: name
    virtual void BuildNavAreas();             // slot 17 (+0x88): 0xa103e0; guess: name
    virtual void MergeNavAreas();             // slot 18 (+0x90): 0xa14320; guess: name

    void RemoveJumpAreas();     // server.dll:0xa0b0a0 (499 B); public Source SDK nav_generate.cpp CNavMesh::RemoveJumpAreas
    // server.dll:0xa0cdb0 (499 B, 3 chunks); guess: name
    void AddWalkableSeedsFromRegions();
    // server.dll:0xa0cfb0 (516 B, 4 chunks); guess: name
    void AddWalkableSeedFromPlayerStart();
    // server.dll:0xa0fe60 (717 B); public Source SDK nav_generate.cpp CNavMesh::AddNode
    CNavNode* AddNode(const Vector& destPos, const Vector& normal, NavDirType dir, CNavNode* source, float obstacleHeight, float flObstacleStartDist, float flObstacleEndDist);
    // server.dll:0xa17ca0 (446 B, 5 chunks), 0xa17e60 (462 B, 3 chunks); guess: names
    void SubdivideSplitX(CNavArea* pArea, bool bSplitX, bool bSplitY, int nDepth);
    void SubdivideSplitY(CNavArea* pArea, bool bSplitX, bool bSplitY, int nDepth);

    CNavMesh* m_pNavMesh;              // +0x08 guess: name
    CUtlVector<CNavArea*>* m_pNavAreas; // +0x10 guess: name (TheNavAreas of the public SDK)
    uint64_t m_nReserved18;            // +0x18
    bool m_bActive;             // +0x20
    uint8_t m_aAlign21[3];      // +0x21..+0x24
    int32_t m_nState;           // +0x24
    CUtlVector<WalkableSeedSpot> m_walkableSeeds; // +0x28 public Source SDK nav_mesh.h; server.dll:0x9ddb40
    uint64_t m_nGenMode40;      // +0x40
    uint64_t m_nReserved48;     // +0x48
    CUtlVector<NavGenSeedRegion_t> m_vecSeedRegions; // +0x50..+0x68; guess: name
    uint64_t m_nReserved68;     // +0x68
    void* m_pGridData;          // +0x70
    float m_flStartTime;        // +0x78
    uint32_t m_nAlign7c;        // +0x7c
    uint64_t m_aReserved80[3];  // +0x80..+0x98
    void* m_pWorkBuffer;        // +0x98
};
static_assert(offsetof(CNavGenerator, m_bActive) == 0x20, "CNavGenerator::m_bActive");
static_assert(offsetof(CNavGenerator, m_nState) == 0x24, "CNavGenerator::m_nState");
static_assert(offsetof(CNavGenerator, m_walkableSeeds) == 0x28, "CNavGenerator::m_walkableSeeds");
static_assert(offsetof(CNavGenerator, m_nGenMode40) == 0x40, "CNavGenerator::m_nGenMode40");
static_assert(offsetof(CNavGenerator, m_pGridData) == 0x70, "CNavGenerator::m_pGridData");
static_assert(offsetof(CNavGenerator, m_flStartTime) == 0x78, "CNavGenerator::m_flStartTime");
static_assert(offsetof(CNavGenerator, m_pWorkBuffer) == 0x98, "CNavGenerator::m_pWorkBuffer");

// src: RTTI (.?AVCNavGeneratorAAQuad@@ in server.dll:0x9ddb40, 0x9ddd10, 0xa15220, 0xa17060)
class CNavGeneratorAAQuad : public CNavGenerator {
public:
    void OnAreaSplit(CNavArea* pOrigArea, CNavArea* pNewArea, NavDirType dir) override; // slot 5, server.dll:0xa17060 (668 B, 3 chunks); guess: name
    virtual NavQuadNodes_t* GetAreaQuad(const CNavArea* pArea);                         // slot 19 (+0x98), server.dll:0xa15220; guess: name
    bool HasAreaQuad(const CNavArea* pArea) const;                                      // server.dll:0xa15350; guess: name
    void AddWalkableSeed(const Vector& vPos, const Vector& vNormal);                    // server.dll:0x9ddb40 (434 B, 5 chunks)
};

extern float GenerationStepSize; // src: server.dll:0x1136160 (25.0f; public Source SDK nav.h)
extern float g_flNavGenProgress; // src: server.dll:0x12bde80
