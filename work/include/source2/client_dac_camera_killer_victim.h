#pragma once
// src: RTTI .?AVCDACCameraParamsBlenderKillerAndVictim@@ (vtable client.dll:0xe2f540, 5 slots).
// The class declaration in utility_scalar_dtors.h is opaque and serves the scalar destructors only (server classes in the same unit).
// guess: every member name; the bytes that no function read so far are named after their offset.

#include "client_entities.h"
#include "client_dac_camera_manager.h"

class CDACCameraParamsBlenderKillerAndVictim {
public:
    virtual ~CDACCameraParamsBlenderKillerAndVictim();                                          // slot 0
    virtual void OnEntityDeleted(C_BaseEntity* pEntity);                                        // slot 1, src: client.dll:0x63f450
    virtual void SetTarget(int nEntIndex, const Vector& vecOrigin, const Vector& vecVictim);    // slot 2, src: client.dll:0x63e840
    virtual void Update(bool bForce);                                                           // slot 3, src: client.dll:0x63ee70
    virtual bool IsUnitAway();                                                                  // slot 4, src: client.dll:0x63f4b0

    uint8_t m_aUnknown08[0x70]; // +0x08 // RULE-EXCEPTION: filler-member, the state of the base class (constructor 0x63e800)
    CHandle<C_BaseEntity> m_hUnit; // +0x78
    uint8_t m_aUnknown7c[0x0c];    // +0x7c // RULE-EXCEPTION: filler-member, no function that reads it is known
    int32_t m_nEntIndex;           // +0x88
    Vector m_vecOrigin;            // +0x8c
    Vector m_vecVictim;            // +0x98
    bool m_bStarted;               // +0xa4
    bool m_bCheckFacing;           // +0xa5
};
static_assert(offsetof(CDACCameraParamsBlenderKillerAndVictim, m_hUnit) == 0x78, "m_hUnit");
static_assert(offsetof(CDACCameraParamsBlenderKillerAndVictim, m_vecOrigin) == 0x8c, "m_vecOrigin");
static_assert(offsetof(CDACCameraParamsBlenderKillerAndVictim, m_bStarted) == 0xa4, "m_bStarted");
static_assert(sizeof(CDACCameraParamsBlenderKillerAndVictim) == 0xa8, "CDACCameraParamsBlenderKillerAndVictim size");
