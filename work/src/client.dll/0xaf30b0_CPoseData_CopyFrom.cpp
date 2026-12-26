// client.dll copy of CPoseData::CopyFrom (modellib; declarations from the frozen source2/navlib_p20.h).
// src: client.dll:0xaf30b0 (122 B); same body as the server.dll copy 0xba3e50 (work/src/tus/navlib_p20.cpp).
//      Callees: client.dll:0xaec3d0 (StudioModelGetBoneCount), 0xaee520 (StudioModelGetBitFlagCount), memcpy.
// Area recipe (client >= 0xa44650 library area): 14.29.30037 --profile valve -- /fp:fast /Iwork/include.

#include "source2/navlib_p20.h"

// src: client.dll:0xaf30b0 (122 B)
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
