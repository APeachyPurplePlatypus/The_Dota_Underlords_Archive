// src: RTTI .?AVC_ServerRagdollAttached@@, secondary base IBoneTransformOverride slot 0;
//      public Source SDK C_ServerRagdollAttached parent-offset blend (0.2 s) + RemapValClamped
#include "source2/client_server_ragdoll.h"
#include "source2/mathlib_types.h"

// src: public Source SDK mathlib.h (fsel + clamp + RemapValClamped)
static inline float fsel(float fComparand, float fValGE, float fLT) {
    return fComparand >= 0.0f ? fValGE : fLT;
}

static inline float ClampVal(float val, float minVal, float maxVal) {
    if (val < minVal)
        val = minVal;
    if (val > maxVal)
        val = maxVal;
    return val;
}

static inline float RemapValClamped(float val, float A, float B, float C, float D) {
    float cVal = (A == B) ? fsel(val - B, 1.0f, 0.0f) : (val - A) / (B - A);
    cVal = ClampVal(cVal, 0.0f, 1.0f);
    return C + (D - C) * cVal;
}

static inline void MatrixGetColumn(const matrix3x4_t& in, int column, Vector& out) {
    out.x = in.m_flMatVal[0][column];
    out.y = in.m_flMatVal[1][column];
    out.z = in.m_flMatVal[2][column];
}

static inline void MatrixSetColumn(const Vector& in, int column, matrix3x4_t& out) {
    out.m_flMatVal[0][column] = in.x;
    out.m_flMatVal[1][column] = in.y;
    out.m_flMatVal[2][column] = in.z;
}

static inline void VectorMA(const Vector& start, float scale, const Vector& direction, Vector& dest) {
    dest.x = start.x + direction.x * scale;
    dest.y = start.y + direction.y * scale;
    dest.z = start.z + direction.z * scale;
}

// client.dll:0x893750 (340 B)
int C_ServerRagdollAttached::OnBoneTransformOverride(
    CSkeletonInstance* pSkeleton,
    int nBoneIndex,
    const matrix3x4_t& matBoneToWorld,
    void* pTransform,
    bool* pbFlag,
    const matrix3x4_t* pParentToWorld,
    matrix3x4_t& matOut)
{
    int nResult = C_ServerRagdoll::OnBoneTransformOverride(
        pSkeleton, nBoneIndex, matBoneToWorld, pTransform, pbFlag, pParentToWorld, matOut);
    if (!nResult)
        return 0;

    if (m_bHasParent) {
        float flFrac = RemapValClamped(ReadClientCurTime(), m_parentTime, (float)(m_parentTime + 0.2), 1.0f, 0.0f);
        Vector vecPos;
        MatrixGetColumn(matOut, 3, vecPos);
        VectorMA(vecPos, flFrac, m_vecOffset, vecPos);
        MatrixSetColumn(vecPos, 3, matOut);
    }

    return nResult;
}
