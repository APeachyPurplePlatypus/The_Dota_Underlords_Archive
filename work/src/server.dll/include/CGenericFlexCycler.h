#pragma once
// src: RTTI (.?AVCFlexCycler@@, .?AVCGenericFlexCycler@@, .?AVIProceduralBoneProvider@@ in server.dll);
//      schema (work/schemas/server.dll.json: CFlexCycler sizeof 0x2878 [11 fields], CGenericFlexCycler sizeof 0x28c0 [9 fields]);
//      public Source SDK 2013 game/server/flexcycler.cpp (CFlexCycler::m_flexnum).
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/server_entity_think.h"

class IProceduralBoneProvider {
public:
    virtual ~IProceduralBoneProvider() {}
};

class CFlexCycler : public CBaseFlex {
public:
    float m_flextime;               // +0x0838
    int32_t m_flexnum;              // +0x083c (Source SDK 2013 CFlexCycler::m_flexnum)
    float m_flextarget[2048];       // +0x0840 (schema span 8192 B)
    float m_blinktime;              // +0x2840
    float m_looktime;               // +0x2844
    Vector m_lookTarget;            // +0x2848
    float m_speaktime;              // +0x2854
    int32_t m_istalking;            // +0x2858
    int32_t m_phoneme;              // +0x285c
    HSequence m_hCurrLayerSequence; // +0x2860
    CUtlSymbolLarge m_iszSentence;  // +0x2868
    int32_t m_sentence;             // +0x2870
};
static_assert(offsetof(CFlexCycler, m_flextarget) == 0x0840, "CFlexCycler::m_flextarget");
static_assert(offsetof(CFlexCycler, m_blinktime) == 0x2840, "CFlexCycler::m_blinktime");
static_assert(offsetof(CFlexCycler, m_hCurrLayerSequence) == 0x2860, "CFlexCycler::m_hCurrLayerSequence");
static_assert(offsetof(CFlexCycler, m_iszSentence) == 0x2868, "CFlexCycler::m_iszSentence");
static_assert(sizeof(CFlexCycler) == 0x2878, "CFlexCycler size");

class CGenericFlexCycler : public CFlexCycler, public IProceduralBoneProvider {
public:
    void DisplayModeThink();        // server.dll:0x83dde0 (177 B)
    void ToggleSequencesThink();    // server.dll:0x83e7c0 (163 B)
    void UseProceduralBonesThink(); // server.dll:0x83eba0 (217 B)
    void ClientSideRagdollThink();  // server.dll:0x83edb0 (170 B)

    int32_t m_nTestMode;                 // +0x2880
    int32_t m_nTestIndex;                // +0x2884
    CUtlSymbolLarge m_poseParameterName; // +0x2888
    bool m_bDoClientSideAnimation;       // +0x2890
    CUtlSymbolLarge m_layerSequence[2];  // +0x2898
    int32_t m_nLayerIndex[2];            // +0x28a8
    HSequence m_hBaseSequence[2];        // +0x28b0
    int32_t m_nBoneOverrideIndex;        // +0x28b8
    float m_flLastSimTime;               // +0x28bc
};
static_assert(offsetof(CGenericFlexCycler, m_nTestMode) == 0x2880, "CGenericFlexCycler::m_nTestMode");
static_assert(offsetof(CGenericFlexCycler, m_nTestIndex) == 0x2884, "CGenericFlexCycler::m_nTestIndex");
static_assert(offsetof(CGenericFlexCycler, m_hBaseSequence) == 0x28b0, "CGenericFlexCycler::m_hBaseSequence");
static_assert(offsetof(CGenericFlexCycler, m_flLastSimTime) == 0x28bc, "CGenericFlexCycler::m_flLastSimTime");
static_assert(sizeof(CGenericFlexCycler) == 0x28c0, "CGenericFlexCycler size");
