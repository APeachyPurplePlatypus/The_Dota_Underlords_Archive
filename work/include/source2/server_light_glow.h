#pragma once
// src: RTTI (.?AVCLightGlow@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLightGlow 0x658 [7 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CLightGlow header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

// ---- CLightGlow (schema server.dll.json: sizeof 0x658, 7 fields, base CBaseModelEntity) ----
class CLightGlow : public CBaseModelEntity {
public:
    void Spawn(CEntityKeyValues* pKV);    // server.dll:0x874fc0 (70 B)

    uint32_t m_nHorizontalSize; // +0x638
    uint32_t m_nVerticalSize;   // +0x63c
    uint32_t m_nMinDist;        // +0x640
    uint32_t m_nMaxDist;        // +0x644
    uint32_t m_nOuterMaxDist;   // +0x648
    float m_flGlowProxySize;    // +0x64c
    float m_flHDRColorScale;    // +0x650
};
static_assert(offsetof(CLightGlow, m_nHorizontalSize) == 0x638, "CLightGlow::m_nHorizontalSize");
static_assert(offsetof(CLightGlow, m_nMaxDist) == 0x644, "CLightGlow::m_nMaxDist");
static_assert(offsetof(CLightGlow, m_nOuterMaxDist) == 0x648, "CLightGlow::m_nOuterMaxDist");
static_assert(sizeof(CLightGlow) == 0x658, "CLightGlow size");
