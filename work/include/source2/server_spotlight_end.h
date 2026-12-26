#pragma once
// src: RTTI (.?AVCSpotlightEnd@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CSpotlightEnd 0x658 [4 fields], base CBaseModelEntity 0x638);
//      reads server_entities.h read-only.
// Standalone Source 2 server CSpotlightEnd header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

// ---- CSpotlightEnd (schema server.dll.json: sizeof 0x658, 4 fields, base CBaseModelEntity 0x638) ----
class CSpotlightEnd : public CBaseModelEntity {
public:
    uint32_t GetHierarchyTransmitFlags() override; // server.dll:0x209aa0 (95 B)

    float m_flLightScale;    // +0x638
    float m_Radius;          // +0x63c
    Vector m_vSpotlightDir;  // +0x640
    Vector m_vSpotlightOrg;  // +0x64c
};
static_assert(offsetof(CSpotlightEnd, m_flLightScale) == 0x638, "CSpotlightEnd::m_flLightScale");
static_assert(offsetof(CSpotlightEnd, m_Radius) == 0x63c, "CSpotlightEnd::m_Radius");
static_assert(offsetof(CSpotlightEnd, m_vSpotlightDir) == 0x640, "CSpotlightEnd::m_vSpotlightDir");
static_assert(offsetof(CSpotlightEnd, m_vSpotlightOrg) == 0x64c, "CSpotlightEnd::m_vSpotlightOrg");
static_assert(sizeof(CSpotlightEnd) == 0x658, "CSpotlightEnd size");
