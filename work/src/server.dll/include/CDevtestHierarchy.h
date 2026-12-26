#pragma once
// src: schema (work/schemas/server.dll.json: CDynamicProp 0xaf8 [31 fields],
//      CDevtestHierarchy 0xb60 [19 fields], CDevtestHierarchy2 0x7a0 [0 fields]);
//      RTTI (.?AVCDynamicProp@@, .?AVCDevtestHierarchy@@, .?AVCDevtestHierarchy2@@)
// Own copy of work/include/source2/server_devtest.h with the debug-overlay method added (shared header is frozen).

#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

void Devtest_GlowReset(void* pGlowProperty, int32_t nState); // src: server.dll:0x865140
void Devtest_BaseUpdateOnRemove(CBaseEntity* pEnt);          // src: server.dll:0x7d5ab0

// ---- CDynamicProp (schema server.dll.json: sizeof 0xaf8, 31 fields, base CBreakableProp) ----
class CDynamicProp : public CBreakableProp {
public:
    CEntityOutput m_pOutputAnimBegun;         // +0x9d8
    CEntityOutput m_pOutputAnimOver;          // +0xa00
    CEntityOutput m_pOutputAnimLoopCycleOver; // +0xa28
    CEntityOutput m_OnAnimReachedStart;       // +0xa50
    CEntityOutput m_OnAnimReachedEnd;         // +0xa78
    CUtlSymbolLarge m_iszDefaultAnim;         // +0xaa0
    CUtlSymbolLarge m_iszInitialAnim;         // +0xaa8
    CBaseHandle m_hGoalSequence;              // +0xab0
    int32_t m_iTransitionDirection;           // +0xab4
    bool m_bAnimateOnServer;                  // +0xab8
    bool m_bRandomizeCycle;                   // +0xab9
    bool m_bHoldAnimation;                    // +0xaba
    bool m_bIsHoldingAnimation;               // +0xabb
    uint32_t m_bRandomAnimator;               // +0xabc
    float m_flNextRandAnim;                   // +0xac0
    float m_flMinRandAnimDuration;            // +0xac4
    float m_flMaxRandAnimDuration;            // +0xac8
    CBaseHandle m_hPendingSequence;           // +0xacc
    bool m_bStartDisabled;                    // +0xad0
    bool m_bUpdateAttachedChildren;           // +0xad1
    bool m_bScriptedMovement;                 // +0xad2
    bool m_bFiredStartEndOutput;              // +0xad3
    bool m_bUseHitboxesForRenderBox;          // +0xad4
    uint8_t m_bUseAnimGraph[11];              // +0xad5..+0xae0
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

// ---- CDevtestHierarchy (schema server.dll.json: sizeof 0xb60, 19 fields, base CDynamicProp) ----
class CDevtestHierarchy : public CDynamicProp {
public:
    int32_t DrawDebugTextOverlays(uint64_t nFlags, int32_t nDebugBits); // server.dll:0x71bdb0 (299 B)

    Vector m_vRotationAxis;             // +0xaf8
    float m_flRotationSpeed;            // +0xb04
    int32_t m_nTestMode;                // +0xb08
    CBaseHandle m_hChild;               // +0xb0c
    uint32_t m_attachName;              // +0xb10
    Vector m_vDynamicAttachOffset;      // +0xb14
    int32_t m_nDynamicResetCount;       // +0xb20
    int32_t m_nDynamicDetachCount;      // +0xb24
    bool m_bChildIsDynamic;             // +0xb28
    uint8_t m_bCreateChildSideChild[3]; // +0xb29
    uint32_t m_alternateAttachName;     // +0xb2c
    uint64_t m_hAlternateParent;        // +0xb30
    uint64_t m_hAlternateModel;         // +0xb38
    uint64_t m_hOriginalModel;          // +0xb40
    uint64_t m_hClientSideChildModel;   // +0xb48
    float m_flEntityStartTime;          // +0xb50
    int32_t m_nTestIndex;               // +0xb54
    int32_t m_nCurrType;                // +0xb58
    int32_t m_nCurrentModel;            // +0xb5c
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
