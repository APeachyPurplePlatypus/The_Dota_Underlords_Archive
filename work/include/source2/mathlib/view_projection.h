#pragma once
#include "source2/mathlib_vmatrix.h"

// src: work/src/server.dll/0xb8fb30_mathlib_vmatrix.cpp for the rotation and perspective signatures.
// src: guess - translation and multiplication names from Source SDK mathlib/vmatrix.h.
void MatrixBuildRotationAboutAxis(VMatrix& result, const Vector& axis, float degrees); // client.dll:0xade640
void MatrixBuildTranslation(VMatrix& result, const Vector& translation); // client.dll:0xade6a0
void MatrixMultiply(const VMatrix& left, const VMatrix& right, VMatrix& result); // client.dll:0xadead0
void MatrixBuildPerspective(VMatrix& result, double horizontalFov, double aspectRatio,
                             double nearPlane, double farPlane); // client.dll:0xade530
void MatrixBuildPerspectiveOffCenterX(VMatrix& result, double horizontalFov, double aspectRatio,
                                      double nearPlane, double farPlane, double bottom, double top,
                                      double left, double right); // client.dll:0xade310
