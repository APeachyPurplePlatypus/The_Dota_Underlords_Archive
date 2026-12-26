// src: RTTI (.?AVC_EnvDetailController@@ in client.dll:0x846cf0)
// Reconstructed C_EnvDetailController::~C_EnvDetailController.

#include "../../include/source2/client_env_detail_controller.h"

C_EnvDetailController::~C_EnvDetailController() {
    if (g_pEnvDetailController == this) {
        g_pEnvDetailController = nullptr;
    }
}
