// server.dll:0xb9f420 / client.dll:0xaee320 (344 B): CStudioHdr::LookupSequence
// server.dll:0xb9f300 / client.dll:0xaee200 (285 B): CStudioHdr::LookupPoseParameter
// server.dll:0xb9dfa0 / client.dll:0xaecd20 (169 B): CStudioHdr::FindBodygroupByName
// server.dll:0xb9e890 / client.dll:0xaed700 (179 B): CStudioHdr::FindMeshGroupMask
// src: public Source SDK 2013 game/shared/animation.cpp (LookupSequence) and baseanimating.cpp (LookupPoseParameter);
//      the dictionaries are those of tier1/utlhashdict.h
#include "source2/interfaces/istringtokensystem.h"
#include "source2/studio_hdr.h"

HSequence CStudioHdr::LookupSequence(const char* pszName) const {
    if (m_pSequenceGroup) {
        UtlHashHandle_t i = m_pSequenceGroup->GetSequenceNames().Find(pszName);
        if (i != m_pSequenceGroup->GetSequenceNames().InvalidIndex())
            return HSequence{m_pSequenceGroup->GetSequenceNames()[i]};
    }
    return HSequence{-1};
}

int CStudioHdr::LookupPoseParameter(const char* pszName) const {
    if (m_pSequenceGroup) {
        UtlHashHandle_t i = m_pSequenceGroup->m_PoseParameterNames.Find(pszName);
        if (i != m_pSequenceGroup->m_PoseParameterNames.InvalidIndex())
            return m_pSequenceGroup->m_PoseParameterNames[i];
    }
    return -1;
}

int CStudioHdr::FindBodygroupByName(const char* pszName) const {
    CUtlStringToken token = MakeStringToken(pszName);
    for (int i = 0; i < m_Bodygroups.Count(); i++) {
        if (token.m_nHashCode == m_Bodygroups[i].m_nNameHash)
            return i;
    }
    return -1;
}

uint64_t CStudioHdr::FindMeshGroupMask(const char* pszName) const {
    CUtlStringToken token = MakeStringToken(pszName);
    for (int i = 0; i < m_MeshGroupNameHashes.Count(); i++) {
        if (token.m_nHashCode == m_MeshGroupNameHashes[i])
            return 1ull << i;
    }
    return ~0ull;
}
