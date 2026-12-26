#pragma once
// src: RTTI (.?AVCSimpleCamera@@ in client.dll:0x811150, 0x816b60)
// Canonical Source 2 CSimpleCamera header.

#include <stddef.h>
#include <stdint.h>

#include "client_base_camera_ops.h"

class ISimpleCameraFovSource {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual float GetFOV(); // slot 15 (+0x78)
};

class CSimpleCamera : public CBaseCamera {
public:
    explicit CSimpleCamera(ICameraManager* pManager) : CBaseCamera(pManager), m_flZNear(-1.0f), m_flZFar(-1.0f) {}
    ~CSimpleCamera() override; // client.dll:0x816b20

    float m_flZNear; // +0x80 guess: name (client.dll:0x63e260 stores the value of slot 20 here)
    float m_flZFar;  // +0x84 guess: name (the same for slot 19)

    bool ActivateCamera();                         // src: client.dll:0x811150
    void CopyFOVFrom(ISimpleCameraFovSource* pSource); // src: client.dll:0x816b60
};
static_assert(offsetof(CSimpleCamera, m_flZNear) == 0x80, "CSimpleCamera::m_flZNear");
static_assert(sizeof(CSimpleCamera) == 0x88, "CSimpleCamera size");
