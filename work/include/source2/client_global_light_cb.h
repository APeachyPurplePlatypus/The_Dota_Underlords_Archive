#pragma once
// src: client.dll:0x6cfa80 (str "CDACViewRender::UpdateGlobalLightCB(244): ") and 0x6cff80 (str
//      "CDACViewRender::UpdateGlobalLightCBToDefaultValues(353): "). guess: names of both structures and their members, after the
//      schema members of CGlobalLightBase (m_flSpecularPower, m_flSpecularIndependence, m_AmbientColor1..3).
#include <stddef.h>
#include <stdint.h>

#include "mathlib/vector_inlines.h"
#include "mathlib_vmatrix.h"

// What the shaders get.
struct GlobalLightConstants_t {
    Vector m_vLightDirection;       // +0x00
    float m_flUnused0c;             // +0x0c not written
    Vector m_vLightColor;           // +0x10
    float m_flLightScale;           // +0x1c
    Vector m_vSpecularDirection;    // +0x20
    float m_flSpecularPower;        // +0x2c
    Vector m_vSpecularColor;        // +0x30
    float m_flSpecularIndependence; // +0x3c
    Vector m_vAmbientDirection;     // +0x40
    float m_flAmbientScale;         // +0x4c
    Vector m_vAmbientColor1;        // +0x50
    float m_flAmbientScale1;        // +0x5c
    Vector m_vAmbientColor2;        // +0x60
    float m_flAmbientScale2;        // +0x6c
    VMatrix m_matWorldToShadow;     // +0x70
    float m_flInvShadowWidth;       // +0xb0
    float m_flInvShadowHeight;      // +0xb4
    float m_flInvShadowDepth;       // +0xb8
    float m_flShadowMipLevels;      // +0xbc
    Vector m_vAmbientColor3;        // +0xc0
    float m_flUnkcc;                // +0xcc
    Vector m_vHeroLightColor;       // +0xd0
    float m_flUnuseddc;             // +0xdc not written
    Vector m_vUnke0;                // +0xe0
};
static_assert(sizeof(GlobalLightConstants_t) == 0xec, "GlobalLightConstants_t size"); // client.dll:0x6cffc1

// The light of the current frame, as the global light keeps it.
struct GlobalLightDesc_t {
    uint8_t m_Opaque00[0x50];       // +0x00 // RULE-EXCEPTION: filler-member, members that no recorded function reads
    Vector m_vLightColor;           // +0x50
    float m_flLightScale;           // +0x5c
    Vector m_vHeroLightColor;       // +0x60
    float m_flHeroLightScale;       // +0x6c
    Vector m_vUnk70;                // +0x70
    uint8_t m_Opaque7c[0x70];       // +0x7c // RULE-EXCEPTION: filler-member, members that no recorded function reads
    Vector m_vAmbientColor1;        // +0xec
    float m_flAmbientScale;         // +0xf8
    Vector m_vAmbientColor2;        // +0xfc
    float m_flAmbientScale2;        // +0x108
    float m_flAmbientScale1;        // +0x10c
    Vector m_vAmbientColor3;        // +0x110
    Vector m_vLightDirection;       // +0x11c
    Vector m_vSpecularDirection;    // +0x128
    float m_flSpecularPower;        // +0x134
    float m_flSpecularIndependence; // +0x138
    Vector m_vSpecularColor;        // +0x13c
    Vector m_vAmbientDirection;     // +0x148
    uint8_t m_Opaque154[0x20];      // +0x154 // RULE-EXCEPTION: filler-member, members that no recorded function reads
    float m_flUnk174;               // +0x174
    uint8_t m_Opaque178[0x80];      // +0x178 // RULE-EXCEPTION: filler-member, members that no recorded function reads
    VMatrix m_matWorldToShadow;     // +0x1f8
};
static_assert(offsetof(GlobalLightDesc_t, m_vAmbientColor3) == 0x110, "GlobalLightDesc_t::m_vAmbientColor3");
static_assert(offsetof(GlobalLightDesc_t, m_matWorldToShadow) == 0x1f8, "GlobalLightDesc_t::m_matWorldToShadow");
