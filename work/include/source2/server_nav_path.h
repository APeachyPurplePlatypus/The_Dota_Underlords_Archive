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

// ---- CPath (server.dll nav path, sizeof 0x6070, base CPathData 0x6028) ----
class CPath : public CPathData {
public:
    void Invalidate() override;   // slot 1, server.dll:0xa2e770
    virtual void OnPathChanged(); // src: guess - slot 2, called after invalidation

    bool ValidateOrInvalidate(bool bBypassCheck); // server.dll:0xa30e50 (45 B)

    uint8_t m_OpaquePath28[0x40]; // +0x6028..+0x6068 // RULE-EXCEPTION: filler-member, opaque CPath fields before m_bHasGoal (+0x6068)
    bool m_bHasGoal;              // +0x6068
    uint8_t m_nAlign6069[7];      // +0x6069..+0x6070
};
static_assert(offsetof(CPath, m_bHasGoal) == 0x6068, "CPath::m_bHasGoal");
static_assert(sizeof(CPath) == 0x6070, "CPath size");
