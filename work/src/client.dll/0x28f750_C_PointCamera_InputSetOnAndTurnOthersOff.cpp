// src: str "InputSetOnAndTurnOthersOff" in C_PointCamera data description at client.dll:0x29057a-0x29059d
#include "include/w156_client_point_camera.h"
#include "source2/entity_instance_iter.h"

// client.dll:0x28f750 (137 B)
void C_PointCamera::InputSetOnAndTurnOthersOff(inputdata_t& inputdata) {
    constexpr const char* cameraClassName = "point_camera";
    C_PointCamera* pCamera = nullptr;
    do {
        EntityInstanceByClassIter_t cameras(pCamera, cameraClassName);
        pCamera = static_cast<C_PointCamera*>(cameras.Next());
        if (pCamera) {
            pCamera->m_bIsOn = false;
            if (pCamera->IsEntityInterpolating() && pCamera->m_bActive)
                pCamera->m_bActive = false;
        }
    } while (pCamera);
    m_bIsOn = true;
}
