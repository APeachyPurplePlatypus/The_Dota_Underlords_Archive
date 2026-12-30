#pragma once
// src: RTTI (.?AVC_PointValueRemapper@@, .?AVC_BaseEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_PointValueRemapper, sizeof 1368, 26 fields)
// Canonical Source 2 C_PointValueRemapper header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "tier1/utlvector.h"

class ISchemaSystemTypeScope;

// The enumerations of the schema, client.dll
enum ValueRemapperInputType_t {
    InputType_PlayerShootPosition = 0,
    InputType_PlayerShootPositionAroundAxis = 1,
};
enum ValueRemapperMomentumType_t {
    MomentumType_None = 0,
    MomentumType_Friction = 1,
    MomentumType_SpringTowardSnapValue = 2,
    MomentumType_SpringAwayFromSnapValue = 3,
};
enum ValueRemapperHapticsType_t {
    HaticsType_Default = 0, // the spelling of the schema
    HaticsType_None = 1,
};
enum ValueRemapperRatchetType_t {
    RatchetType_Absolute = 0,
    RatchetType_EachEngage = 1,
};
enum ValueRemapperOutputType_t {
    OutputType_AnimationCycle = 0,
    OutputType_RotationX = 1,
    OutputType_RotationY = 2,
    OutputType_RotationZ = 3,
};

struct CValueRemapperGlobalVars {
    uint8_t m_Opaque00[0x0c];          // +0x00..+0x0c // RULE-EXCEPTION: filler-member, opaque CGlobalVarsBase prefix before frametime (+0x0c)
    float m_flFrameTime;               // +0x0c
    float m_flCurTime;                 // +0x10
    uint8_t m_Opaque14[0x14];          // +0x14..+0x28 // RULE-EXCEPTION: filler-member, opaque CGlobalVarsBase fields before access check (+0x28)
    void (*m_pfnAccessCheck)(int32_t); // +0x28
    bool m_bInSimulation;              // +0x30
    bool m_bAccessChecked;             // +0x31
};
static_assert(offsetof(CValueRemapperGlobalVars, m_flFrameTime) == 0x0c, "CValueRemapperGlobalVars::m_flFrameTime");
static_assert(offsetof(CValueRemapperGlobalVars, m_flCurTime) == 0x10, "CValueRemapperGlobalVars::m_flCurTime");
static_assert(offsetof(CValueRemapperGlobalVars, m_pfnAccessCheck) == 0x28, "CValueRemapperGlobalVars::m_pfnAccessCheck");

struct CValueRemapperThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CValueRemapperGlobalVars* g_pRemapperGlobalVars; // src: client.dll:0x105fa28
extern CValueRemapperThinkList g_RemapperThinkList;     // src: client.dll:0x10bda30

extern void Remapper_BaseOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0
extern void Remapper_ClientThinkThunk();                                         // src: client.dll:0x08fbfc

class C_PointValueRemapper : public C_BaseEntity {
public:
    C_PointValueRemapper(); // src: client.dll:0x8790f0 (out of line; called by ops 2 and 4 of the schema class ops)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CNetworkVar(bool, m_bDisabled);                       // +0x04d8 (1240)
    bool m_bDisabledOld;               // +0x04d9 (1241)
    CNetworkVar(bool, m_bUpdateOnClient);                 // +0x04da (1242)
    uint8_t m_nAlign4DB;               // +0x04db
    CNetworkVar(int32_t, m_nInputType);                   // +0x04dc (1244)
    CBaseHandle m_hRemapLineStart;     // +0x04e0 (1248)
    CBaseHandle m_hRemapLineEnd;       // +0x04e4 (1252)
    CNetworkVar(float, m_flMaximumChangePerSecond);       // +0x04e8 (1256)
    CNetworkVar(float, m_flDisengageDistance);            // +0x04ec (1260)
    CNetworkVar(float, m_flEngageDistance);               // +0x04f0 (1264)
    CNetworkVar(bool, m_bRequiresUseKey);                 // +0x04f4 (1268)
    uint8_t m_nAlign4F5[3];            // +0x04f5..+0x04f8
    CNetworkVar(int32_t, m_nOutputType);                  // +0x04f8 (1272)
    uint32_t m_nAlign4FC;              // +0x04fc
    CUtlVector<CHandle<C_BaseEntity> > m_hOutputEntities; // +0x0500 (1280, 24 B)
    CNetworkVar(int32_t, m_nHapticsType);                 // +0x0518 (1304)
    CNetworkVar(int32_t, m_nMomentumType);                // +0x051c (1308)
    CNetworkVar(float, m_flMomentumModifier);             // +0x0520 (1312)
    CNetworkVar(float, m_flSnapValue);                    // +0x0524 (1316)
    float m_flCurrentMomentum;         // +0x0528 (1320)
    CNetworkVar(int32_t, m_nRatchetType);                 // +0x052c (1324)
    float m_flRatchetOffset;           // +0x0530 (1328)
    CNetworkVar(float, m_flInputOffset);                  // +0x0534 (1332)
    int32_t m_nLiteralHand;            // +0x0538 (1336)
    bool m_bEngaged;                   // +0x053c (1340)
    bool m_bFirstUpdate;               // +0x053d (1341)
    uint8_t m_nAlign53E[2];            // +0x053e..+0x0540
    float m_flPreviousValue;           // +0x0540 (1344)
    float m_flPreviousUpdateTickTime;  // +0x0544 (1348)
    Vector m_vecPreviousTestPoint;     // +0x0548 (1352)
    uint32_t m_nAlign554;              // +0x0554

    // guess: the three names. The point a hand uses, the hand nearest to the line (-1: none), and the value of a point on the line or
    // around the axis
    bool GetHandTestPoint(C_BasePlayer* pPlayer, int nHand, Vector* pTestPoint); // src: client.dll:0x8794e0
    int FindClosestHand(C_BasePlayer* pPlayer, Vector* pTestPoint);              // src: client.dll:0x879600
    bool GetValueOfTestPoint(const Vector& vecTestPoint, float* pflValue);       // src: client.dll:0x8798e0
    bool UpdateRemapValue(float flFrameTime); // src: client.dll:0x87a300
    void UpdateMomentum(float flFrameTime);   // src: client.dll:0x87a900
    void UpdateOutputs(float flValue);        // src: client.dll:0x87ad10 guess: name

    void OnDataChanged(int32_t nUpdateType);  // src: client.dll:0x8792f0
    void ClientThink() override;              // src: client.dll:0x8793d0
};
static_assert(offsetof(C_PointValueRemapper, m_bDisabled) == 0x4d8, "C_PointValueRemapper::m_bDisabled");
static_assert(offsetof(C_PointValueRemapper, m_hOutputEntities) == 0x500, "C_PointValueRemapper::m_hOutputEntities");
static_assert(offsetof(C_PointValueRemapper, m_bEngaged) == 0x53c, "C_PointValueRemapper::m_bEngaged");
static_assert(offsetof(C_PointValueRemapper, m_flPreviousUpdateTickTime) == 0x544, "C_PointValueRemapper::m_flPreviousUpdateTickTime");
static_assert(offsetof(C_PointValueRemapper, m_vecPreviousTestPoint) == 0x548, "C_PointValueRemapper::m_vecPreviousTestPoint");
static_assert(sizeof(C_PointValueRemapper) == 1368, "C_PointValueRemapper size");
