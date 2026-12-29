#pragma once
// src: RTTI (.?AVCSoundOpvarSetOBBEntity@@, .?AVCSoundOpvarSetAABBEntity@@, .?AVCSoundOpvarSetPointEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CSoundOpvarSetPointEntity 0x530 [27 fields],
//              CSoundOpvarSetAABBEntity 0x598 [9 fields], CSoundOpvarSetOBBEntity 0x598);
//      reads server_entities.h read-only.
// Standalone Source 2 server CSoundOpvarSetOBBEntity header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_lerpdata.h" // SndOpEventGuid_t
#include "networkvar.h"

struct CObbMatrix3x4 {
    float m_flMatVal[3][4];
};
static_assert(sizeof(CObbMatrix3x4) == 0x30, "CObbMatrix3x4 size");

void Server_ObbAngleMatrix(const QAngle& angles, const Vector& position, CObbMatrix3x4& matrix); // src: server.dll:0xb88790
void Server_ObbVectorITransform(const Vector& in1, const void* in2, Vector& out);                // src: server.dll:0xb8f1e0
void Server_ObbVectorTransform(const Vector& in1, const void* in2, Vector& out);                 // src: server.dll:0xb8f470

struct datamap_t;
// ---- CSoundOpvarSetPointEntity (schema server.dll.json: sizeof 0x530, 27 fields, base CBaseEntity 0x440) ----
class CSoundOpvarSetPointEntity : public CBaseEntity {
public:
    CSoundOpvarSetPointEntity(); // server.dll:0x94eb60
    virtual void SetOpvarThink();                  // slot 210 (+0x690), server.dll:0x94f870; guess: name
    void Spawn(const CEntityKeyValues* pKeyValues); // slot 7, server.dll:0x94f3f0

    static datamap_t m_DataMap; // src: server.dll:0x11da680 (the map the recorded data description of CSoundOpvarSetPointEntity fills; named by its entity class info)
    CEntityOutput m_OnEnter;                  // +0x440 (40 B)
    CEntityOutput m_OnExit;                   // +0x468 (40 B)
    float m_flDistanceMin;                    // +0x490
    float m_flDistanceMax;                    // +0x494
    float m_flValSetOnDisable;                // +0x498
    bool m_bSetValueOnDisable;                // +0x49c
    bool m_bDisabled;                         // +0x49d
    bool m_bAutoDisable;                      // +0x49e
    bool m_bSetOnSpawn;                       // +0x49f
    uint64_t m_nPlayerFlagCount;              // +0x4a0
    bool* m_pPlayerFlags;                     // +0x4a8 one byte per player, cleared by Spawn; guess: name
    uint64_t m_nPlayerFlagAllocation;         // +0x4b0
    CBaseHandle m_hSource;                    // +0x4b8
    SndOpEventGuid_t m_nGUID;                 // +0x4bc
    CUtlSymbolLarge m_iszSourceEntityName;    // +0x4c8
    float m_flDistanceMapMin;                 // +0x4d0
    float m_flDistanceMapMax;                 // +0x4d4
    float m_flOcclusionRadius;                // +0x4d8
    float m_flOcclusionMin;                   // +0x4dc
    float m_flOcclusionMax;                   // +0x4e0
    int32_t m_nSimulationMode;                // +0x4e4
    int32_t m_nVisibilitySamples;             // +0x4e8
    Vector m_vDynamicProxyPoint;              // +0x4ec
    float m_flDynamicMaximumOcclusion;        // +0x4f8
    CBaseHandle m_hDynamicEntity;             // +0x4fc
    int64_t m_iszDynamicEntityName;           // +0x500
    uint64_t m_flPathingDistanceNormFactor;   // +0x508
    // src: str "InputSetStackName" / "InputSetOperatorName" / "InputSetOpvarName" (class data description server.dll:0x94dc80);
    //      each pools the input text and stores it through the networked setter (compare, notify 0x510 / 0x518 / 0x520, store).
    typedef CSoundOpvarSetPointEntity ThisClass;
    void InputSetStackName(inputdata_t& inputdata);    // server.dll:0x94f620
    void InputSetOperatorName(inputdata_t& inputdata); // server.dll:0x94f6c0
    void InputSetOpvarName(inputdata_t& inputdata);    // server.dll:0x94f760
    void InputSetSourceEntity(inputdata_t& inputdata); // server.dll:0x94f4c0
    CNetworkVar(CUtlSymbolLarge, m_iszStackName);                   // +0x510
    CNetworkVar(CUtlSymbolLarge, m_iszOperatorName);                // +0x518
    CNetworkVar(CUtlSymbolLarge, m_iszOpvarName);                   // +0x520
    int64_t m_iOpvarIndex;                    // +0x528
};
static_assert(offsetof(CSoundOpvarSetPointEntity, m_flDistanceMin) == 0x490, "m_flDistanceMin");
static_assert(offsetof(CSoundOpvarSetPointEntity, m_hSource) == 0x4b8, "m_hSource");
static_assert(offsetof(CSoundOpvarSetPointEntity, m_vDynamicProxyPoint) == 0x4ec, "m_vDynamicProxyPoint");
static_assert(sizeof(CSoundOpvarSetPointEntity) == 0x530, "CSoundOpvarSetPointEntity size");

