#pragma once
// src: disasm server.dll:0xa38510 (ComputePathBendingGradUniform, 657 B, 3 chunks),
//             server.dll:0xa3f6e0 (DebugDrawNavPortals, 412 B, 3 chunks).
// Standalone Source 2 server navlib path-smoothing gradient and portal debug draw declarations.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/tier1/utlvector.h"
#include "source2/debug_overlay_wrappers_g14.h"

extern Vector vec3_origin;                  // src: server.dll:0x12557a0
extern IVDebugOverlay* g_pDebugOverlay;     // src: server.dll:0x12b6380
extern const ColorRGBA_t COLOR_NAV_PORTAL;  // src: server.dll:0x11faedc; guess: name

struct NavPortalLine_t { // guess: name
    Vector m_vStart; // +0x00
    Vector m_vEnd;   // +0x0c
};
static_assert(sizeof(NavPortalLine_t) == 0x18, "NavPortalLine_t size");

Vector ComputePathBendingGradUniform(int nCount, const Vector* pPoints, int i);           // server.dll:0xa38510 (657 B); guess: name
void DebugDrawNavPortals(const CUtlVector<NavPortalLine_t>* pPortals, float flDuration);  // server.dll:0xa3f6e0 (412 B); guess: name
