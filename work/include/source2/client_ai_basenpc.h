#pragma once
// src: RTTI (.?AVC_AI_BaseNPC@@, .?AVC_BaseCombatCharacter@@ in client.dll)
//      schema (work/schemas/client.dll.json C_AI_BaseNPC, sizeof 3088, 18 fields)
// Canonical Source 2 C_AI_BaseNPC header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct CNpcModelRef {
    void* m_pModel; // +0x00
};

struct CNpcSkeletonState {
    uint8_t m_Opaque00[0x210]; // +0x000..+0x210 // RULE-EXCEPTION: filler-member, opaque CSkeletonInstance header before m_hModel (+0x210)
    CNpcModelRef* m_pModelRef; // +0x210
};
static_assert(offsetof(CNpcSkeletonState, m_pModelRef) == 0x210, "CNpcSkeletonState::m_pModelRef");

struct CNpcThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CNpcThinkList g_NpcThinkList; // src: client.dll:0x10bda30

extern int32_t Npc_GetModelBoneCount(void* pModel); // src: client.dll:0xaee520
extern void Npc_ClientThinkThunk();                 // src: client.dll:0x08fbfc

class C_AI_BaseNPC : public C_BaseCombatCharacter {
public:
    float m_flTempRagdollTransitionTime;      // +0x0ba8 (2984)
    uint32_t m_nAlignBAC;                     // +0x0bac
    CUtlVectorRaw m_RagdollTransform;         // +0x0bb0 (2992)
    CUtlVectorRaw m_TransitionTransform;      // +0x0bc8 (3016)
    int32_t m_NPCState;                       // +0x0be0 (3040)
    float m_flTimePingEffect;                 // +0x0be4 (3044)
    int32_t m_iDeathPose;                     // +0x0be8 (3048)
    int32_t m_iDeathFrame;                    // +0x0bec (3052)
    int32_t m_iSpeedModRadius;                // +0x0bf0 (3056)
    int32_t m_iSpeedModSpeed;                 // +0x0bf4 (3060)
    bool m_bPerformAvoidance;                 // +0x0bf8 (3064)
    bool m_bIsMoving;                         // +0x0bf9 (3065)
    uint8_t m_nAlignBFA[2];                   // +0x0bfa..+0x0bfc
    float m_flStunUntilTime;                  // +0x0bfc (3068)
    bool m_bFadeCorpse;                       // +0x0c00 (3072)
    bool m_bSpeedModActive;                   // +0x0c01 (3073)
    bool m_bImportantRagdoll;                 // +0x0c02 (3074)
    uint8_t m_nAlignC03;                      // +0x0c03
    CBaseHandle m_hServerRagdoll;             // +0x0c04 (3076)
    uint8_t m_nFootstepType;                  // +0x0c08 (3080)
    bool m_bPoweredRagdoll;                   // +0x0c09 (3081)
    uint8_t m_nAlignC0A[6];                   // +0x0c0a..+0x0c10

    int OnSceneObjectCreated(class CSceneObject* pSceneObj) override; // slot 133: client.dll:0x7c0260
    void ClientThink() override;                                       // slot 126: client.dll:0x7bef90
    void OnDataChanged(int32_t nUpdateType);                           // src: client.dll:0x7bf0d0
    int32_t ComputeBoneBufferSize(const CNpcSkeletonState* pSkel);     // src: client.dll:0x7bf330
    void UpdateTempRagdollTransition();                                // src: client.dll:0x7bf9e0; guess: name
};
static_assert(offsetof(C_AI_BaseNPC, m_flTempRagdollTransitionTime) == 0xba8, "C_AI_BaseNPC::m_flTempRagdollTransitionTime");
static_assert(offsetof(C_AI_BaseNPC, m_RagdollTransform) == 0xbb0, "C_AI_BaseNPC::m_RagdollTransform");
static_assert(offsetof(C_AI_BaseNPC, m_TransitionTransform) == 0xbc8, "C_AI_BaseNPC::m_TransitionTransform");
static_assert(offsetof(C_AI_BaseNPC, m_NPCState) == 0xbe0, "C_AI_BaseNPC::m_NPCState");
static_assert(offsetof(C_AI_BaseNPC, m_hServerRagdoll) == 0xc04, "C_AI_BaseNPC::m_hServerRagdoll");
static_assert(offsetof(C_AI_BaseNPC, m_bPoweredRagdoll) == 0xc09, "C_AI_BaseNPC::m_bPoweredRagdoll");
static_assert(sizeof(C_AI_BaseNPC) == 3088, "C_AI_BaseNPC size");
