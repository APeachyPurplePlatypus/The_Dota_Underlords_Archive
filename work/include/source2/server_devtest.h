#pragma once
// src: schema (work/schemas/server.dll.json: CDynamicProp 0xaf8 [31 fields],
//      CDevtestHierarchy 0xb60 [19 fields], CDevtestHierarchy2 0x7a0 [0 fields]);
//      RTTI (.?AVCDynamicProp@@, .?AVCDevtestHierarchy@@, .?AVCDevtestHierarchy2@@)
// Standalone Source 2 server prop/devtest hierarchy header (reads server_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "studio_sequence.h"
#include "server_networkvector.h"

void Devtest_GlowReset(void* pGlowProperty, int32_t nState); // src: server.dll:0x865140
void Devtest_BaseUpdateOnRemove(CBaseEntity* pEnt);          // src: server.dll:0x7d5ab0

struct datamap_t;
// ---- CDynamicProp (schema server.dll.json: sizeof 0xaf8, 31 fields, base CBreakableProp) ----
class CDynamicProp : public CBreakableProp {
public:
    static datamap_t m_DataMap; // src: server.dll:0x117ca88 (the map the recorded data description of CDynamicProp fills; named by its entity class info)
    void UpdateOnRemove() override; // server.dll:0x719650 (166 B)
    bool CreateVPhysics() override; // slot 53, server.dll:0x71a070; public Source SDK props.cpp
    CDynamicProp(); // server.dll:0x7193b0 (schema class ops 0x438610, 0x438730, 0xa71860)
    void AnimThink(); // server.dll:0x71a6d0; public Source SDK props.cpp
    void OnPlaybackRateChanged() override; // slot 226, server.dll:0x71a5a0
    void InputSetAnimation(inputdata_t& inputdata); // server.dll:0x71b190
    void InputSetAnimationNoReset(inputdata_t& inputdata); // server.dll:0x71b300
    void InputSetAnimationTransition(inputdata_t& inputdata); // server.dll:0x71b450
    void InputEnableCollision(inputdata_t& inputdata); // server.dll:0x7077f0
    void InputDisableCollision(inputdata_t& inputdata); // server.dll:0x707730
    void PropSetAnim(const char* szAnim); // server.dll:0x71b050; public Source SDK props.cpp
    void PropSetSequence(HSequence hSequence); // server.dll:0x71bba0; public Source SDK props.cpp
    void FinishSetSequence(HSequence hSequence); // server.dll:0x71b8a0; public Source SDK props.cpp

    CEntityOutput m_pOutputAnimBegun;         // +0x9d8
    CEntityOutput m_pOutputAnimOver;          // +0xa00
    CEntityOutput m_pOutputAnimLoopCycleOver; // +0xa28
    CEntityOutput m_OnAnimReachedStart;       // +0xa50
    CEntityOutput m_OnAnimReachedEnd;         // +0xa78
    CUtlSymbolLarge m_iszDefaultAnim;         // +0xaa0
    CUtlSymbolLarge m_iszInitialAnim;         // +0xaa8
    HSequence m_hGoalSequence;                // +0xab0
    int32_t m_iTransitionDirection;           // +0xab4
    bool m_bAnimateOnServer;                  // +0xab8
    bool m_bRandomizeCycle;                   // +0xab9
    bool m_bHoldAnimation;                    // +0xaba
    bool m_bIsHoldingAnimation;               // +0xabb
    uint32_t m_bRandomAnimator;               // +0xabc
    float m_flNextRandAnim;                   // +0xac0
    float m_flMinRandAnimDuration;            // +0xac4
    float m_flMaxRandAnimDuration;            // +0xac8
    HSequence m_hPendingSequence;             // +0xacc
    bool m_bStartDisabled;                    // +0xad0
    bool m_bUpdateAttachedChildren;           // +0xad1
    bool m_bScriptedMovement;                 // +0xad2
    bool m_bFiredStartEndOutput;              // +0xad3
    bool m_bUseHitboxesForRenderBox;          // +0xad4
    bool m_bUseAnimGraph;                     // +0xad5
    uint8_t m_nAnimGraphRest[2];              // +0xad6
    INavObstacle* m_pNavObstacle;             // +0xad8 taken from the nav obstruction manager by slot 10; guess: name
    bool m_bCreateNavObstacle;                // +0xae0
    bool m_bCreateNonSolid;                   // +0xae1
    uint16_t m_bIsOverrideProp;               // +0xae2
    int32_t m_iInitialGlowState;              // +0xae4
    int32_t m_nGlowRange;                     // +0xae8
    int32_t m_nGlowRangeMin;                  // +0xaec
    Color m_glowColor;                        // +0xaf0
    uint32_t m_nGlowColorAlign;               // +0xaf4
};
static_assert(offsetof(CDynamicProp, m_pOutputAnimBegun) == 0x9d8, "CDynamicProp::m_pOutputAnimBegun");
static_assert(offsetof(CDynamicProp, m_bCreateNavObstacle) == 0xae0, "CDynamicProp::m_bCreateNavObstacle");
static_assert(offsetof(CDynamicProp, m_glowColor) == 0xaf0, "CDynamicProp::m_glowColor");
static_assert(sizeof(CDynamicProp) == 0xaf8, "CDynamicProp size");
DECLARE_ENTITY_CLASS_ALIAS(dynamic_prop, CDynamicProp);          // RTTI; schema class ops 0x438610
DECLARE_ENTITY_CLASS_ALIAS(prop_dynamic_override, CDynamicProp); // RTTI; schema class ops 0x438730
// src: RTTI .?AVCDevtestHierarchyChild@@; schema (sizeof 0xaf8, no fields); schema class ops 0xa71860
class CDevtestHierarchyChild : public CDynamicProp {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};

