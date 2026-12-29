#pragma once
// src: RTTI (.?AVCNoClipCamera@@ in client.dll:0x811ac0, 0x811af0; derives from CFreeCamera, client.dll:0x8169c0)
// Canonical Source 2 CNoClipCamera header.

#include <stddef.h>
#include <stdint.h>

#include "client_free_camera.h"

struct CNoClipVec3 {
    float x;
    float y;
    float z;
};
static_assert(sizeof(CNoClipVec3) == 12, "CNoClipVec3 size");

class INoClipCameraSource {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual const CNoClipVec3& GetOrigin(); // slot 12 (+0x60)
    virtual void v13();
    virtual const CNoClipVec3& GetAngles(); // slot 14 (+0x70)
    virtual float GetFOV();                 // slot 15 (+0x78)
};

class CNoClipCamera : public CFreeCamera {
public:
    explicit CNoClipCamera(ICameraManager* pManager); // src: client.dll:0x8169c0
    ~CNoClipCamera() override;

    bool ActivateCamera();                          // src: client.dll:0x811ac0 (slot 1 Init override)
    void CopyFromCamera(INoClipCameraSource* pSrc); // src: client.dll:0x811af0
};
static_assert(sizeof(CNoClipCamera) == 0xd8, "CNoClipCamera size");

// guess: name; makes a camera from the factory of the type. src: client.dll:0x817cd0
ICamera* CreateCameraOfType(uint32_t nCameraType);
