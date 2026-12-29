#pragma once
// src: RTTI (.?AVC_ClientRagdoll@@, .?AVC_BaseAnimating@@ in client.dll)
//      schema (work/schemas/client.dll.json C_ClientRagdoll, sizeof 2368, 16 fields)
//      str "eyes" @ 0xe6a760
// Canonical Source 2 C_ClientRagdoll header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct CRagdollClassInfoView {
    uint8_t m_Opaque00[0x58];    // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque CEntityClassInfo before component table (+0x58)
    uint16_t* m_pComponentSlots; // +0x58
};

struct CRagdollEntityIdentityView {
    uint8_t* m_pComponentBase;           // +0x00
    CRagdollClassInfoView* m_pClassInfo; // +0x08
};

struct CRagdollModelRef {
    void* m_pModel; // +0x00
};

struct CRagdollSkeletonModelState {
    uint8_t m_Opaque00[0x210];    // +0x000..+0x210 // RULE-EXCEPTION: filler-member, opaque CSkeletonInstance header before m_hModel (+0x210)
    CRagdollModelRef* m_pModelRef; // +0x210
};
static_assert(offsetof(CRagdollSkeletonModelState, m_pModelRef) == 0x210, "CRagdollSkeletonModelState::m_pModelRef");

class IRagdollSceneNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual CRagdollSkeletonModelState* GetSkeletonForAnim(); // slot 9 (+0x48)
};

struct CRagdollBodyComponentEntry {
    void* m_pReserved00;       // +0x00
    IRagdollSceneNode* m_pNode; // +0x08
};

struct CRagdollEntityList {
    uint8_t m_Opaque00[0x18];       // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque CEntitySystem header before entity list chunks (+0x18)
    CEntityIdentity* m_pChunks[64]; // +0x18

    C_BaseEntity* GetEntity(CBaseHandle hEnt) const {
        uint32_t nRaw = hEnt.m_Index;
        uint32_t nEntry = (nRaw == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nRaw & CBaseHandle::ENT_ENTRY_MASK);
        uint32_t nNorm = nEntry | (nRaw & 0xFFFF8000u);
        if (nNorm > 0xFFFFFFFDu) {
            return nullptr;
        }
        uint32_t nIdx = nNorm & CBaseHandle::ENT_ENTRY_MASK;
        uint32_t nChunk = nIdx >> 9;
        CEntityIdentity* pChunk = m_pChunks[nChunk];
        if (!pChunk) {
            return nullptr;
        }
        CEntityIdentity* pIdent = &pChunk[nIdx & 0x1FFu];
        if (!pIdent || pIdent->m_EHandle != nNorm) {
            return nullptr;
        }
        return static_cast<C_BaseEntity*>(static_cast<void*>(pIdent->m_pInstance));
    }
};

struct CRagdollThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern int32_t g_nRagdollBodyComponentIdx;  // src: client.dll:0x10a9940
extern CRagdollEntityList* g_pRagdollEntityList; // src: client.dll:0x111b040
extern CRagdollThinkList g_RagdollThinkList;     // src: client.dll:0x10bda30

extern void Ragdoll_BaseAnimatingSetModel(C_BaseAnimating* pEnt, WearableModelArg_t a, WearableModelArg_t b); // src: client.dll:0x5e6cf0
extern int32_t Ragdoll_GetModelFlexCount(void* pModel); // src: client.dll:0xaee530
extern void Ragdoll_ClientThinkThunk();                 // src: client.dll:0x08fbfc

class C_ClientRagdoll : public C_BaseAnimating {
public:
    // inline constructor: schema class ops client.dll:0x2ff610 (store order; Source SDK C_ClientRagdoll constructor)
    C_ClientRagdoll() {
        m_iEyeAttachment = 0;
        m_gibDespawnTime = 0.0f;
        m_iCurrentFriction = 0;
        m_iFrictionAnimState = -1;
        m_bReleaseRagdoll = false;
        m_bFadeOut = false;
        m_bImportant = false;
        m_bFadingOut = false;
        m_bForceShadowCastType = false;
        m_forcedShadowCastType = 0;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void SpawnFromKeyValues(CEntityKeyValues* pKV) override; // slot 7, client.dll:0x7ee920

    bool m_bFadeOut;                  // +0x0898 (2200)
    bool m_bImportant;                // +0x0899 (2201)
    uint8_t m_nAlign89A[2];           // +0x089a..+0x089c
    float m_flEffectTime;             // +0x089c (2204)
    float m_gibDespawnTime;           // +0x08a0 (2208)
    int32_t m_iCurrentFriction;       // +0x08a4 (2212)
    int32_t m_iMinFriction;           // +0x08a8 (2216)
    int32_t m_iMaxFriction;           // +0x08ac (2220)
    int32_t m_iFrictionAnimState;     // +0x08b0 (2224)
    bool m_bReleaseRagdoll;           // +0x08b4 (2228)
    uint8_t m_nAlign8B5[3];           // +0x08b5..+0x08b8
    int32_t m_iEyeAttachment;         // +0x08b8 (2232)
    bool m_bFadingOut;                // +0x08bc (2236)
    uint8_t m_nAlign8BD[3];           // +0x08bd..+0x08c0
    float m_flScaleEnd[10];           // +0x08c0 (2240)
    float m_flScaleTimeStart[10];     // +0x08e8 (2280)
    float m_flScaleTimeEnd[10];       // +0x0910 (2320)
    bool m_bForceShadowCastType;      // +0x0938 (2360)
    uint8_t m_nAlign939[3];           // +0x0939..+0x093c
    uint32_t m_forcedShadowCastType;  // +0x093c (2364)

    void OnNewModel(WearableModelArg_t a, WearableModelArg_t b); // src: client.dll:0x7eea40
    uint32_t ShadowCastType() override;                          // slot 98, src: client.dll:0x7eea90
    void ImpactTrace(class CGameTrace* pTrace, int iDamageType, const char* pCustomImpactName); // slot 114, src: client.dll:0x7eeaf0 (public Source SDK C_ClientRagdoll::ImpactTrace)
    void FadeOut();                                              // src: client.dll:0x7eeca0
    void SetupWeights(const void* pBoneToWorld, int32_t nFlexWeightCount, float* pFlexWeights, float* pFlexDelayedWeights); // src: client.dll:0x7ef020
    void UpdateOnRemove();                                       // src: client.dll:0x7ef0c0
};
static_assert(offsetof(C_ClientRagdoll, m_bFadeOut) == 0x898, "C_ClientRagdoll::m_bFadeOut");
static_assert(offsetof(C_ClientRagdoll, m_iEyeAttachment) == 0x8b8, "C_ClientRagdoll::m_iEyeAttachment");
static_assert(offsetof(C_ClientRagdoll, m_bFadingOut) == 0x8bc, "C_ClientRagdoll::m_bFadingOut");
static_assert(offsetof(C_ClientRagdoll, m_bForceShadowCastType) == 0x938, "C_ClientRagdoll::m_bForceShadowCastType");
static_assert(offsetof(C_ClientRagdoll, m_forcedShadowCastType) == 0x93c, "C_ClientRagdoll::m_forcedShadowCastType");
static_assert(sizeof(C_ClientRagdoll) == 2368, "C_ClientRagdoll size");
