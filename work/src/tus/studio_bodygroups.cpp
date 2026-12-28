// The mesh groups of a model for a set of bodygroup choices.
// src: server.dll:0xba3570 (called at 0x7047fe), server.dll:0xba36a0 (client.dll:0xaf2750);
//      public Source SDK 2013 game/shared/animation.cpp (SetBodygroup) and
//      game/server/baseanimating.cpp (bodygroups by name)
#include "source2/kv3_transfer_load.h"
#include "source2/resource_strong_handle.h"
#include "source2/studio_hdr.h"

const char* KV3_GetMemberName(const KeyValues3* pKV, int nIndex); // src: server.dll:0xb5e8f0

// SDK animation.cpp, on the 64 mesh group bits of Source 2. A value out of range takes the first choice.
static inline void SetBodygroup(const CStudioHdr* pstudiohdr, uint64_t& nMeshGroupMask, int iGroup, int iValue) {
    if (iGroup >= pstudiohdr->GetNumBodyGroups()) {
        return;
    }
    if (iValue >= pstudiohdr->GetBodygroupCount(iGroup)) {
        iValue = 0;
    }
    uint64_t nGroupMask = pstudiohdr->GetBodygroupMask(iGroup);
    nMeshGroupMask = (nMeshGroupMask & ~nGroupMask) | pstudiohdr->GetBodygroupChoiceMask(iGroup, iValue);
}

// guess: names. The choices of the bodygroups by name; a group that is not listed takes its first choice.
class CBodygroupChoices {
public:
    uint64_t ComputeMeshGroupMask(const ResourceHandle_t& hModel) const;
    void LoadFromKV3(const KeyValues3* pKV); // guess: name; src: server.dll:0xba36a0

private:
    struct Choice_t {
        Choice_t() : m_nChoice(-1) {}
        CUtlString m_strBodygroup; // +0x00
        int m_nChoice;             // +0x08
    };

    int FindChoice(const char* pszBodygroup) const {
        for (const Choice_t& choice : m_Choices) {
            if (choice.m_strBodygroup.IsEqual_CaseInsensitive(pszBodygroup)) {
                return choice.m_nChoice;
            }
        }
        return 0;
    }

    CUtlVector<Choice_t> m_Choices; // +0x00
};

// server.dll:0xba3570. All mesh groups without a model.
uint64_t CBodygroupChoices::ComputeMeshGroupMask(const ResourceHandle_t& hModel) const {
    const CStudioHdr* pModel = hModel ? static_cast<const CStudioHdr*>(hModel->m_pData) : nullptr;
    if (!pModel) {
        return ~0ull;
    }

    int nBodygroups = pModel->GetNumBodyGroups();
    uint64_t nMask = pModel->GetDefaultMeshGroupMask();
    for (int i = 0; i < nBodygroups; ++i) {
        SetBodygroup(pModel, nMask, i, FindChoice(pModel->GetBodygroupName(i)));
    }
    return nMask;
}

// server.dll:0xba36a0 (client.dll:0xaf2750). Loads bodygroup name -> choice index pairs from a KV3 table.
void CBodygroupChoices::LoadFromKV3(const KeyValues3* pKV) {
    m_Choices.RemoveAll();
    for (int i = 0; i < pKV->GetMemberCount(); ++i) {
        Choice_t* pChoice = m_Choices.AddToTailGetPtr();
        pChoice->m_strBodygroup = KV3_GetMemberName(pKV, i);
        pChoice->m_nChoice = KV3_GetNumber<int>(const_cast<KeyValues3*>(pKV)->GetMemberByIndex(i));
    }
}
