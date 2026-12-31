// src: guess - CUtlVector<ModelBoneInfo_t>::InsertMultipleBefore(int elem, int num)
//      (server.dll:0xba50e0, 377 B, 6 chained chunks; grows the vector, shifts elements right,
//      then default-constructs `num` ModelBoneInfo_t elements at [elem..elem+num)).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/mathlib_types.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern Vector vec3_origin;       // src: server.dll:0x12557a0
extern Quaternion quat_identity; // src: server.dll:0x1134be0

struct ModelBoneInfo_t {
    CUtlString m_name;    // +0x00
    int m_nParent;        // +0x08
    Vector m_vPos;        // +0x0c
    Quaternion m_qRot;    // +0x18

    ModelBoneInfo_t()
        : m_nParent(-1)
        , m_vPos(vec3_origin)
        , m_qRot(quat_identity)
    {}
};
static_assert(sizeof(ModelBoneInfo_t) == 0x28, "ModelBoneInfo_t size");

template int CUtlVector<ModelBoneInfo_t>::InsertMultipleBefore(int elem, int num);