// ---- CSoundOpvarSetAABBEntity (schema server.dll.json: sizeof 0x598, 9 fields, base CSoundOpvarSetPointEntity 0x530) ----
class CSoundOpvarSetAABBEntity : public CSoundOpvarSetPointEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues); // slot 7, server.dll:0x950bf0
    virtual bool TestPointInAABB(const Vector& vPoint, const Vector& vMins, const Vector& vMaxs);                                   // slot 211 (+0x698), server.dll:0x950d90; guess: name
    virtual Vector CalcClosestPointOnAABB(const Vector& vPoint, const Vector& vMins, const Vector& vMaxs);                          // slot 212 (+0x6a0), server.dll:0x950db0; guess: name
    virtual float CalcDistanceFromAABBEdge(const Vector& vPoint, const Vector& vMins, const Vector& vMaxs);                         // slot 213 (+0x6a8), server.dll:0x950de0; guess: name
    virtual void ComputeWorldSpaceBox(const Vector& vLocalMins, const Vector& vLocalMaxs, Vector& vWorldMins, Vector& vWorldMaxs);  // slot 214 (+0x6b0), server.dll:0x87c370; guess: name
    virtual QAngle GetBoxAngles();                                                                                                  // slot 215 (+0x6b8), server.dll:0x437d90; guess: name

    Vector m_vDistanceInnerMins; // +0x530
    Vector m_vDistanceInnerMaxs; // +0x53c
    Vector m_vDistanceOuterMins; // +0x548
    Vector m_vDistanceOuterMaxs; // +0x554
    int32_t m_nAABBDirection;    // +0x560
    Vector m_vInnerMins;         // +0x564
    Vector m_vInnerMaxs;         // +0x570
    Vector m_vOuterMins;         // +0x57c
    Vector m_vOuterMaxs;         // +0x588
    int32_t m_nOuterMaxsExtra;   // +0x594
};
static_assert(offsetof(CSoundOpvarSetAABBEntity, m_nAABBDirection) == 0x560, "m_nAABBDirection");
static_assert(offsetof(CSoundOpvarSetAABBEntity, m_vOuterMaxs) == 0x588, "m_vOuterMaxs");
static_assert(sizeof(CSoundOpvarSetAABBEntity) == 0x598, "CSoundOpvarSetAABBEntity size");

// ---- CSoundOpvarSetOBBEntity (schema server.dll.json: sizeof 0x598, base CSoundOpvarSetAABBEntity 0x598) ----
class CSoundOpvarSetOBBEntity : public CSoundOpvarSetAABBEntity {
public:
    bool IsPointInBox(const Vector& vPoint, const Vector& vMins, const Vector& vMaxs);       // server.dll:0x951550 (199 B, slot 211)
    Vector GetClosestPointOnBox(const Vector& vPoint, const Vector& vMins, const Vector& vMaxs); // server.dll:0x951620 (198 B, slot 212)
    float GetDistanceFromBoxEdge(const Vector& vPoint, const Vector& vMins, const Vector& vMaxs); // server.dll:0x9516f0 (393 B, slot 213)
    QAngle GetAbsAnglesCopy();                                                                // server.dll:0x7c4900 (63 B, slot 215)
};
static_assert(sizeof(CSoundOpvarSetOBBEntity) == 0x598, "CSoundOpvarSetOBBEntity size");
