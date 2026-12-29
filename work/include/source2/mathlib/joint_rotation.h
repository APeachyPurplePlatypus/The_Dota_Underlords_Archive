#pragma once

#include "source2/mathlib_types.h"

Quaternion QuaternionNormalizeCopy(const Quaternion& rotation); // src: client.dll:0xadbb70, server.dll:0xb8da50
void QuaternionConjugate(const Quaternion& rotation, Quaternion& conjugate); // src: guess - client.dll:0xadb560 negates x, y and z.

inline Quaternion ComposeJointRotation(const Quaternion& local, const Quaternion& world) {
    Quaternion result;
    result.x = local.x * world.w + local.y * world.z - local.z * world.y + local.w * world.x;
    result.y = -local.x * world.z + local.y * world.w + local.z * world.x + local.w * world.y;
    result.z = local.x * world.y - local.y * world.x + local.z * world.w + local.w * world.z;
    result.w = -local.x * world.x - local.y * world.y - local.z * world.z + local.w * world.w;
    return result;
}
