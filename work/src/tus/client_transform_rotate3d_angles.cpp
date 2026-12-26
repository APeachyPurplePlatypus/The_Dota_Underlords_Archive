// src: client.dll panorama::CTransformRotate3D (see the header). Area panorama.
#include "../client.dll/include/w168_panorama_transform.h"

namespace panorama {

// client.dll:0x12e750. guess: parameter names. The transform parser (0xb3b330) gives it the axis scaled by the angle.
CTransformRotate3D::CTransformRotate3D(float flPitch, float flYaw, float flRoll) {
    QAngle angles;
    angles.x = flPitch;
    angles.y = flYaw;
    angles.z = flRoll;
    AngleQuaternion(angles, m_quat);
}

} // namespace panorama
