#pragma once
// src: RTTI (.?AVC_GenericFlexCyclerAlias_cycler@@ in client.dll:0x7d3610, 0x84ce80;
//      str "ValveBiped.Bip01_Head1" @ 0xe88da0);
//      schema (work/schemas/client.dll.json C_FlexCycler sizeof 0x2a98, C_GenericFlexCycler sizeof 0x2ad8,
//      C_GenericFlexCyclerAlias_cycler sizeof 0x2ad8)
// Canonical Source 2 C_FlexCycler / C_GenericFlexCycler / C_GenericFlexCyclerAlias_cycler header
// (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "interfaces/iscenesystem.h"
#include "studio_sequence.h"

struct FlexCyclerModelSkeleton_t {
    uint8_t m_Opaque00[0x210]; // +0x00..+0x210 // RULE-EXCEPTION: filler-member, opaque CModel header before m_pSkeletonHolder (+0x210)
    void** m_pSkeletonHolder;  // +0x210
};
static_assert(offsetof(FlexCyclerModelSkeleton_t, m_pSkeletonHolder) == 0x210, "FlexCyclerModelSkeleton_t::m_pSkeletonHolder");

class IFlexCyclerRenderSceneObj {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual FlexCyclerModelSkeleton_t* GetModel(); // slot 9 (+0x48)
};

struct FlexCyclerRenderComp_t {
    void* m_pReserved00;                     // +0x00
    IFlexCyclerRenderSceneObj* m_pSceneObj;  // +0x08
};

struct FlexCyclerClassInfo_t {
    uint8_t m_Opaque00[0x58];    // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque CEntityClassInfo before component table (+0x58)
    uint16_t* m_pComponentSlots; // +0x58
};

struct FlexCyclerIdentityView_t {
    uint8_t* m_pComponentBase;        // +0x00
    FlexCyclerClassInfo_t* m_pClass;  // +0x08
};

extern int32_t g_nFlexCyclerRenderCompIdx;               // src: client.dll:0x10a9940

extern uint32_t FlexCyclerModelGetFlags(void* pModel);                         // src: client.dll:0xaef220
extern int32_t FlexCyclerLookupBone(void* pSkeleton, const char* pszBoneName); // src: client.dll:0xaebc70

struct CEntityPrecacheContext;
void Client_EntityInstanceBasePrecache(CEntityInstance* pSelf, CEntityPrecacheContext* pContext); // src: client.dll:0xa68790

struct datamap_t;
class C_FlexCycler : public C_BaseFlex {
public:
    int OnTakeDamage(const CTakeDamageInfo& info) override; // slot 101, client.dll:0x84a980
    static datamap_t m_DataMap; // src: client.dll:0x1096e70 (the map the recorded data description of C_FlexCycler fills; named by its entity class info)
    float m_flextime;                  // +0x0a58
    uint32_t m_nFlexTimePad;           // +0x0a5c
    float m_flextarget[2048];          // +0x0a60..+0x2a60 (schema span 0x2000)
    float m_blinktime;                 // +0x2a60
    float m_looktime;                  // +0x2a64
    Vector m_lookTarget;               // +0x2a68..+0x2a74
    float m_speaktime;                 // +0x2a74
    int32_t m_istalking;               // +0x2a78
    int32_t m_phoneme;                 // +0x2a7c
    uint64_t m_hCurrLayerSequence;     // +0x2a80
    const char* m_iszSentence;         // +0x2a88
    int32_t m_sentence;                // +0x2a90
    uint32_t m_nSentencePad;           // +0x2a94
};
static_assert(offsetof(C_FlexCycler, m_flextime) == 0xa58, "C_FlexCycler::m_flextime");
static_assert(offsetof(C_FlexCycler, m_blinktime) == 0x2a60, "C_FlexCycler::m_blinktime");
static_assert(offsetof(C_FlexCycler, m_sentence) == 0x2a90, "C_FlexCycler::m_sentence");
static_assert(sizeof(C_FlexCycler) == 0x2a98, "C_FlexCycler size");

class C_GenericFlexCycler : public C_FlexCycler {
public:
    int OnTakeDamage(const CTakeDamageInfo& info) override; // slot 101, client.dll:0x84cf80
    int OnBoneTransformOverride(CSkeletonInstance* pSkeleton, int nBoneIndex, const matrix3x4_t& matBoneToWorld, void* pTransform, bool* pbFlag, const matrix3x4_t* pParentToWorld, matrix3x4_t& matOut) override; // src: client.dll:0x84e010
    int32_t m_nTestMode;               // +0x2a98
    int32_t m_nTestIndex;              // +0x2a9c
    const char* m_poseParameterName;   // +0x2aa0
    bool m_bDoClientSideAnimation;     // +0x2aa8
    uint8_t m_nAlign2AA9[7];           // +0x2aa9..+0x2ab0
    HSequence m_layerSequence[4];      // +0x2ab0..+0x2ac0
    int32_t m_nLayerIndex;             // +0x2ac0
    uint32_t m_nAlign2AC4;             // +0x2ac4
    HSequence m_hBaseSequence[2];      // +0x2ac8 (client.dll:0x84daf6 indexes it with the low bit of m_nTestIndex)
    int32_t m_nBoneOverrideIndex;      // +0x2ad0
    float m_flLastSimTime;             // +0x2ad4

    // guess: names. The think functions of three test modes (registered at client.dll:0x84cc84, 0x84ccda and 0x84cdc7).
    void AlternateSequenceThink(); // client.dll:0x84dae0
    void ModelScaleThink();        // client.dll:0x84db90
    void AdvanceTestThink();       // client.dll:0x84e180
};
static_assert(offsetof(C_GenericFlexCycler, m_nTestMode) == 0x2a98, "C_GenericFlexCycler::m_nTestMode");
static_assert(offsetof(C_GenericFlexCycler, m_nBoneOverrideIndex) == 0x2ad0, "C_GenericFlexCycler::m_nBoneOverrideIndex");
static_assert(sizeof(C_GenericFlexCycler) == 0x2ad8, "C_GenericFlexCycler size");

class C_GenericFlexCyclerAlias_cycler : public C_GenericFlexCycler {
public:
    void Precache(CEntityPrecacheContext* pContext); // client.dll:0x84c320 (332 B, slot 5)
    void UpdateOnRemove();
    void OnDataChanged(uint32_t nUpdateType);
};
static_assert(sizeof(C_GenericFlexCyclerAlias_cycler) == 0x2ad8, "C_GenericFlexCyclerAlias_cycler size");
