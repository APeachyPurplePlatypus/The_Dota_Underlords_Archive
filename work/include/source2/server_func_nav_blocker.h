#pragma once
// src: RTTI (.?AVCFuncNavBlocker@@); schema server.dll.json (CFuncNavBlocker 0x648); data description server.dll:0x8d900;
//      public Source SDK game/server/nav_entities.cpp (BlockNav, UnblockNav).

#include "server_entities.h"

class CNavObstacleEntity;

class CFuncNavBlocker : public CBaseModelEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void UpdateOnRemove() override;                        // server.dll:0xa019b0 (173 B)

    void CreateObstacle(); // server.dll:0xa01c60 (367 B); guess: name
    void BlockNav();       // server.dll:0xa01dd0 (286 B)
    void UnblockNav();     // server.dll:0xa01ef0 (286 B)
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0xa017a0 (526 B)

    bool m_bDisabled;                // +0x638
    int m_nBlockedTeamNumber;        // +0x63c
    CNavObstacleEntity* m_pObstacle; // +0x640; guess: name, not in the schema
};
static_assert(offsetof(CFuncNavBlocker, m_pObstacle) == 0x640, "CFuncNavBlocker::m_pObstacle");
static_assert(sizeof(CFuncNavBlocker) == 0x648, "CFuncNavBlocker size");
