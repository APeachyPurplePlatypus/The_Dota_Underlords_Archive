#pragma once
// src: client.dll:0x7cbc40 (GetOrCreateRenderAttributes, sizeof 0xc8),
//      client.dll:0x7d18e0 (SetFloatAttribute, 510 B),
//      client.dll:0x7d1ae0 (SetVector4DAttribute, 577 B).
// Canonical Source 2 CEntityRenderAttributes header (client.dll).

#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib/vector4d.h"
#include "source2/tier1/utlvector.h"
#include "source2/client_entities.h"

struct RenderFloatAttribute_t {
    CUtlStringToken m_nName; // +0x00
    float m_flValue;         // +0x04
    bool m_bOverride;        // +0x08
};
static_assert(sizeof(RenderFloatAttribute_t) == 0x0c, "RenderFloatAttribute_t size");

struct RenderVector4DAttribute_t {
    CUtlStringToken m_nName; // +0x00
    Vector4D m_vecValue;     // +0x04
    bool m_bOverride;        // +0x14
};
static_assert(sizeof(RenderVector4DAttribute_t) == 0x18, "RenderVector4DAttribute_t size");

class CEntityRenderAttributes {
public:
    void SetFloatAttribute(CUtlStringToken nName, float flValue);            // src: client.dll:0x7d18e0
    void SetVector4DAttribute(CUtlStringToken nName, const Vector4D& value); // src: client.dll:0x7d1ae0

    CUtlVector<uint32_t> m_vecAttr00;                   // +0x00
    CUtlVector<RenderFloatAttribute_t> m_vecFloatAttrs; // +0x18
    CUtlVector<RenderVector4DAttribute_t> m_vecVec4Attrs; // +0x30
    CUtlVector<uint32_t> m_vecAttr48;                   // +0x48
    CUtlVector<uint32_t> m_vecAttr60;                   // +0x60
    CUtlVector<CUtlStringToken> m_vecDirtyFloatNames;   // +0x78
    CUtlVector<CUtlStringToken> m_vecDirtyVec4Names;    // +0x90
    CUtlVector<uint32_t> m_vecAttrA8;                   // +0xa8
    bool m_bDirty = false;                              // +0xc0
};
static_assert(offsetof(CEntityRenderAttributes, m_vecFloatAttrs) == 0x18, "CEntityRenderAttributes::m_vecFloatAttrs");
static_assert(offsetof(CEntityRenderAttributes, m_vecVec4Attrs) == 0x30, "CEntityRenderAttributes::m_vecVec4Attrs");
static_assert(offsetof(CEntityRenderAttributes, m_vecDirtyFloatNames) == 0x78, "CEntityRenderAttributes::m_vecDirtyFloatNames");
static_assert(offsetof(CEntityRenderAttributes, m_vecDirtyVec4Names) == 0x90, "CEntityRenderAttributes::m_vecDirtyVec4Names");
static_assert(offsetof(CEntityRenderAttributes, m_bDirty) == 0xc0, "CEntityRenderAttributes::m_bDirty");
static_assert(sizeof(CEntityRenderAttributes) == 0xc8, "CEntityRenderAttributes size");
