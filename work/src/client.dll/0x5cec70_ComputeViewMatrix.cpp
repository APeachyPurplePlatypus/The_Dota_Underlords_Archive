#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib_vmatrix.h"
#include "source2/mathlib_vector_inlines.h"

extern Vector vec3_origin; // src: client.dll:0x111d0b0

static inline void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix) {
    AngleMatrix(angles, matrix);
    MatrixSetColumn(position, 3, matrix);
}

// src: guess - ComputeViewMatrix (client.dll:0x5cec70, 387 B)
void ComputeViewMatrix(VMatrix* view, const Vector& origin, const QAngle& angles) {
    matrix3x4_t rotation;
    AngleMatrix(angles, vec3_origin, rotation);
    VMatrix cameraToWorld(rotation);

    const Vector forward = cameraToWorld.GetForward();
    const Vector left = cameraToWorld.GetLeft();
    const Vector up = cameraToWorld.GetUp();
    cameraToWorld.SetBasisVectors(Vector(-left.x, -left.y, -left.z), up, forward);

    *view = cameraToWorld.Transpose();

    Vector translation;
    view->V3Mul(origin, translation);
    VectorScale(translation, -1.0f, translation);
    view->SetTranslation(translation);
    (*view)[3][0] = (*view)[3][1] = (*view)[3][2] = 0.0f;
    (*view)[3][3] = 1.0f;
}
