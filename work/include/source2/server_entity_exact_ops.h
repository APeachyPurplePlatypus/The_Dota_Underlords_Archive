#pragma once
// src: RTTI (.?AVCBaseEntity@@, .?AVCBaseModelEntity@@, .?AVCTeam@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via frozen server_entities.h read-only:
//              CBaseEntity::{m_iHealth +0x200, m_iMaxHealth +0x204, m_iTeamNum +0x23f, m_fEffects +0x320},
//              CBaseModelEntity::{m_nRenderMode +0x448, m_clrRender +0x44b},
//              CTeam::{m_iScore +0x470, m_iRoundsWon +0x474}).
// Standalone Source 2 server entity exact-refs networked field setters header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"

class CBaseEntityFieldOps : public CBaseEntity {
public:
    void SetTeamNum(int nTeam);      // server.dll:0x0a2440 (67 B, exact-refs)
    void SetMaxHealth(int nHealth);  // server.dll:0x7e0680 (66 B, exact-refs)
};
static_assert(sizeof(CBaseEntityFieldOps) == sizeof(CBaseEntity), "CBaseEntityFieldOps size");

class CBaseModelEntityFieldOps : public CBaseModelEntity {
public:
    void SetRenderMode(int nMode);   // server.dll:0x435370 (67 B, exact-refs)
    void SetRenderAlpha(int nAlpha); // server.dll:0x435450 (67 B, exact-refs)
};
static_assert(sizeof(CBaseModelEntityFieldOps) == sizeof(CBaseModelEntity), "CBaseModelEntityFieldOps size");

class CTeamFieldOps : public CTeam {
public:
    void SetRoundsWon(int32_t nRounds); // server.dll:0x96b710 (66 B, exact-refs)
    void IncrementRoundsWon();          // server.dll:0x96b760 (69 B, exact-refs)
    void AddScore(int32_t nPoints);     // server.dll:0x96c1e0 (69 B, exact-refs)
    void SetScore(int32_t nScore);      // server.dll:0x96c230 (66 B, exact-refs)
};
static_assert(sizeof(CTeamFieldOps) == sizeof(CTeam), "CTeamFieldOps size");
