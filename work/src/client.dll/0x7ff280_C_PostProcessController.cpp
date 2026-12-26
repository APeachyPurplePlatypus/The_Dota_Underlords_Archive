// src: RTTI (.?AVC_PostProcessController@@ in client.dll:0x7ff280)
// Reconstructed C_PostProcessController::~C_PostProcessController.

#include "../../include/source2/client_post_process_controller.h"

C_PostProcessController::~C_PostProcessController() {
    if (g_pMasterPostProcessController == this) {
        g_pMasterPostProcessController = nullptr;
    }
}
