#pragma once
// src: RTTI (.?AVCFuncWall@@, .?AVCFuncWallToggle@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CFuncWall 0x640 [1 field], CFuncWallToggle 0x640 [0 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CFuncWall / CFuncWallToggle header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_entities.h"

namespace FuncWallToggleDetail {

void FuncWallSpawn(CBaseModelEntity* pSelf, CEntityKeyValues* pKV);                 // src: server.dll:0x7f5d80
void EntitySetMoveType(CBaseEntity* pSelf, uint8_t nMoveType, uint8_t nMoveCollide);// src: server.dll:0x7d8f10
void BaseModelEntityApplySpawnKeyValues(CBaseModelEntity* pSelf, const CEntityKeyValues* pKV); // src: server.dll:0x704540; guess: name

} // namespace FuncWallToggleDetail

// ---- CFuncWall (schema server.dll.json: sizeof 0x640, 1 field, base CBaseModelEntity 0x638) ----
class CFuncWall : public CBaseModelEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x7f5d80

    int32_t m_nState;       // +0x638
    uint32_t m_nReserved63c;// +0x63c
};
static_assert(offsetof(CFuncWall, m_nState) == 0x638, "CFuncWall::m_nState");
static_assert(sizeof(CFuncWall) == 0x640, "CFuncWall size");

// ---- CFuncWallToggle (schema server.dll.json: sizeof 0x640, 0 fields, base CFuncWall 0x640) ----
class CFuncWallToggle : public CFuncWall {
public:
    void TurnOff();                    // src: server.dll:0x7f5ff0
    void TurnOn();                     // src: server.dll:0x7f6100
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x7f5fb0 (49 B)
};
static_assert(sizeof(CFuncWallToggle) == 0x640, "CFuncWallToggle size");
