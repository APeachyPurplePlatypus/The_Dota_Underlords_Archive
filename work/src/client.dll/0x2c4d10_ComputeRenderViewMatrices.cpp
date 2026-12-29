#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/render_view_stack.h"
#include "source2/mathlib/view_projection.h"

static void AppendTransform(VMatrix& view, const VMatrix& transform) {
    VMatrix product;
    MatrixMultiply(view, transform, product);
    view = product;
}

static void AppendRotation(VMatrix& result, const Vector& axis, float degrees) {
    VMatrix rotation;
    MatrixBuildRotationAboutAxis(rotation, axis, degrees);
    AppendTransform(result, rotation);
}

static const VMatrix& ViewBasis() {
    static VMatrix basis;
    static bool initialized = false;
    if (!initialized) {
        constexpr float quarterTurn = 90.0f;
        Vector axis(1, 0, 0);
        MatrixBuildRotationAboutAxis(basis, axis, -quarterTurn);
        axis.Init(0, 0, 1);
        AppendRotation(basis, axis, quarterTurn);
        initialized = true;
    }
    return basis;
}

static void AppendViewTranslation(VMatrix& result, const Vector& origin) {
    VMatrix translation;
    MatrixBuildTranslation(translation, Vector(-origin.x, -origin.y, -origin.z));
    AppendTransform(result, translation);
}

static void BuildWorldToView(VMatrix& result, const Vector& origin, const Vector& angles) {
    result = ViewBasis();
    AppendRotation(result, Vector(1, 0, 0), -angles.z);
    AppendRotation(result, Vector(0, 1, 0), -angles.x);
    AppendRotation(result, Vector(0, 0, 1), -angles.y);
    AppendViewTranslation(result, origin);
}

static void BuildViewToProjection(VMatrix& result, const CViewSetup& view, float aspectRatio) {
    const float& nearPlane = view.m_vecUnk420.x;
    const float& farPlane = view.m_vecUnk420.y;
    const float& horizontalFov = view.m_flUnk3e8;
    const bool orthographic = view.m_bUnk3a0;
    if (orthographic) {
        MatrixBuildOrtho(result, view.m_flUnk3a4, view.m_flUnk3a8, view.m_flUnk3ac, view.m_flUnk3b0,
                           nearPlane, farPlane);
    } else if (view.m_bUnk4bc_0) {
        MatrixBuildPerspectiveOffCenterX(result, horizontalFov, aspectRatio, nearPlane, farPlane,
                                         view.m_vecUnk4a8.y, view.m_vecUnk4a8.x, view.m_vecUnk4a8.z, view.m_flUnk4b4);
    } else {
        MatrixBuildPerspective(result, horizontalFov, aspectRatio, nearPlane, farPlane);
    }
}

// src: guess - CRenderGameSystem::Push3DView stores the return value in m_flAspectRatio.
float ComputeRenderViewMatrices(VMatrix* worldToView, VMatrix* viewToProjection,
                                VMatrix* worldToProjection, const CViewSetup& view) {
    float aspectRatio = view.m_flAspectRatio;
    if (aspectRatio == 0.0f)
        aspectRatio = view.m_nHeight ? static_cast<float>(view.m_nWidth) / view.m_nHeight : 1.0f;

    BuildWorldToView(*worldToView, view.m_vecUnk3f0, view.m_vecUnk414);
    BuildViewToProjection(*viewToProjection, view, aspectRatio);
    MatrixMultiply(*viewToProjection, *worldToView, *worldToProjection);
    return aspectRatio;
}
