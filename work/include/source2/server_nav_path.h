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

// ---- CPathData (server.dll nav path base, sizeof 0x6028) ----
class CPathData {
public:
    virtual ~CPathData();        // slot 0 (+0x00) server.dll:0x9ec990 (scalar deleting dtor, 43 B)
    virtual void Invalidate();   // slot 1 (+0x08)

    uint8_t m_OpaquePath08[0x6000]; // +0x0008..+0x6008 // RULE-EXCEPTION: filler-member, opaque CPathData segment array before m_nSegmentCount (+0x6008)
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
