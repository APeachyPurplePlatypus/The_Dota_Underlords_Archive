// src: str (skeletoninstance.cpp via callee client.dll:0x76c600)
#include <stddef.h>
#include <stdint.h>

struct BoneTransformData {
    void* m_pData0;      // +0x00
    void* m_pData1;      // +0x08
    uint16_t m_nCount;   // +0x10
    bool m_bOwned;       // +0x12
};

class CSkeletonInstance {
public:
    void CalcWorldSpaceBones(uint32_t boneMask); // src: client.dll:0x76c600
    BoneTransformData GetBoneTransforms(uint32_t boneMask); // src: guess - CalcWorldSpaceBones and return non-owning slice (client.dll:0x2f6df0)

    uint8_t m_lead[0x1f0];
    void* m_pBoneData0;       // +0x1f0
    void* m_pBoneData1;       // +0x1f8
    uint32_t m_nBoneFlags;    // +0x200
    uint16_t m_nBoneCount;    // +0x204
};

BoneTransformData CSkeletonInstance::GetBoneTransforms(uint32_t boneMask) {
    CalcWorldSpaceBones(boneMask);
    BoneTransformData out;
    out.m_pData0 = m_pBoneData0;
    out.m_pData1 = m_pBoneData1;
    out.m_nCount = m_nBoneCount;
    out.m_bOwned = false;
    return out;
}
