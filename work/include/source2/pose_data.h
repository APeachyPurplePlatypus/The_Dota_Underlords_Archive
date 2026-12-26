#pragma once
// The bone transforms of a model, moved out of navlib_p20.h. src: server.dll:0xba3e50 (CPoseData::CopyFrom)
#include <stdint.h>

class CStudioModelData;
struct CTransform;

extern int StudioModelGetBoneCount(const CStudioModelData* pModel, int nLod); // src: server.dll:0xb9d670
// guess: name. Where a part of the pose memory begins: 0 = the transforms (always 0), 1 and 2 = what follows them
extern uint32_t StudioModelGetPosePartOffset(const CStudioModelData* pModel, int nPart); // src: server.dll:0xb9d6b0

struct CPoseData {
    CStudioModelData* const* m_ppModelData; // +0x00
    void* m_pBoneTransforms;                // +0x08
    void* m_pBoneMaskBits;                  // +0x10

    // Both expanded in server.dll:0x78a850. guess: names
    int GetBoneCount() const {
        if (!m_ppModelData)
            return 0;
        return StudioModelGetBoneCount(*m_ppModelData, 0);
    }
    CTransform* GetTransforms() const {
        if (!m_ppModelData)
            return nullptr;
        uint8_t* pMemory = static_cast<uint8_t*>(m_pBoneTransforms);
        return reinterpret_cast<CTransform*>(pMemory + StudioModelGetPosePartOffset(*m_ppModelData, 0));
    }

    void CopyFrom(const CPoseData& src);    // src: server.dll:0xba3e50 (122 B)
};
static_assert(sizeof(CPoseData) == 0x18, "CPoseData size");
