// CBaseLightProbeVolume: ambient light from an octree of ambient cubes.
// src: server.dll:0x3b6ef0, 0x3c3340; client.dll:0x275710

#include <string.h>

#include "../../include/source2/color.h"
#include "../../include/source2/base_light_probe_volume.h"
#include "../../include/source2/mathlib/vector_inlines.h"

// src: public SDK mathlib/mathlib.h (fsel, RemapValClamped) and tier0/basetypes.h (clamp)
inline float fsel(float fComparand, float fValGE, float fLT) { return fComparand >= 0 ? fValGE : fLT; }

template <class T>
T clamp(T const& val, T const& minVal, T const& maxVal) {
    if (val < minVal)
        return minVal;
    else if (val > maxVal)
        return maxVal;
    else
        return val;
}

inline float RemapValClamped(float val, float A, float B, float C, float D) {
    if (A == B)
        return fsel(val - B, D, C);
    float cVal = (val - A) / (B - A);
    cVal = clamp(cVal, 0.0f, 1.0f);
    return C + (D - C) * cVal;
}

void CBaseLightProbeVolume::GetAmbientCube(AmbientCube_t& ambientCube, const Vector& vPosition) const {
    memset(&ambientCube, 0, sizeof(ambientCube));

    Vector vNormalizedPos;
    vNormalizedPos.x = RemapValClamped(vPosition.x, m_vBoxMins.x, m_vBoxMaxs.x, 0.0f, 1.0f);
    vNormalizedPos.y = RemapValClamped(vPosition.y, m_vBoxMins.y, m_vBoxMaxs.y, 0.0f, 1.0f);
    vNormalizedPos.z = RemapValClamped(vPosition.z, m_vBoxMins.z, m_vBoxMaxs.z, 0.0f, 1.0f);

    AmbientCube_t noLight;
    memset(&noLight, 0, sizeof(noLight));

    float flWeights[64];
    int nIndices[64];
    int nCorners = m_Octree.GetInterpolationWeights(nIndices, flWeights, vNormalizedPos);
    for (int i = 0; i < nCorners; ++i) {
        int nIndex = nIndices[i];
        float flWeight = flWeights[i];
        const AmbientCube_t& corner = m_CornerAmbientCubes.Get(nIndex, noLight);
        for (int nSide = 0; nSide < AmbientCube_t::SIDE_COUNT; ++nSide) {
            Vector& vColor = ambientCube.m_vColors[nSide];
            vColor += corner.m_vColors[nSide] * flWeight;
        }
    }
    for (int nSide = 0; nSide < AmbientCube_t::SIDE_COUNT; ++nSide) {
        Vector& vColor = ambientCube.m_vColors[nSide];
        vColor *= m_vLinearColor;
    }
}

// The caller in the shipped modules is LoadOctree (server.dll:0x3b6b30), which is parked.
template int CUtlHashtable<int, AmbientCube_t>::DoInsert(int key, uint32_t hash);
