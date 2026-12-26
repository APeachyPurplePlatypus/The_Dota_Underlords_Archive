#pragma once
// src: disasm server.dll:0x9e1550, 0x9e1590, 0x9e15d0 (3 x 64 B, Track B rebinds);
//      reuses frozen navlib_volumes.h read-only (CNavMesh::m_pNavEditor @ +0x28, g_pTheNavMesh @ server.dll:0x1259f68).
// Canonical Source 2 server navigation mesh edit-flag toggle commands header.

#include <stdint.h>

#include "source2/navlib_volumes.h"

extern int32_t g_nNavEditCommandDepth; // src: server.dll:0x127eeb8

bool NavMesh_IsDedicatedOrRestricted();                                          // src: server.dll:0xbfefc0
void NavGenerationState_ToggleEditFlag(INavEditor* pEditor, int32_t nFlagBit); // src: server.dll:0x9fdb60

void CC_NavEdit_ToggleFlagBit1();
void CC_NavEdit_ToggleFlagBit3();
void CC_NavEdit_ToggleFlagBit7();
