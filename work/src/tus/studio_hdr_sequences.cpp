// Sequence and pose parameter queries of CStudioHdr
// src: server.dll:0xb9d0a0, 0xb9d120 (called for both ends by the transition search 0xba13c0, as EntryNode and ExitNode are in
//      the SDK's FindTransitionSequence), 0xb9f1a0, 0xb9f220, 0xb9cf80;
//      client.dll:0xaeba80, 0xaebb00, 0xaedfe0, 0xaee060, 0xaeb960; public Source SDK 2013 studio.cpp, bone_setup.cpp
#include <math.h>
#include "source2/studio_hdr.h"

template <class T>
static inline T Max(T a, T b) { return a > b ? a : b; }
template <class T>
static inline T Min(T a, T b) { return a < b ? a : b; }

// server.dll:0xba03b0; public Source SDK 2013 studio.cpp
const mstudioposeparamdesc_t& CStudioHdr::pPoseParameter(int i) const {
    return m_pSequenceGroup->m_PoseParameters[i];
}

// server.dll:0xb9d630, client.dll:0xaec390
CUtlSymbolLarge CStudioHdr::GetSequenceGroupName() const {
    CUtlSymbolLarge name;
    if (SequencesAvailable()) {
        name = m_pSequenceGroup->GetName();
    }
    return name;
}

// server.dll:0xb9d5e0, client.dll:0xaec040; the callers go on with GetNextSequence (client.dll:0xaee4c0)
HSequence CStudioHdr::GetFirstSequence() const {
    if (SequencesAvailable() && GetNumSeq() > 0) {
        return HSequence{0};
    }
    return HSequence{-1};
}

// server.dll:0xb9f590, client.dll:0xaee4c0
HSequence CStudioHdr::GetNextSequence(HSequence hSequence) const {
    int nSequence = hSequence.m_Value;
    if (SequencesAvailable() && nSequence >= 0 && nSequence < GetNumSeq() - 1) {
        return HSequence{nSequence + 1};
    }
    return HSequence{-1};
}

bool CStudioHdr::IsValidSequence(HSequence hSequence) const {
    return SequencesAvailable() && hSequence.m_Value >= 0 && hSequence.m_Value < GetNumSeq();
}

// An invalid handle gives the first sequence, a model without sequences the empty one.
// server.dll:0xba03e0, client.dll:0xaef2b0
ISequence* CStudioHdr::pSeqdesc(HSequence hSequence) const {
    if (!SequencesAvailable()) {
        return &g_EmptySequence;
    }
    uint32_t nSequence = static_cast<uint32_t>(hSequence.m_Value);
    if (static_cast<int>(nSequence) < 0 || static_cast<int>(nSequence) >= GetNumSeq()) {
        nSequence = 0;
    }
    return m_pSequenceGroup->GetSequences()[static_cast<int>(nSequence)];
}

// The same with IsValidSequence, as expanded in the three queries below.
inline ISequence* CStudioHdr::GetSequenceOrFirst(HSequence hSequence) const {
    if (!SequencesAvailable()) {
        return &g_EmptySequence;
    }
    int nSequence = IsValidSequence(hSequence) ? hSequence.m_Value : 0;
    return m_pSequenceGroup->GetSequences()[nSequence];
}

int CStudioHdr::EntryNode(HSequence hSequence) const { return GetSequenceOrFirst(hSequence)->GetEntryNode(); }

int CStudioHdr::ExitNode(HSequence hSequence) const { return GetSequenceOrFirst(hSequence)->GetExitNode(); }

bool CStudioHdr::IsSequenceLooping(HSequence hSequence) const {
    if (!SequencesAvailable()) {
        return false;
    }
    return GetSequenceOrFirst(hSequence)->IsLooping();
}

// server.dll:0xb9ec70
int CStudioHdr::GetNumPoseParameters() const { return m_pSequenceGroup ? m_pSequenceGroup->m_PoseParameters.Count() : 0; }

float Studio_SetPoseParameter(const CStudioHdr* pStudioHdr, int iParameter, float flValue, float& ctlValue) {
    if (iParameter < 0 || iParameter >= pStudioHdr->GetNumPoseParameters()) {
        ctlValue = 0;
        return 0;
    }
    const mstudioposeparamdesc_t& PoseParam = pStudioHdr->pPoseParameter(iParameter);
    if (PoseParam.loop) {
        float wrap = (PoseParam.start + PoseParam.end) / 2.0f + PoseParam.loop / 2.0f;
        float shift = PoseParam.loop - wrap;
        flValue = flValue - PoseParam.loop * floorf((flValue + shift) / PoseParam.loop);
    }
    ctlValue = Min(Max((flValue - PoseParam.start) / (PoseParam.end - PoseParam.start), 0.0f), 1.0f);
    return ctlValue * (PoseParam.end - PoseParam.start) + PoseParam.start;
}
