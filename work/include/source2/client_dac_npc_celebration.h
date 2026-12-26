#pragma once
// src: RTTI (.?AVC_DAC_NPC_AnimState_PostCombat_Celebration@@ in client.dll:0x62cae0)
//      str "particles/ui/end_of_round/victory/eor_victory_hero.vpcf" @ 0xd2c808
// Canonical Source 2 C_DAC_NPC_AnimState_PostCombat_Celebration header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

struct CCelebGlobalVars {
    uint8_t m_Opaque00[0x10];          // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque CGlobalVarsBase prefix before curtime (+0x10)
    float m_flCurTime;                 // +0x10
    uint8_t m_Opaque14[0x14];          // +0x14..+0x28 // RULE-EXCEPTION: filler-member, opaque CGlobalVarsBase fields before access check (+0x28)
    void (*m_pfnAccessCheck)(int32_t); // +0x28
    bool m_bInSimulation;              // +0x30
    bool m_bAccessChecked;             // +0x31
};
static_assert(offsetof(CCelebGlobalVars, m_flCurTime) == 0x10, "CCelebGlobalVars::m_flCurTime");
static_assert(offsetof(CCelebGlobalVars, m_pfnAccessCheck) == 0x28, "CCelebGlobalVars::m_pfnAccessCheck");

#include "studio_sequence.h" // HSequence: the one 4-byte sequence handle (was the private CCelebHSequence)

class ICelebAnimController {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void ResetSequence(int32_t nSeq, bool bForce); // slot 23 (+0xb8)
};

struct CCelebSkeletonInstance {
    uint8_t m_Opaque00[0x3c0];            // +0x000..+0x3c0 // RULE-EXCEPTION: filler-member, opaque CSkeletonInstance prefix before anim controller (+0x3c0)
    ICelebAnimController* m_pAnimCtrl;    // +0x3c0
};
static_assert(offsetof(CCelebSkeletonInstance, m_pAnimCtrl) == 0x3c0, "CCelebSkeletonInstance::m_pAnimCtrl");

class ICelebSceneNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual CCelebSkeletonInstance* GetSkeletonInstance(); // slot 9 (+0x48)

    void SetAbsAngles(const QAngle& ang); // src: client.dll:0x719f40
    void SetAbsOrigin(const Vector& pos); // src: client.dll:0x719bf0
    void UpdateWorldSpace();              // src: client.dll:0x259a60

    uint8_t m_Opaque08[0x100]; // +0x008..+0x108 // RULE-EXCEPTION: filler-member, opaque CGameSceneNode fields before m_vecAbsOrigin (+0x108)
    Vector m_vecAbsOrigin;     // +0x108
};
static_assert(offsetof(ICelebSceneNode, m_vecAbsOrigin) == 0x108, "ICelebSceneNode::m_vecAbsOrigin");

class ICelebParticleSystemMgr {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void* GetParticleIndex(const char* pszName, void* pEntity); // slot 5 (+0x28)
};

class ICelebDacNpcEntity : public C_BaseAnimatingOverlay {
public:
    uint8_t m_Opaque898[0xe0];              // +0x898..+0x978 // RULE-EXCEPTION: filler-member, opaque C_DAC_NPC prefix before m_bSuppressPostCombatCelebration (+0x978)
    bool m_bSuppressPostCombatCelebration;  // +0x978 (2424)

    bool IsUnderlord();                                             // src: client.dll:0x62ab10
    HSequence SelectActivity(int32_t nActivity);              // src: client.dll:0x625900
};
static_assert(offsetof(ICelebDacNpcEntity, m_bSuppressPostCombatCelebration) == 0x978, "ICelebDacNpcEntity::m_bSuppressPostCombatCelebration");

extern CCelebGlobalVars* g_pCelebGlobalVars;         // src: client.dll:0x105fa28
extern ICelebParticleSystemMgr* g_pCelebParticleMgr; // src: client.dll:0x10b2e88
extern Vector g_CelebZeroVec;                        // src: client.dll:0x111d0b0

extern void Celeb_CreateParticle(
    void* pParticles,
    void* hParticleDef,
    int32_t nAttachType,
    int32_t nAttachment,
    int32_t nFlags,
    const Vector* pOffset,
    void* pExtra); // src: client.dll:0xbc3600

class C_DAC_NPC_AnimState_PostCombat_Celebration {
public:
    virtual ~C_DAC_NPC_AnimState_PostCombat_Celebration();

    ICelebDacNpcEntity* m_pNpc; // +0x08
    float m_flStartTime;        // +0x10
    bool m_bCelebrating;        // +0x14

    void OnEnter();             // src: client.dll:0x62cae0
};
static_assert(offsetof(C_DAC_NPC_AnimState_PostCombat_Celebration, m_pNpc) == 0x08, "C_DAC_NPC_AnimState_PostCombat_Celebration::m_pNpc");
static_assert(offsetof(C_DAC_NPC_AnimState_PostCombat_Celebration, m_flStartTime) == 0x10, "C_DAC_NPC_AnimState_PostCombat_Celebration::m_flStartTime");
static_assert(offsetof(C_DAC_NPC_AnimState_PostCombat_Celebration, m_bCelebrating) == 0x14, "C_DAC_NPC_AnimState_PostCombat_Celebration::m_bCelebrating");
