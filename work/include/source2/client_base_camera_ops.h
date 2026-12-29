#pragma once
// src: RTTI (.?AVCBaseCamera@@, .?AVCFreeCamera@@, .?AVCDACTrack2Camera@@ in client.dll:0x8111c0)
//      imp (tier0.dll!g_pMemAlloc)
//      disasm client.dll:0x8111c0 (1 root / 7 .pdata rows, 161 B, exact-refs)
// Canonical Source 2 CBaseCamera header (reads tier1/utlvector.h 100% read-only; 0 ODR collisions).

#include <stddef.h>
#include <stdint.h>

#include "tier0_memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

extern Vector vec3_origin; // src: client.dll:0x111d0b0
extern QAngle vec3_angle;  // src: client.dll:0x111d0c0

class CBaseCamera;
class ICameraManager;

class ICameraChild {
public:
    virtual ~ICameraChild();
    virtual void Release(); // slot 1 (+0x08)

    CBaseCamera* m_pCamera; // +0x08 cleared by the camera's destructor, client.dll:0x811060
};

// src: RTTI .?AVICamera@@ (vtable client.dll:0xe76fe8). Its destructor is expanded into CBaseCamera's.
class ICamera {
public:
    virtual ~ICamera() {} // slot 0
};

// src: RTTI .?AVCBaseCamera@@ (vtable client.dll:0xe76e78, 45 slots).
class CBaseCamera : public ICamera {
public:
    // Expanded into the camera factories client.dll:0x811580 and 0x816a20. guess: member names from the values.
    explicit CBaseCamera(ICameraManager* pManager)
        : m_pManager(pManager)
        , m_bActive(true)
        , m_flStartTime(-1.0f)
        , m_flFrameTime(0.0f)
        , m_flLastUpdateTime(-1.0f)
        , m_vecOrigin(vec3_origin)
        , m_angAngles(vec3_angle)
        , m_flFOV(0.0f)
        , m_bMouseLook(false)
        , m_bFirstUpdate(false)
        , m_nUnknown58(-1)
        , m_flDofNearBlurry(250.0f)
        , m_flDofNearCrisp(550.0f)
        , m_flDofFarCrisp(1200.0f)
        , m_flDofFarBlurry(1600.0f)
        , m_flDofTiltToGround(0.75f)
        , m_bUnknown70(false)
        , m_flUnknown74(1.0f)
        , m_flUnknown78(1.0f)
        , m_bOwnsChildren(false)
    {
    }
    ~CBaseCamera() override; // slot 0: client.dll:0x810fe0, body 0x811020

    virtual bool Init();       // slot 1 (+0x08): client.dll:0x811150, CNoClipCamera 0x811ac0; guess: name
    virtual void PreUpdate();  // slot 2 (+0x10): client.dll:0x811170; guess: name
    virtual void Update();     // slot 3 (+0x18): client.dll:0x811180; guess: name
    virtual void Deactivate(); // slot 4 (client.dll:0x8111c0, 7ch, exact-refs)
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual const Vector& GetCameraPosition(); // slot 12 (+0x60): called by client.dll:0x817488 guess: name
    virtual const Vector& GetCameraTarget();   // slot 13 (+0x68): called by client.dll:0x8175c8 guess: name
    virtual const QAngle& GetCameraAngles();   // slot 14 (+0x70): called by client.dll:0x81770e guess: name
    virtual float GetFOV();                    // slot 15 (+0x78)
    virtual Vector GetForward();               // slot 16 (+0x80): called by client.dll:0x63b495 guess: name
    virtual void v17(); virtual void v18();
    virtual float GetZFar(float flDefault);    // slot 19 (+0x98): called by client.dll:0x63e1b6 guess: name
    virtual float GetZNear(float flDefault);   // slot 20 (+0xa0): called by client.dll:0x63e19d guess: name
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    // The depth of field values of the members +0x5c..+0x7c (client.dll:0x63e260 sets them, 0x63e0a0 reads them). guess: names
    virtual void SetDofRange(float flNearBlurry, float flNearCrisp, float flFarCrisp, float flFarBlurry); // slot 25 (+0xc8)
    virtual void SetDofTiltToGround(float flTilt);  // slot 26 (+0xd0)
    virtual void SetUnknown70(bool bValue);         // slot 27 (+0xd8)
    virtual void SetUnknown74(float flValue);       // slot 28 (+0xe0)
    virtual void SetUnknown78(float flValue);       // slot 29 (+0xe8)
    virtual bool GetUnknown70();                    // slot 30 (+0xf0)
    virtual float GetDofNearBlurry();               // slot 31 (+0xf8)
    virtual float GetDofNearCrisp();                // slot 32 (+0x100)
    virtual float GetDofFarCrisp();                 // slot 33 (+0x108)
    virtual float GetDofFarBlurry();                // slot 34 (+0x110)
    virtual float GetDofTiltToGround();             // slot 35 (+0x118)
    virtual float GetUnknown74();                   // slot 36 (+0x120)
    virtual float GetUnknown78();                   // slot 37 (+0x128)
    virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43();
    virtual float GetCurrentTime(); // slot 44 (+0x160)

    CUtlVector<ICameraChild*> m_vecChildren; // +0x08..+0x20
    ICameraManager* m_pManager;              // +0x20 the factory's argument
    bool m_bActive;                          // +0x28
    float m_flStartTime;                     // +0x2c
    float m_flFrameTime;                     // +0x30 guess: name (delta since last Update)
    float m_flLastUpdateTime;                // +0x34 guess: name
    Vector m_vecOrigin;                      // +0x38 (CNoClipCamera copies the source camera's origin here, client.dll:0x811af0)
    QAngle m_angAngles;                      // +0x44 (and its angles here)
    float m_flFOV;                           // +0x50
    bool m_bMouseLook;                       // +0x54
    bool m_bFirstUpdate;                     // +0x55
    int32_t m_nUnknown58;                    // +0x58
    float m_flDofNearBlurry;                 // +0x5c guess: names of the five depth of field values (250, 550, 1200, 1600, 0.75)
    float m_flDofNearCrisp;                  // +0x60
    float m_flDofFarCrisp;                   // +0x64
    float m_flDofFarBlurry;                  // +0x68
    float m_flDofTiltToGround;               // +0x6c
    bool m_bUnknown70;                       // +0x70
    float m_flUnknown74;                     // +0x74
    float m_flUnknown78;                     // +0x78
    bool m_bOwnsChildren;                    // +0x7c
};
static_assert(offsetof(CBaseCamera, m_vecChildren) == 0x08, "CBaseCamera::m_vecChildren");
static_assert(offsetof(CBaseCamera, m_bActive) == 0x28, "CBaseCamera::m_bActive");
static_assert(offsetof(CBaseCamera, m_vecOrigin) == 0x38, "CBaseCamera::m_vecOrigin");
static_assert(offsetof(CBaseCamera, m_flFOV) == 0x50, "CBaseCamera::m_flFOV");
static_assert(offsetof(CBaseCamera, m_bOwnsChildren) == 0x7c, "CBaseCamera::m_bOwnsChildren");
static_assert(sizeof(CBaseCamera) == 0x80, "CBaseCamera size");
