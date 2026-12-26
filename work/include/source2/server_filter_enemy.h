#pragma once
// src: RTTI (.?AVCFilterEnemy@@ in server.dll); schema (work/schemas/server.dll.json: 0x4b8, 5 fields, base CBaseFilter).
//      The constructor expanded in the schema class operation server.dll:0x83a950 sets the two names only.
#include "server_filter_multiple.h"

class CFilterEnemy : public CBaseFilter {
public:
    CUtlSymbolLarge m_iszEnemyName;    // +0x498
    float m_flRadius;                  // +0x4a0
    float m_flOuterRadius;             // +0x4a4
    int32_t m_nMaxSquadmatesPerEnemy;  // +0x4a8
    CUtlSymbolLarge m_iszPlayerName;   // +0x4b0
};
static_assert(offsetof(CFilterEnemy, m_iszEnemyName) == 0x498, "CFilterEnemy::m_iszEnemyName");
static_assert(offsetof(CFilterEnemy, m_iszPlayerName) == 0x4b0, "CFilterEnemy::m_iszPlayerName");
static_assert(sizeof(CFilterEnemy) == 0x4b8, "CFilterEnemy size");
