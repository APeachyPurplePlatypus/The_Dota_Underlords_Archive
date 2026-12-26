#pragma once
// src: RTTI (.?AVCNoClipCamera@@ in client.dll:0x811ac0, 0x811af0)
// Canonical Source 2 CNoClipCamera header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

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

class CNoClipCamera {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual float GetCurrentTime(); // slot 44 (+0x160)

    uint8_t m_Opaque08[0x24]; // +0x08..+0x2c // RULE-EXCEPTION: filler-member, opaque base camera fields before m_flStartTime (+0x2c)
    float m_flStartTime;      // +0x2c
    uint64_t m_nReserved30;   // +0x30
    CNoClipVec3 m_vOrigin;    // +0x38
    CNoClipVec3 m_vAngles;    // +0x44
    float m_flFOV;            // +0x50
    bool m_bMouseLook;        // +0x54
    bool m_bFirstUpdate;      // +0x55

    bool ActivateCamera();                          // src: client.dll:0x811ac0
    void CopyFromCamera(INoClipCameraSource* pSrc); // src: client.dll:0x811af0
};
static_assert(offsetof(CNoClipCamera, m_flStartTime) == 0x2c, "m_flStartTime");
static_assert(offsetof(CNoClipCamera, m_vOrigin) == 0x38, "m_vOrigin");
static_assert(offsetof(CNoClipCamera, m_vAngles) == 0x44, "m_vAngles");
static_assert(offsetof(CNoClipCamera, m_flFOV) == 0x50, "m_flFOV");
static_assert(offsetof(CNoClipCamera, m_bMouseLook) == 0x54, "m_bMouseLook");
