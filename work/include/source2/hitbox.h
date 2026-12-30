#pragma once
// One hitbox as a trace returns it. src: the static "invalid_hitbox" that CGameTrace::Init builds, server.dll:0xb9ca3e..0xb9cb33
// (size 0xa8 from its allocation, every member from its stores). guess: the member names, partly after the public Source 2 SDK
// schema class CHitBox.
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/mathlib_types.h"

class CHitBox {
public:
    CHitBox(); // src: client.dll:0xaef394, server.dll:0xb9ca54

    matrix3x4_t m_mTransform;       // +0x00 set by server.dll:0xb8e9b0 (identity)
    CUtlString m_name;              // +0x30 "invalid_hitbox"
    CUtlString m_sSurfaceProperty;  // +0x38 "default"
    CUtlString m_sBoneName;         // +0x40 "invalid_bone"
    uint32_t m_nBoneNameHash;       // +0x48
    int32_t m_nGroupId;             // +0x4c
    Color m_cRenderColor;           // +0x50 src: guess - four white channels reset to transparent black in Init
    uint16_t m_nHitBoxIndex;        // +0x54 passed on as the hitbox of a decal (client.dll:0x25b67e, 0x8d1a72)
    Vector m_vMinBounds;            // +0x58
    Vector m_vMaxBounds;            // +0x64
    float m_flShapeRadius;          // +0x70
    int32_t m_nShapeType;           // +0x74 not set for the invalid hitbox; guess: what it is
    char m_szName[16];              // +0x78
    char m_szBoneName[16];          // +0x88
    char m_szSurfaceProperty[16];   // +0x98
};
static_assert(offsetof(CHitBox, m_cRenderColor) == 0x50, "CHitBox::m_cRenderColor offset");
static_assert(offsetof(CHitBox, m_nHitBoxIndex) == 0x54, "CHitBox::m_nHitBoxIndex offset");
static_assert(offsetof(CHitBox, m_vMinBounds) == 0x58, "CHitBox::m_vMinBounds offset");
static_assert(offsetof(CHitBox, m_szName) == 0x78, "CHitBox::m_szName offset");
static_assert(sizeof(CHitBox) == 0xa8, "CHitBox size");
