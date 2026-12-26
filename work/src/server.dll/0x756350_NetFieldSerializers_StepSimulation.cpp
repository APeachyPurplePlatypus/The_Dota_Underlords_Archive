// src: str "gameSceneNodeStepSimulationOriginSerializer" (server.dll:0x756520), "gameSceneNodeStepSimulationAnglesSerializer"
//      (0x756660),
//      "cellx" .. "cellz" (0x756720, 0x7567b0, 0x756840), "posx" .. "posz" (0x756900, 0x756990, 0x756a20); public Source SDK game/server/baseentity.cpp CBaseEntity::UseStepSimulationNetworkOrigin / ...Angles
#include <stdlib.h>

#include "source2/network_field_serializer_proxies.h"
#include "source2/server_entities.h"
#include "source2/server_entity_index_lookup.h"
#include "source2/server_step_simulation.h"

extern int g_nLogChannel_1253a4c; // src: server.dll:0x1253a4c; guess: placeholder name, the channel's real name is unknown

// The current time, 0 before the globals exist. guess: name; the same null test is expanded in client.dll:0x83add2
inline float GetCurrentTime() {
    const CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// The step data of an entity that moves in steps. guess: name
inline const StepSimulationData* GetStepSimulationData(const CBaseEntity* pEntity) {
    if (!pEntity || pEntity->m_MoveType != MOVETYPE_STEP)
        return nullptr;
    return static_cast<const StepSimulationData*>(GetEntityDataObject(pEntity->m_pEntity, STEPSIMULATION));
}

// guess: the cell argument, which the public SDK does not have
inline bool UseStepSimulationNetworkOrigin(const CBaseEntity* pEntity, Vector& vecOut, uint16_t (&cells)[3]) {
    const StepSimulationData* pStep = GetStepSimulationData(pEntity);
    if (!pStep || !pStep->m_bOriginChanged)
        return false;
    vecOut = pStep->m_vecOrigin;
    cells[0] = pStep->m_cellX;
    cells[1] = pStep->m_cellY;
    cells[2] = pStep->m_cellZ;
    if (static_cast<const CGameSceneNode*>(pStep->m_pSceneNode)->m_bDebugAbsOriginChanges
        && LoggingSystem_IsChannelEnabled(g_nLogChannel_1253a4c, LS_WARNING)) {
        LoggingSystem_Log(g_nLogChannel_1253a4c, LS_WARNING, "%s:  %d:%f - step simulation networking the origin as ( %8.3f, %8.3f, %8.3f )\n",
                          "SV", gpGlobals->m_nTickCount, GetCurrentTime(), vecOut.x, vecOut.y, vecOut.z);
    }
    return true;
}

inline bool UseStepSimulationNetworkAngles(const CBaseEntity* pEntity, QAngle& angOut) {
    const StepSimulationData* pStep = GetStepSimulationData(pEntity);
    if (!pStep || !pStep->m_bAnglesChanged)
        return false;
    angOut = pStep->m_angRotation;
    return true;
}

// server.dll:0x756350
int GetStepSimulationOrigin(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    const CGameSceneNode* pNode = static_cast<const CGameSceneNode*>(pContext->m_pSource);
    Vector vecOrigin = pNode->m_vecOrigin.m_vecValue;
    uint16_t cells[3];
    UseStepSimulationNetworkOrigin(static_cast<const CBaseEntity*>(pNode->m_pOwner), vecOrigin, cells);
    pOut->SetFloat3(vecOrigin.x, vecOrigin.y, vecOrigin.z);
    return 1;
}

// server.dll:0x7565b0
int GetStepSimulationAngles(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    const CGameSceneNode* pNode = static_cast<const CGameSceneNode*>(pContext->m_pSource);
    QAngle angRotation = pNode->m_angRotation;
    UseStepSimulationNetworkAngles(static_cast<const CBaseEntity*>(pNode->m_pOwner), angRotation);
    pOut->SetFloat3(angRotation.x, angRotation.y, angRotation.z);
    return 1;
}

// The origin is sent as three cell numbers plus the position inside the cell.
enum { CELL_WIDTH = 1024, CELL_BASE = 16 };

// The position inside the cell, kept in the range that is sent. guess: name
inline float PositionInCell(float flWorld, int nCell) {
    float flInCell;
    int nCellOrigin = abs((nCell - CELL_BASE) * CELL_WIDTH);
    if (flWorld < 0.0f)
        flInCell = flWorld + nCellOrigin;
    else
        flInCell = flWorld - nCellOrigin;
    float flMax = 1024.0f;
    if (flInCell <= flMax)
        flMax = (flInCell > 0.0f) ? flInCell : 0.0f;
    return flMax;
}

// server.dll:0x769890
int GetOriginCellX(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    const CNetworkOriginCellCoordQuantizedVector* pOrigin = static_cast<const CNetworkOriginCellCoordQuantizedVector*>(pContext->m_pSource);
    uint16_t cells[3] = { pOrigin->m_cellX, pOrigin->m_cellY, pOrigin->m_cellZ };
    Vector vecOrigin = pOrigin->m_vecValue;
    UseStepSimulationNetworkOrigin(EntityByIndex(&g_pWorldEntitySystem->m_EntityList, pContext->m_nEntityIndex), vecOrigin, cells);
    pOut->SetInteger(cells[0]);
    return 1;
}

// server.dll:0x768d80
int GetOriginPosX(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    const CNetworkOriginCellCoordQuantizedVector* pOrigin = static_cast<const CNetworkOriginCellCoordQuantizedVector*>(pContext->m_pSource);
    uint16_t cells[3] = { pOrigin->m_cellX, pOrigin->m_cellY, pOrigin->m_cellZ };
    Vector vecOrigin = pOrigin->m_vecValue;
    UseStepSimulationNetworkOrigin(EntityByIndex(&g_pWorldEntitySystem->m_EntityList, pContext->m_nEntityIndex), vecOrigin, cells);
    pOut->SetFloat(PositionInCell(vecOrigin.x, cells[0]));
    return 1;
}

// server.dll:0x7695f0
int GetOriginCellY(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    const CNetworkOriginCellCoordQuantizedVector* pOrigin = static_cast<const CNetworkOriginCellCoordQuantizedVector*>(pContext->m_pSource);
    uint16_t cells[3] = { pOrigin->m_cellX, pOrigin->m_cellY, pOrigin->m_cellZ };
    Vector vecOrigin = pOrigin->m_vecValue;
    UseStepSimulationNetworkOrigin(EntityByIndex(&g_pWorldEntitySystem->m_EntityList, pContext->m_nEntityIndex), vecOrigin, cells);
    pOut->SetInteger(cells[1]);
    return 1;
}

// server.dll:0x768ae0
int GetOriginPosY(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    const CNetworkOriginCellCoordQuantizedVector* pOrigin = static_cast<const CNetworkOriginCellCoordQuantizedVector*>(pContext->m_pSource);
    uint16_t cells[3] = { pOrigin->m_cellX, pOrigin->m_cellY, pOrigin->m_cellZ };
    Vector vecOrigin = pOrigin->m_vecValue;
    UseStepSimulationNetworkOrigin(EntityByIndex(&g_pWorldEntitySystem->m_EntityList, pContext->m_nEntityIndex), vecOrigin, cells);
    pOut->SetFloat(PositionInCell(vecOrigin.y, cells[1]));
    return 1;
}

// server.dll:0x769340
int GetOriginCellZ(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    const CNetworkOriginCellCoordQuantizedVector* pOrigin = static_cast<const CNetworkOriginCellCoordQuantizedVector*>(pContext->m_pSource);
    uint16_t cells[3] = { pOrigin->m_cellX, pOrigin->m_cellY, pOrigin->m_cellZ };
    Vector vecOrigin = pOrigin->m_vecValue;
    UseStepSimulationNetworkOrigin(EntityByIndex(&g_pWorldEntitySystem->m_EntityList, pContext->m_nEntityIndex), vecOrigin, cells);
    pOut->SetInteger(cells[2]);
    return 1;
}

// server.dll:0x768840
int GetOriginPosZ(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    const CNetworkOriginCellCoordQuantizedVector* pOrigin = static_cast<const CNetworkOriginCellCoordQuantizedVector*>(pContext->m_pSource);
    uint16_t cells[3] = { pOrigin->m_cellX, pOrigin->m_cellY, pOrigin->m_cellZ };
    Vector vecOrigin = pOrigin->m_vecValue;
    UseStepSimulationNetworkOrigin(EntityByIndex(&g_pWorldEntitySystem->m_EntityList, pContext->m_nEntityIndex), vecOrigin, cells);
    pOut->SetFloat(PositionInCell(vecOrigin.z, cells[2]));
    return 1;
}
