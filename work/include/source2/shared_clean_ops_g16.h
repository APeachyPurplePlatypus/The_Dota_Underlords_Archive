#pragma once
// src: disasm server.dll / client.dll / host.dll clean shared 2-DLL & 3-DLL utilities:
//      CSimSequenceSetupLayerOps::SetupLayer:        S:0x788160/C:0x76b270 (122 B x2)
//      InvokeDelegateThunk5:                         S:0x76fdb0/C:0x724650 (35 B x2, exact-refs)
//      InitSharedTypeSlot3:                          S:0x5c700/C:0x2cbf0 (27 B x2)
//      InitSharedTypeSlot6:                          S:0x5c740/C:0x2cc30 (27 B x2)
//      CSharedTargetForwarder::ForwardToTarget:      S:0x7564f0/C:0x713fc0 (26 B x2)
//      CContainedHealthComponentHelper::Destroy:     S:0xafc50/C:0x255700 (25 B x2)
//      CheckSharedBoolFlag:                          S:0x3badb0/C:0x27a250 (23 B x2)
//      InitSharedBoolSetting:                        3-DLL S:0x95150/C:0x73c60/H:0x32b0 (20 B x3)
//      reuses frozen sim_sequence_setup.h read-only (0 shadow structs, 0 ODR).
// Canonical Source 2 shared sim-sequence, delegate, & flag helpers header.

#include <stddef.h>
#include <stdint.h>

#include "source2/sim_sequence_setup.h"

extern void* SimSeqBuildLayerPose(void* pOwner, int32_t nSeq, void** ppModel, float flCycle, void* pDesc, uint32_t nEntIdx, bool bFlag, int32_t nMode); // src: server.dll:0xba3b50

class CSimSequenceSetupLayerOps : public CSimSequenceSetup {
public:
    void SetupLayer(int32_t nSeq, float flCycle, SimSeqEntityHandle hEnt);
};

typedef void* (*DelegateThunk5Fn_t)(void* pArg1, void* pArg2, void* pArg3, void* pArg4);
void* InvokeDelegateThunk5(DelegateThunk5Fn_t pfn, void* pArg1, void* pArg2, void* pArg3, void* pArg4);

int32_t QuerySharedTypeSlotCount(int32_t nKind); // src: server.dll:0xb8ee40
extern int32_t g_nSharedTypeSlot3;               // src: server.dll:0x1279684
extern int32_t g_nSharedTypeSlot6;               // src: server.dll:0x127a760

void InitSharedTypeSlot3();
void InitSharedTypeSlot6();

void ProcessSharedTargetArg(void* pTarget, void* pArg); // src: server.dll:0x76b210

struct CSharedTargetForwarder {
    virtual ~CSharedTargetForwarder();

    void* m_pOwner;  // +0x08
    void* m_pTarget; // +0x10

    int32_t ForwardToTarget(void* pUnused, void* pArg);
};
static_assert(offsetof(CSharedTargetForwarder, m_pTarget) == 0x10, "m_pTarget offset");

extern void* g_pContainedComponentPool;          // src: server.dll:0x11177e8
void ReleaseContainedComponentPool(void* pPool); // src: server.dll:0xbd9e10

class CContainedHealthComponentHelper {
public:
    void PreDestroyContained(); // src: server.dll:0x095180
    void DestroyContained();    // src: server.dll:0x0afc50, client.dll:0x255700
};

int32_t QuerySharedFlagRaw(void* pObj, void* pKey, int32_t nDefault); // src: server.dll:0x3badd0
bool CheckSharedBoolFlag(void* pObj, void* pKey, bool bDefault);

extern bool g_bSharedBoolSetting; // src: server.dll:0x125e2d0
bool QuerySharedBoolSetting();    // src: server.dll:0xc30360
void InitSharedBoolSetting();
