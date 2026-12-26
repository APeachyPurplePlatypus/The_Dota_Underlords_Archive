// src: guess - CUtlVector<ModelBoneInfo_t>::~CUtlVector (companion to 0xba4f50_PopulateBoneInfoList.cpp;
//      server.dll:0xba4960, 180 B, 3 chunks; destroys 0x28-byte ModelBoneInfo_t elements and purges memory).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib_types.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct ModelBoneInfo_t {
    CUtlString m_name; // +0x00
    int m_nParent;     // +0x08
    Vector m_vPos;     // +0x0c
    Quaternion m_qRot; // +0x18
};
static_assert(sizeof(ModelBoneInfo_t) == 0x28, "ModelBoneInfo_t size");

template CUtlVector<ModelBoneInfo_t>::~CUtlVector();
