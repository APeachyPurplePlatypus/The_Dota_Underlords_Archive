#pragma once
// Shared external declarations for Source 2 server navlib triangle queries and file I/O.
// src: imp:tier0.dll!Warning;
//      server.dll:0x990fc0 (ClosestPointOnTriangle),
//      server.dll:0x1254320 (g_pFullFileSystem),
//      server.dll:0x12557a0 (vec3_origin).

#include "source2/filesystem.h"
#include "source2/mathlib_types.h"

// src: imp:tier0.dll!Warning
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

// src: server.dll:0x1254320 (g_pFullFileSystem interface used by navlib CNavMesh file I/O)
extern IFileSystem* g_pFullFileSystem;

// src: server.dll:0x990fc0 (ClosestPointOnTriangle, recorded in data/matches/server.jsonl)
extern Vector ClosestPointOnTriangle(const Vector& vPos, const Vector& v0, const Vector& v1, const Vector& v2);

// src: server.dll:0x12557a0 (.data vec3_origin global)
extern Vector vec3_origin;
