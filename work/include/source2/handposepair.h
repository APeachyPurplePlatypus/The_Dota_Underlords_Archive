#pragma once
#include "mathlib_types.h"
#include "tier1_containers.h"

// src: work/schemas/{server,client}.dll.json, handposepair_t.
// server.dll 0x424860 copies five floats at +0xa8 through +0xb8, skipping
// the alignment gap before the sequence name. Array shapes inferred from spans.
struct handposepair_t {
    matrix3x4_t m_matHandOffset[2];
    Vector m_vMaxExtentOrigin[2];
    Vector m_vMinExtentOrigin[2];
    Vector m_vRotationAxisEndpoints[2];
    float m_flHandPoseParams[5];
    CUtlSymbolLarge m_poseSequenceName;
    int m_nUseRange;
    float m_flUseAnglesRange;
    float m_flPivotMin;
    float m_flPivotMax;
    float m_flRotateMin;
    float m_flRotateMax;
    bool m_bHasExtent;
    bool m_bHasRotation;
    bool m_bAllowFlip;
    bool m_bConformFingers;
    bool m_bSqueezable;
    bool m_bSqueezeTarget;
    bool m_bGlobal;
    bool m_bHandPoseEntityData;

    // src: server.dll 0xa73d89 default constructs the symbol before assignment.
    handposepair_t() = default;
    handposepair_t& operator=(const handposepair_t&);
    handposepair_t(const handposepair_t& other) { *this = other; }
};
static_assert(offsetof(handposepair_t, m_poseSequenceName) == 0xc0, "sequence name");
static_assert(sizeof(handposepair_t) == 0xe8, "hand pose stride");
