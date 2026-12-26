#pragma once
// src: RTTI (.?AVC_DAC_NPC_AnimState_Spawning@@, .?AVC_DAC_NPC_AnimState_Notice@@,
//      .?AVC_DAC_NPC_AnimState_HiddenPostCombat@@ in client.dll:0x62b770, 0x62b820,
//      0x62b8d0, 0x62bda0, 0x62bdf0)
// Canonical Source 2 DAC NPC animation state header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

#include "studio_sequence.h" // HSequence: the one 4-byte sequence handle (was the private CAnimStateHSequence)

class IAnimStateController {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual bool IsSequenceFinished();                     // slot 19 (+0x98)
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void ResetSequence(int32_t nSeq, int32_t nLoop); // slot 23 (+0xb8)
    virtual void GetCurrentSequence(int32_t* pOutSeq);     // slot 24 (+0xc0)
};

extern void AnimState_AddToEntityList(C_BaseEntity* pEnt, int32_t nArg1, int32_t nArg2); // src: client.dll:0x7cdb40

class IAnimStateDacNpc : public C_BaseAnimatingOverlay {
public:
    uint8_t m_Opaque898[0xcb];       // +0x898..+0x963 // RULE-EXCEPTION: filler-member, opaque C_DAC_NPC prefix before notice flags (+0x963)
    bool m_bNoticeFlagA;             // +0x963
    bool m_bNoticeFlagB;             // +0x964
    bool m_bNoticeFlagC;             // +0x965
    uint8_t m_Opaque966[0x64];       // +0x966..+0x9ca // RULE-EXCEPTION: filler-member, opaque C_DAC_NPC fields before spawn-complete flag (+0x9ca)
    bool m_bSpawnComplete;           // +0x9ca
    uint8_t m_Opaque9CB[0x135];      // +0x9cb..+0xb00 // RULE-EXCEPTION: filler-member, opaque C_DAC_NPC fields before dead/hidden flag (+0xb00)
    bool m_bDeadOrHidden;            // +0xb00

    HSequence SelectActivity(int32_t nActivity); // src: client.dll:0x625900
};
static_assert(offsetof(IAnimStateDacNpc, m_bNoticeFlagA) == 0x963, "IAnimStateDacNpc::m_bNoticeFlagA");
static_assert(offsetof(IAnimStateDacNpc, m_bSpawnComplete) == 0x9ca, "IAnimStateDacNpc::m_bSpawnComplete");
static_assert(offsetof(IAnimStateDacNpc, m_bDeadOrHidden) == 0xb00, "IAnimStateDacNpc::m_bDeadOrHidden");

class CAnimStateRoundManager {
public:
    bool IsNoticePhaseActive(); // src: client.dll:0x6828b0
};

extern CAnimStateRoundManager* g_pAnimStateRoundMgr; // src: client.dll:0x115a7f8

class C_DAC_NPC_AnimState_Spawning {
public:
    virtual ~C_DAC_NPC_AnimState_Spawning();
    virtual void OnExit();
    virtual void OnEnter();
    virtual C_DAC_NPC_AnimState_Spawning* OnUpdate(); // slot 3 (+0x18) src: client.dll:0x62b770

    IAnimStateDacNpc* m_pNpc; // +0x08
};
static_assert(offsetof(C_DAC_NPC_AnimState_Spawning, m_pNpc) == 0x08, "C_DAC_NPC_AnimState_Spawning::m_pNpc");

class C_DAC_NPC_AnimState_Notice {
public:
    virtual ~C_DAC_NPC_AnimState_Notice();
    virtual void OnExit();
    virtual void OnEnter();                         // slot 2 (+0x10) src: client.dll:0x62b820
    virtual C_DAC_NPC_AnimState_Notice* OnUpdate(); // slot 3 (+0x18) src: client.dll:0x62b8d0

    IAnimStateDacNpc* m_pNpc; // +0x08
};
static_assert(offsetof(C_DAC_NPC_AnimState_Notice, m_pNpc) == 0x08, "C_DAC_NPC_AnimState_Notice::m_pNpc");

class C_DAC_NPC_AnimState_HiddenPostCombat {
public:
    virtual ~C_DAC_NPC_AnimState_HiddenPostCombat();
    virtual void OnExit();  // slot 1 (+0x08) src: client.dll:0x62bdf0
    virtual void OnEnter(); // slot 2 (+0x10) src: client.dll:0x62bda0

    IAnimStateDacNpc* m_pNpc; // +0x08
};
static_assert(offsetof(C_DAC_NPC_AnimState_HiddenPostCombat, m_pNpc) == 0x08, "C_DAC_NPC_AnimState_HiddenPostCombat::m_pNpc");
