#pragma once
// src: RTTI .?AVCGenericFlexCycler@@ (bases CFlexCycler +0x0, IBoneTransformOverride +0x2878; vtables server.dll:0xf1ba68, 0xf1ba50);
//      schema (server.dll.json: sizeof 0x28c0, 9 fields); entity name "cycler_flex" (0xf17d80); public Source SDK genericactor.cpp
#include <stddef.h>
#include <stdint.h>

#include "server_flex_expresser.h"
#include "studio_sequence.h"

struct CEntityPrecacheContext;
void Server_EntityInstanceBasePrecache(CEntityInstance* pSelf, CEntityPrecacheContext* pContext); // src: server.dll:0xb19690

// guess: names of the enumerators' prefix; the names themselves are the strings of the table server.dll:0xf1ba00
enum FlexCyclerTestMode_t {
    TESTMODE_OSCILLATE_POSE_PARAMETERS = 1,
    TESTMODE_ADD_AND_REMOVE_ANIMATION_LAYERS,
    TESTMODE_TRIGGER_ANIM_EVENTS,
    TESTMODE_TOGGLE_SEQUENCES,
    TESTMODE_TEST_MODEL_SCALE,
    TESTMODE_CLIENT_SIDE_RAGDOLL,
    TESTMODE_USE_PROCEDURAL_BONES,
    TESTMODE_RESET_SEQUENCES,
};

class CGenericFlexCycler : public CFlexCycler, public IBoneTransformOverride {
public:
    void Precache(CEntityPrecacheContext* pContext); // server.dll:0x83d200 (332 B, slot 5)
    uint32_t GetHierarchyTransmitFlagsImpl(); // server.dll:0x43ba50 (112 B)
    void OnBoneTransformOverride() override;  // server.dll:0x83ec80, slot 0 of the second base (server_entities.h)

    // The think functions of the test modes; the spawn function (server.dll:0x83d8b7) sets the one of m_nTestMode. guess: names
    void ShowTestModeThink();             // server.dll:0x83dde0
    void OscillatePoseParameterThink();   // server.dll:0x83dea0
    void AddAndRemoveLayersThink();       // server.dll:0x83e0f0
    void ResetSequencesThink();        // server.dll:0x83e2e0
    void TriggerAnimEventsThink();           // server.dll:0x83e510
    void AlternateSequenceThink();        // server.dll:0x83e7c0; name as in the client's twin 0x84dae0
    void ModelScaleThink();               // server.dll:0x83e870
    void ProceduralBonesThink();          // server.dll:0x83e940
    void UseProceduralBonesThink();       // server.dll:0x83eba0
    void ClientSideRagdollThink();        // server.dll:0x83edb0

    int32_t m_nTestMode;                  // +0x2880
    int32_t m_nTestIndex;                 // +0x2884
    CUtlSymbolLarge m_poseParameterName;  // +0x2888
    bool m_bDoClientSideAnimation;        // +0x2890
    CUtlSymbolLarge m_layerSequence[2];   // +0x2898
    int32_t m_nLayerIndex[2];             // +0x28a8
    HSequence m_hBaseSequence[2];         // +0x28b0
    int32_t m_nBoneOverrideIndex;         // +0x28b8
    float m_flLastSimTime;                // +0x28bc
};
static_assert(offsetof(CGenericFlexCycler, m_nTestMode) == 0x2880, "CGenericFlexCycler::m_nTestMode");
static_assert(offsetof(CGenericFlexCycler, m_layerSequence) == 0x2898, "CGenericFlexCycler::m_layerSequence");
static_assert(offsetof(CGenericFlexCycler, m_nBoneOverrideIndex) == 0x28b8, "CGenericFlexCycler::m_nBoneOverrideIndex");
static_assert(sizeof(CGenericFlexCycler) == 0x28c0, "CGenericFlexCycler size");
