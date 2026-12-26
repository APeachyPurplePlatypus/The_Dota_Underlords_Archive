#pragma once
// src: RTTI .?AVCFreeCamera@@ (vtable client.dll:0xe76b58); the factory client.dll:0x8118c0
//      allocates 0xd8 bytes and calls the constructor 0x811900. CNoClipCamera derives from it (0x8169c0, same size).
#include "client_base_camera_ops.h"

class CFreeCamera : public CBaseCamera {
public:
    explicit CFreeCamera(ICameraManager* pManager); // src: client.dll:0x811900
    ~CFreeCamera() override;

    uint8_t m_Unk80[0x58]; // +0x80 RULE-EXCEPTION: filler-member, set by the constructor, not used by the factory
};
static_assert(sizeof(CFreeCamera) == 0xd8, "CFreeCamera size");
