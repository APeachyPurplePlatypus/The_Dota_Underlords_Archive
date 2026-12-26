// src: C_PointCamera data description client.dll:0x28f8f0 (InputSetOff, InputForceInactive), schema C_PointCamera
#include "include/w156_client_point_camera.h"

// client.dll:0x28f7f0 (47 B)
void C_PointCamera::InputSetOff(inputdata_t& inputdata) {
    m_bIsOn = false;
    if (IsEntityInterpolating()) {
        if (m_bActive)
            m_bActive = false;
    }
}

// client.dll:0x28f8a0 (59 B)
void C_PointCamera::InputForceInactive(inputdata_t& inputdata) {
    m_bIsOn = false;
    if (IsEntityInterpolating()) {
        if (m_bActive)
            m_bActive = false;
    }
    v061(); // slot 61 (+0x1e8)
}
