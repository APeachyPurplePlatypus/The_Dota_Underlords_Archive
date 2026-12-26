// src: imp:tier0.dll!Warning; str "GetEyePosition() Can't get pstudiohdr ptr!\n", "".
// Reconstructed Source 2 Server NavLib & Studio Sequence Helpers Translation Unit.

#include "source2/navlib_p20.h"

// ---------------------------------------------------------------------------
// 1. Studio sequence helpers (server.dll:0xba1130, 0xba1180)
// ---------------------------------------------------------------------------
void GetEyePosition(const CStudioHdr* pStudioHdr, NavVector3& vEyePos) {
    if (!pStudioHdr) {
        Warning("GetEyePosition() Can't get pstudiohdr ptr!\n");
        return;
    }
    vEyePos = pStudioHdr->GetEyePosition();
}

const char* GetSequenceName(const CStudioHdr* pStudioHdr, int nSequence) {
    if (!pStudioHdr) {
        return "";
    }
    const StudioSeqNameEntry_t* pEntry = StudioHdrFindSeqName(pStudioHdr, nSequence, 0);
    if (!pEntry) {
        return "";
    }
    return pEntry->m_pszName ? pEntry->m_pszName : "";
}

// ---------------------------------------------------------------------------
// 2. CPoseData::CopyFrom (server.dll:0xba3e50, 122 B)
// ---------------------------------------------------------------------------
void CPoseData::CopyFrom(const CPoseData& src) {
    CStudioModelData* const* ppModel = m_ppModelData;
    if (!ppModel || ppModel != src.m_ppModelData) {
        return;
    }
    const CStudioModelData* pModel = *ppModel;
    int nBones = StudioModelGetBoneCount(pModel, 0);
    memcpy(m_pBoneTransforms, src.m_pBoneTransforms, static_cast<size_t>(nBones * 32));
    int nBits = StudioModelGetBitFlagCount(pModel);
    memcpy(m_pBoneMaskBits, src.m_pBoneMaskBits, static_cast<size_t>((nBits + 31) / 32) * 4);
}

// ---------------------------------------------------------------------------
// 3. CNavBitStream::Init (server.dll:0xba3ed0, 105 B)
// ---------------------------------------------------------------------------
void CNavBitStream::Init(int nMode, CNavBitBuffer* pBuffer) {
    m_nState = 0;
    m_nMode = nMode;
    m_bOwnsBuffer = (pBuffer == nullptr);
    if (!pBuffer) {
        pBuffer = new CNavBitBuffer(0x2000, nullptr, 0, false);
    }
    m_pBuffer = pBuffer;
    m_nCurBit = 0;
    m_pCursor = nullptr;
    m_pEnd = nullptr;
}
