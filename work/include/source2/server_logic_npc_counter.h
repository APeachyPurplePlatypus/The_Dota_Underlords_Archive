#pragma once
// src: RTTI (.?AVCLogicNPCCounter@@, .?AVCLogicNPCCounterAABB@@, .?AVCLogicNPCCounterOBB@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicNPCCounter 0x780 [48 fields], CLogicNPCCounterAABB 0x7b0 [4 fields], CLogicNPCCounterOBB 0x7b0 [0 fields], base CBaseEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CLogicNPCCounter hierarchy header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_entities.h"

namespace LogicNPCCounterDetail {

struct CTransformMatrix3x4 {
    float m[3][4];
};
static_assert(sizeof(CTransformMatrix3x4) == 0x30, "CTransformMatrix3x4 size");

void BaseEntitySpawn(CBaseEntity* pSelf, CEntityKeyValues* pKV); // src: server.dll:0x7d94a0
void NPCCounterThinkThunk();                                     // src: server.dll:0x892af4
void AngleMatrix(const QAngle* pAngles, const Vector* pPosition, CTransformMatrix3x4* pMatrix); // src: server.dll:0xb88790
void VectorITransform(const Vector* pIn, const CTransformMatrix3x4* pMatrix, Vector* pOut);     // src: server.dll:0xb8f470

} // namespace LogicNPCCounterDetail

// ---- CLogicNPCCounter (schema server.dll.json: sizeof 0x780, 48 fields, base CBaseEntity 0x440) ----
class CLogicNPCCounter : public CBaseEntity {
public:
    // own vtable slots from 210 (RTTI vtable 213 slots; CBaseEntity has 210)
    virtual void Unk_210(); // slot 210 (+0x690): server.dll:0x87be30; no name evidence
    virtual void DebugDraw(int nCountAll, float flFactorAll, int nCount1, float flFactor1, int nCount2, float flFactor2, int nCount3, float flFactor3); // slot 211 (+0x698): server.dll:0x87be80; guess: name (str "logic_npc_counter_debug", "Count All: %i")

    void Spawn(CEntityKeyValues* pKV); // server.dll:0x87bc70 (152 B)

    CEntityOutput m_OnMinCountAll;        // +0x440
    CEntityOutput m_OnMaxCountAll;        // +0x468
    CEntityOutput m_OnFactorAll;          // +0x490
    CEntityOutput m_OnMinPlayerDistAll;   // +0x4b8
    CEntityOutput m_OnMinCount_1;         // +0x4e0
    CEntityOutput m_OnMaxCount_1;         // +0x508
    CEntityOutput m_OnFactor_1;           // +0x530
    CEntityOutput m_OnMinPlayerDist_1;    // +0x558
    CEntityOutput m_OnMinCount_2;         // +0x580
    CEntityOutput m_OnMaxCount_2;         // +0x5a8
    CEntityOutput m_OnFactor_2;           // +0x5d0
    CEntityOutput m_OnMinPlayerDist_2;    // +0x5f8
    CEntityOutput m_OnMinCount_3;         // +0x620
    CEntityOutput m_OnMaxCount_3;         // +0x648
    CEntityOutput m_OnFactor_3;           // +0x670
    CEntityOutput m_OnMinPlayerDist_3;    // +0x698
    CBaseHandle m_hSource;                // +0x6c0
    uint32_t m_nSourcePad;                // +0x6c4
    CUtlSymbolLarge m_iszSourceEntityName;// +0x6c8
    float m_flDistanceMax;                // +0x6d0
    bool m_bDisabled;                     // +0x6d4
    alignas(4) int32_t m_nMinCountAll;    // +0x6d8
    int32_t m_nMaxCountAll;               // +0x6dc
    int32_t m_nMinFactorAll;              // +0x6e0
    int32_t m_nMaxFactorAll;              // +0x6e4
    bool m_bCallChangedInvoked;           // +0x6e8
    bool m_bMinCountMet;                  // +0x6e9
    alignas(8) CUtlSymbolLarge m_iszNPCClassname_1; // +0x6f0
    int32_t m_nNPCState_1;                // +0x6f8
    bool m_bInvertState_1;                // +0x6fc
    alignas(4) int32_t m_nMinCount_1;     // +0x700
    int32_t m_nMaxCount_1;                // +0x704
    int32_t m_nMinFactor_1;               // +0x708
    int32_t m_nMaxFactor_1;               // +0x70c
    int32_t m_nCurCount_1;                // +0x710
    float m_flDefaultDist_1;              // +0x714
    CUtlSymbolLarge m_iszNPCClassname_2;  // +0x718
    int32_t m_nNPCState_2;                // +0x720
    bool m_bInvertState_2;                // +0x724
    alignas(4) int32_t m_nMinCount_2;     // +0x728
    int32_t m_nMaxCount_2;                // +0x72c
    int32_t m_nMinFactor_2;               // +0x730
    int32_t m_nMaxFactor_2;               // +0x734
    int32_t m_nCurCount_2;                // +0x738
    float m_flDefaultDist_2;              // +0x73c
    CUtlSymbolLarge m_iszNPCClassname_3;  // +0x740
    int32_t m_nNPCState_3;                // +0x748
    bool m_bInvertState_3;                // +0x74c
    alignas(4) int32_t m_nMinCount_3;     // +0x750
    int32_t m_nMaxCount_3;                // +0x754
    int32_t m_nMinFactor_3;               // +0x758
    int32_t m_nMaxFactor_3;               // +0x75c
    int32_t m_nCurCount_3;                // +0x760
    float m_flDefaultDist_3;              // +0x764
    Vector m_vOrigin;                     // +0x768
    QAngle m_angAngles;                   // +0x774

