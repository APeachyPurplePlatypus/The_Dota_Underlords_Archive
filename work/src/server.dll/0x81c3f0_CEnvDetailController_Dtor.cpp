// src: RTTI - CEnvDetailController primary vtable slot 1 (server.dll:0x81c3f0).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_env_detail_controller.h"

CEnvDetailController::~CEnvDetailController() {
    if (g_pEnvDetailController == this)
        g_pEnvDetailController = nullptr;
}
