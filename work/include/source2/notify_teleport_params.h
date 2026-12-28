#pragma once
#include "mathlib/vector.h"
#include "notify_manager.h"

// src: public Source SDK notify.h; offsets by server.dll:0x8cf4a4, 0x8cf4ba and 0x90f730
struct notify_teleport_params_t {
    Vector prevOrigin;  // +0x00
    QAngle prevAngles;  // +0x0c
    bool physicsRotate; // +0x18
};