    void InputSetSourceEntity(struct inputdata_t& inputdata); // server.dll:0x87bd10 (data description, "SetSourceEntity")
};
static_assert(offsetof(CLogicNPCCounter, m_OnMinCountAll) == 0x440, "m_OnMinCountAll");
static_assert(offsetof(CLogicNPCCounter, m_hSource) == 0x6c0, "m_hSource");
static_assert(offsetof(CLogicNPCCounter, m_iszSourceEntityName) == 0x6c8, "m_iszSourceEntityName");
static_assert(offsetof(CLogicNPCCounter, m_bCallChangedInvoked) == 0x6e8, "m_bCallChangedInvoked");
static_assert(offsetof(CLogicNPCCounter, m_iszNPCClassname_1) == 0x6f0, "m_iszNPCClassname_1");
static_assert(offsetof(CLogicNPCCounter, m_flDefaultDist_1) == 0x714, "m_flDefaultDist_1");
static_assert(offsetof(CLogicNPCCounter, m_iszNPCClassname_2) == 0x718, "m_iszNPCClassname_2");
static_assert(offsetof(CLogicNPCCounter, m_flDefaultDist_2) == 0x73c, "m_flDefaultDist_2");
static_assert(offsetof(CLogicNPCCounter, m_iszNPCClassname_3) == 0x740, "m_iszNPCClassname_3");
static_assert(offsetof(CLogicNPCCounter, m_flDefaultDist_3) == 0x764, "m_flDefaultDist_3");
static_assert(offsetof(CLogicNPCCounter, m_vOrigin) == 0x768, "m_vOrigin");
static_assert(offsetof(CLogicNPCCounter, m_angAngles) == 0x774, "m_angAngles");
static_assert(sizeof(CLogicNPCCounter) == 0x780, "CLogicNPCCounter size");

// ---- CLogicNPCCounterAABB (schema server.dll.json: sizeof 0x7b0, 4 fields, base CLogicNPCCounter 0x780) ----
class CLogicNPCCounterAABB : public CLogicNPCCounter {
public:
    virtual void NPCCounterSlot212(); // slot 212 (+0x6a0)
    virtual void ComputeOuterBounds(Vector* pDistMins, Vector* pDistMaxs, Vector* pOuterMins, Vector* pOuterMaxs); // slot 213 (+0x6a8)

    void DebugDraw(int nCountAll, float flFactorAll, int nCount1, float flFactor1, int nCount2, float flFactor2, int nCount3, float flFactor3) override; // server.dll:0x87c550 (689 B)
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x87c2a0 (198 B)

    Vector m_vDistanceOuterMins; // +0x780
    Vector m_vDistanceOuterMaxs; // +0x78c
    Vector m_vOuterMins;         // +0x798
    Vector m_vOuterMaxs;         // +0x7a4
};
static_assert(offsetof(CLogicNPCCounterAABB, m_vDistanceOuterMins) == 0x780, "m_vDistanceOuterMins");
static_assert(offsetof(CLogicNPCCounterAABB, m_vDistanceOuterMaxs) == 0x78c, "m_vDistanceOuterMaxs");
static_assert(offsetof(CLogicNPCCounterAABB, m_vOuterMins) == 0x798, "m_vOuterMins");
static_assert(offsetof(CLogicNPCCounterAABB, m_vOuterMaxs) == 0x7a4, "m_vOuterMaxs");
static_assert(sizeof(CLogicNPCCounterAABB) == 0x7b0, "CLogicNPCCounterAABB size");

// ---- CLogicNPCCounterOBB (schema server.dll.json: sizeof 0x7b0, 0 fields, base CLogicNPCCounterAABB 0x7b0) ----
class CLogicNPCCounterOBB : public CLogicNPCCounterAABB {
public:
    void DebugDraw(int nCountAll, float flFactorAll, int nCount1, float flFactor1, int nCount2, float flFactor2, int nCount3, float flFactor3) override; // server.dll:0x87c940 (690 B)
    bool IsPointInOuterBox(const Vector* pPoint); // server.dll:0x87c830 (156 B)
};
static_assert(sizeof(CLogicNPCCounterOBB) == 0x7b0, "CLogicNPCCounterOBB size");
