#pragma once
// src: RTTI (.?AVCKeepUpright@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CKeepUpright 0x480 [7 fields], base CPointEntity);
//      reads server_entities.h read-only.
// Standalone Source 2 server CKeepUpright header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

#include "server_phys_world.h"

// ---- CKeepUpright (schema server.dll.json: sizeof 0x480, 7 fields, base CPointEntity) ----
class CKeepUpright : public CPointEntity, public IMotionEvent {
public:
    // src: schema class ops server.dll:0x8a24c0 (inline constructor; SDK physconstraint.cpp CKeepUpright::CKeepUpright)
    CKeepUpright() {
        // by default, recover from up to 15 degrees / sec angular velocity
        m_angularLimit = 15;
        m_attachedObject = CBaseHandle();
        m_bDampAllRotation = false;
    }
    ~CKeepUpright() override; // slot 1 (server.dll:0x8a1330)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    typedef CPointEntity BaseClass;
    void Activate(int nActivateType) override; // slot 9, server.dll:0x8a1a60 (346 B)
    void UpdateOnRemove() override;            // slot 10, server.dll:0x8a1900 (93 B)

    Vector m_worldGoalAxis;        // +0x448..+0x454
    Vector m_localTestAxis;        // +0x454..+0x460
    IPhysicsMotionController* m_pController; // +0x460 (not in the schema)
    CUtlSymbolLarge m_nameAttach = { nullptr }; // +0x468 (zeroed before the constructor body)
    CBaseHandle m_attachedObject;  // +0x470
    float m_angularLimit;          // +0x474
    bool m_bActive;                // +0x478
    bool m_bDampAllRotation;       // +0x479
    uint8_t m_nAlign47a[6];        // +0x47a..+0x480
};
static_assert(offsetof(CKeepUpright, m_worldGoalAxis) == 0x448, "CKeepUpright::m_worldGoalAxis");
static_assert(offsetof(CKeepUpright, m_localTestAxis) == 0x454, "CKeepUpright::m_localTestAxis");
static_assert(offsetof(CKeepUpright, m_pController) == 0x460, "CKeepUpright::m_pController");
static_assert(offsetof(CKeepUpright, m_nameAttach) == 0x468, "CKeepUpright::m_nameAttach");
static_assert(offsetof(CKeepUpright, m_attachedObject) == 0x470, "CKeepUpright::m_attachedObject");
static_assert(offsetof(CKeepUpright, m_angularLimit) == 0x474, "CKeepUpright::m_angularLimit");
static_assert(offsetof(CKeepUpright, m_bActive) == 0x478, "CKeepUpright::m_bActive");
static_assert(sizeof(CKeepUpright) == 0x480, "CKeepUpright size");
