#pragma once
// The movement settings of a model, read from the "MovementSettings" block of its key values
// src: server.dll:0xba3050 (constructor with the defaults), 0xba3290 (loader; the member names are its key strings)
#include <stddef.h>
#include <stdint.h>

#include "mathlib/transform_simd.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

class CKV3TransferLoadContext;

extern const VectorAligned g_vDefaultTraceScale; // src: server.dll:0x1255880, set by 0x94110. guess: name

struct MovementSpeed_t { // guess: name; one entry of "speeds"
    MovementSpeed_t() : m_flSpeed(100.0f) {}
    void KV3TransferLoad(CKV3TransferLoadContext* pContext);

    CUtlString m_sName; // +0x00 "name"
    float m_flSpeed;    // +0x08 "speed", 100
};
static_assert(sizeof(MovementSpeed_t) == 0x10, "MovementSpeed_t size");

struct MovementSettings_t { // guess: name, from the block's name
    MovementSettings_t();                         // src: server.dll:0xba3050
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // src: server.dll:0xba3290 guess: name, by KV3TransferPreSave of the mac build

    CUtlString m_sName;            // +0x00 "name"
    CUtlVector<MovementSpeed_t> m_Speeds; // +0x08 "speeds"; src of the element: server.dll:0xba2c80, 0xba30b0
    float m_flRunSpeed;            // +0x20 "runspeed", 150
    float m_flWalkSpeed;           // +0x24 "walkspeed", 75
    float m_flMaxSpringTension;    // +0x28 "maxSpringTension", 100
    float m_flSpringConstant;      // +0x2c "springConstant", 10
    bool m_bUseSmoothPaths;        // +0x30 "useSmoothPaths", true
    bool m_bUseMotionDamping;      // +0x31 "useMotionDamping", false
    float m_flSharpStartAngle;     // +0x34 "sharpStartAngle", 180
    VectorAligned m_vTraceScale;   // +0x40 "m_vTraceScale", three floats in the file
};
static_assert(offsetof(MovementSettings_t, m_vTraceScale) == 0x40, "MovementSettings_t::m_vTraceScale");
