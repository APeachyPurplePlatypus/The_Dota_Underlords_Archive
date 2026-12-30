#include "source2/panorama_style_p16.h"
#include "source2/mathlib_vecmat.h"
#include "source2/mathlib/vector_inlines.h"

namespace panorama {

// src: guess - client.dll:0xbaea40 blends decomposed transform components.
VMatrix InterpolateTransformMatrix(VMatrix matFrom, VMatrix matTo, float flProgress) {
    DecomposedMatrix_t from, to;
    DecomposeTransformMatrix(from, matFrom);
    DecomposeTransformMatrix(to, matTo);

    constexpr int axisCount = 3;
    for (int axis = 0; axis < axisCount; ++axis) {
        from.m_vecTranslation[axis] += (to.m_vecTranslation[axis] - from.m_vecTranslation[axis]) * flProgress;
        from.m_vecScale[axis] += (to.m_vecScale[axis] - from.m_vecScale[axis]) * flProgress;
    }
    VectorLerp(from.m_vecSkew, to.m_vecSkew, flProgress, from.m_vecSkew);
    QuaternionSlerp(from.m_qRotation, to.m_qRotation, flProgress, from.m_qRotation);
    return ComposeTransformMatrix(from);
}

}
