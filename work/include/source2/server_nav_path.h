#pragma once
// src: RTTI (.?AVCPathData@@, .?AVCPath@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x9ec990, 0xa30e50).
// Standalone Source 2 server CPathData / CPath header.

#include <stddef.h>
#include <stdint.h>
#ifndef GAME_DLL
#define GAME_DLL
#endif
#include "server_timers.h"

class CNavArea;

// src: disasm server.dll:0xa2f0d0, 0xa2ed00, 0xa30af0 (sizeof 0x60; 256-entry segment array in CPathData).
// src: guess - field names inferred from segment copy, reset, and goal-append sequences.
struct PathSegment_t {
    int32_t m_nType;           // +0x00
    uint8_t m_nHow;            // +0x04
    Vector m_pos;              // +0x08
    CNavArea* m_pArea;         // +0x18
    int32_t m_nRouteType;      // +0x20
    Vector m_forward;          // +0x24
    float m_length;            // +0x30
    float m_distanceFromStart; // +0x34
    float m_curvature;         // +0x38
    float m_flSpeed;           // +0x3c
    Vector m_portalCenter;     // +0x40
    float m_portalHalfWidth;   // +0x4c
    bool m_bPortalValid;       // +0x50
    uint32_t m_nAreaID;        // +0x54
    uint32_t m_nConnectionID;  // +0x58
};
static_assert(sizeof(PathSegment_t) == 0x60, "PathSegment_t size");

// ---- CPathData (server.dll nav path base, sizeof 0x6028) ----
class CPathData {
public:
    virtual ~CPathData();        // slot 0 (+0x00) server.dll:0x9ec990 (scalar deleting dtor, 43 B)
    virtual void Invalidate();   // slot 1 (+0x08)

    void InsertSegment(const PathSegment_t& seg, int nIndex); // server.dll:0xa2e7d0 (1328 B)
    void RemoveSegments(int nStart, int nEnd);                // server.dll:0xa2f0d0 (371 B)
    bool OptimizeSegment(int nIndex);                         // server.dll:0xa37820 (524 B); guess: name

    PathSegment_t* GetSegment(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nSegmentCount)
            return nullptr;
        return &m_path[nIndex];
    }

    PathSegment_t m_path[256];      // +0x0008..+0x6008
    int32_t m_nSegmentCount;        // +0x6008
    int32_t m_nPathState;           // +0x600c
    bool m_bPathValid;              // +0x6010, inferred from reset
    IntervalTimer m_age;            // +0x6018, timestamp at +0x6020
};
static_assert(offsetof(CPathData, m_age) == 0x6018, "CPathData::m_age");
static_assert(offsetof(CPathData, m_nPathState) == 0x600c, "CPathData::m_nPathState");
static_assert(sizeof(CPathData) == 0x6028, "CPathData size");

class CPath;

// src: disasm server.dll:0xa3161e..0xa3163c (virtual slot 0 called at end of CPath::FinalizePath).
// guess: interface and method name.
class INavPathPostProcessor {
public:
    virtual void PostProcess(CPath* pPath, const void* pHullData) = 0; // +0x00
};

// ---- CPath (server.dll nav path, sizeof 0x6070, base CPathData 0x6028) ----
class CPath : public CPathData {
public:
    void Invalidate() override;   // slot 1, server.dll:0xa2e770
    virtual void OnPathChanged(); // src: guess - slot 2, called after invalidation

    bool ValidateOrInvalidate(bool bBypassCheck); // server.dll:0xa30e50 (45 B)
    void FinalizePath();                          // server.dll:0xa30e80 (2015 B, 11 chunks); guess: name

    // src: disasm server.dll:0x9f29a6..0x9f29ee (CPath ctor), 0xa301c0, 0xa30af0, 0xa30e80.
    uint8_t m_OpaquePath28[0x10];             // +0x6028..+0x6038 (zeroed as 2 qwords at 0x9f29ad, 0x9f29b4) // RULE-EXCEPTION: filler-member, opaque CPath fields before m_bDebugDraw (+0x6038)
    bool m_bDebugDraw;                        // +0x6038 (0 at 0x9f29bb; tested in 0xa301c0); guess: name
    const void* m_pHullData;                  // +0x6040 (0 at 0x9f29c2; read in 0xa301c0, 0xa30e80); guess: name
    float m_flMaxClimbHeight;                 // +0x6048 (1.0f at 0x9f29c9; read in 0xa301c0); guess: name
    float m_flPathScale;                      // +0x604c (1.0f at 0x9f29d3); guess: name
    float m_flMaxLength;                      // +0x6050 (0.0f at 0x9f29d3; read in 0xa30af0); guess: name
    bool m_bAllowPartial;                     // +0x6054 (0 at 0x9f29de; read in 0xa30af0); guess: name
    bool m_bAllowGoalOffMesh;                 // +0x6055 (0 at 0x9f29de; read in 0xa30af0); guess: name
    void* m_pDebugCallback;                   // +0x6058 (0 at 0x9f299f, set at 0x9f2a11; read in 0xa30af0); guess: name
    INavPathPostProcessor* m_pPostProcessor;  // +0x6060 (0 at 0x9f29e7; read in 0xa30e80); guess: name
    bool m_bHasGoal;                          // +0x6068 (0 at 0x9f29ee; read in 0xa30e50)
};
static_assert(offsetof(CPath, m_bDebugDraw) == 0x6038, "CPath::m_bDebugDraw");
static_assert(offsetof(CPath, m_pHullData) == 0x6040, "CPath::m_pHullData");
static_assert(offsetof(CPath, m_flMaxClimbHeight) == 0x6048, "CPath::m_flMaxClimbHeight");
static_assert(offsetof(CPath, m_flMaxLength) == 0x6050, "CPath::m_flMaxLength");
static_assert(offsetof(CPath, m_pPostProcessor) == 0x6060, "CPath::m_pPostProcessor");
static_assert(offsetof(CPath, m_bHasGoal) == 0x6068, "CPath::m_bHasGoal");
static_assert(sizeof(CPath) == 0x6070, "CPath size");
