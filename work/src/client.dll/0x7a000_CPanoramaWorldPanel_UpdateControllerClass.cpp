// src: str "ViveController" .. "GenericTrackedController". guess: function name.
#include "source2/client_prop_vr_hand.h"
#include "source2/client_worldpanel.h"

// client.dll:0x7a000 (456 B)
void CPanoramaWorldPanel::UpdateControllerClass() {
    int nControllerType = 0;
    if (g_pVRSystemB) {
        nControllerType = g_pVRSystemB->GetControllerType(0);
    }

    m_pWindow->RemoveClass("ViveController");
    m_pWindow->RemoveClass("TouchController");
    m_pWindow->RemoveClass("RiftSController");
    m_pWindow->RemoveClass("KnucklesEV1_3Controller");
    m_pWindow->RemoveClass("KnucklesController");
    m_pWindow->RemoveClass("WinMRController");
    m_pWindow->RemoveClass("WinMRControllerSamsung");
    m_pWindow->RemoveClass("CosmosController");
    m_pWindow->RemoveClass("GamepadController");
    m_pWindow->RemoveClass("GenericTrackedController");

    switch (nControllerType) {
        case VR_CONTROLLER_VIVE:
            m_pWindow->AddClass("ViveController");
            break;
        case VR_CONTROLLER_TOUCH:
            m_pWindow->AddClass("TouchController");
            break;
        case VR_CONTROLLER_RIFT_S:
            m_pWindow->AddClass("RiftSController");
            break;
        case VR_CONTROLLER_KNUCKLES_EV1_3:
            m_pWindow->AddClass("KnucklesEV1_3Controller");
            break;
        case VR_CONTROLLER_KNUCKLES:
            m_pWindow->AddClass("KnucklesController");
            break;
        case VR_CONTROLLER_WINMR:
            m_pWindow->AddClass("WinMRController");
            break;
        case VR_CONTROLLER_WINMR_SAMSUNG:
            m_pWindow->AddClass("WinMRControllerSamsung");
            break;
        case VR_CONTROLLER_COSMOS:
            m_pWindow->AddClass("CosmosController");
            break;
        case VR_CONTROLLER_GENERIC_TRACKED:
            m_pWindow->AddClass("GenericTrackedController");
            break;
        default:
            m_pWindow->AddClass("GamepadController");
            break;
    }
}
