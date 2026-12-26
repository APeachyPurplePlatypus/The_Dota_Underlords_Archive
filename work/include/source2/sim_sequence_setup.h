#pragma once
// src: RTTI (.?AVCSimSequenceSetup@@ in server.dll & client.dll);
//      disasm server.dll:0x7880c0 & client.dll:0x76b1d0 (159 B, 36 insns, 2-DLL twin).
// Canonical Source 2 CSimSequenceSetup header.

#include <stddef.h>
#include <stdint.h>

struct SimSeqEntityHandle {
    uint32_t m_Index;

    uint32_t GetEntryIndex() const {
        return (m_Index == 0xFFFFFFFFu) ? 0x7FFFu : (m_Index & 0x7FFFu);
    }
};
static_assert(sizeof(SimSeqEntityHandle) == 4, "SimSeqEntityHandle size");

extern void* SimSeqBuildPose(void* pOwner, void** ppModel, float flCycle, void* pDesc, int32_t nSeq, void* pArg5, int32_t nArg6, void* pArg7, uint32_t nEntIdx, bool bFlag, int32_t nMode); // src: server.dll:0xba3c30
extern void SimSeqApplyPose(void* pOwner, void* pPose, void** ppModel, int32_t nSlot); // src: server.dll:0xba3ac0

class CSimSequenceSetup {
public:
    uint64_t m_nHeader; // +0x00
    void* m_pOwner;     // +0x08
    void** m_ppModel;   // +0x10
    void* m_pDesc;      // +0x18
    bool m_bActive;     // +0x20

    void Setup(float flCycle, int32_t nSeq, void* pArg5, int32_t nArg6, void* pArg7, SimSeqEntityHandle hEnt); // src: server.dll:0x7880c0, client.dll:0x76b1d0
};
static_assert(offsetof(CSimSequenceSetup, m_pOwner) == 0x08, "CSimSequenceSetup::m_pOwner offset");
static_assert(offsetof(CSimSequenceSetup, m_bActive) == 0x20, "CSimSequenceSetup::m_bActive offset");