// ---- CDevtestHierarchy (schema server.dll.json: sizeof 0xb60, 19 fields, base CDynamicProp) ----
class CDevtestHierarchy : public CDynamicProp {
public:
    typedef CDevtestHierarchy ThisClass;

    CDevtestHierarchy(); // server.dll:0xa6f590
    // Function names inferred from the think contexts they are set with.
    void SpinThink();      // server.dll:0xa70080; src: context 0x8fe25404 is the hash of "SpinThink"
    void AnimationThink(); // server.dll:0xa70190; src: context 0x9009f053 is the hash of "AnimationThink"
    void MarkForTransmit(void* pInfo, bool bForce) override; // slot 69, server.dll:0x3cd1f0 (97 B)
    void AnimSlot257() override; // server.dll:0x380900, clears m_fFlags bit 27

    Vector m_vRotationAxis;                    // +0xaf8
    float m_flRotationSpeed;                   // +0xb04
    CNetworkVar(int32_t, m_nTestMode);         // +0xb08
    CNetworkHandle(CBaseEntity, m_hChild);     // +0xb0c
    CNetworkVar(uint32_t, m_attachName);       // +0xb10
    CNetworkVector(m_vDynamicAttachOffset);    // +0xb14
    CNetworkVar(int32_t, m_nDynamicResetCount); // +0xb20
    int32_t m_nDynamicDetachCount;             // +0xb24
    CNetworkVar(bool, m_bChildIsDynamic);      // +0xb28
    CNetworkVar(bool, m_bCreateChildSideChild); // +0xb29
    CNetworkVar(uint32_t, m_alternateAttachName); // +0xb2c
    CNetworkHandle(CBaseEntity, m_hAlternateParent); // +0xb30
    uint64_t m_hAlternateModel = 0;            // +0xb38
    uint64_t m_hOriginalModel = 0;             // +0xb40
    uint64_t m_hClientSideChildModel = 0;      // +0xb48
    CNetworkVar(float, m_flEntityStartTime);   // +0xb50
    int32_t m_nTestIndex;                      // +0xb54
    int32_t m_nCurrType;                       // +0xb58
    int32_t m_nCurrentModel;                   // +0xb5c
};
static_assert(offsetof(CDevtestHierarchy, m_vRotationAxis) == 0xaf8, "CDevtestHierarchy::m_vRotationAxis");
static_assert(offsetof(CDevtestHierarchy, m_nCurrentModel) == 0xb5c, "CDevtestHierarchy::m_nCurrentModel");
static_assert(sizeof(CDevtestHierarchy) == 0xb60, "CDevtestHierarchy size");

// ---- CDevtestHierarchy2 (schema server.dll.json: sizeof 0x7a0, 0 fields, base CBaseAnimating) ----
class CDevtestHierarchy2 : public CBaseAnimating {
public:
    void UpdateOnRemove(); // server.dll:0x6f30b0 (52 B)
};
static_assert(sizeof(CDevtestHierarchy2) == 0x7a0, "CDevtestHierarchy2 size");
