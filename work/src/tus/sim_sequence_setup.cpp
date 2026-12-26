// src: RTTI (.?AVCSimSequenceSetup@@);
//      disasm server.dll:0x7880c0 & client.dll:0x76b1d0 (159 B, 36 insns, 2-DLL twin = 318 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/sim_sequence_setup.h"

void CSimSequenceSetup::Setup(float flCycle, int32_t nSeq, void* pArg5, int32_t nArg6, void* pArg7, SimSeqEntityHandle hEnt) {
    m_bActive = true;
    void* pModel = *m_ppModel;
    void* pPose = SimSeqBuildPose(m_pOwner, &pModel, flCycle, m_pDesc, nSeq, pArg5, nArg6, pArg7, hEnt.GetEntryIndex(), false, 1);
    if (pPose) {
        SimSeqApplyPose(m_pOwner, pPose, m_ppModel, -1);
    }
}
