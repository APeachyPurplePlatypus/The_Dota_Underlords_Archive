#pragma once
// Small values that the client and the server interpolate through CInterpolatedVarArrayBase.
// src: RTTI names; client.dll:0x252df0 (EnableRenderingInfo_t), 0x79d400 (MeshGroupMaskInfo_t). guess: member names
#include <stdint.h>

struct EnableRenderingInfo_t {
    uint16_t m_nSplitscreenFlags;
    bool m_bEnableRendering;

    bool operator==(const EnableRenderingInfo_t& other) const {
        return m_bEnableRendering == other.m_bEnableRendering && m_nSplitscreenFlags == other.m_nSplitscreenFlags;
    }
};
static_assert(sizeof(EnableRenderingInfo_t) == 4, "EnableRenderingInfo_t size");

struct MeshGroupMaskInfo_t {
    uint64_t m_nMask;

    bool operator==(const MeshGroupMaskInfo_t& other) const { return m_nMask == other.m_nMask; }
};
static_assert(sizeof(MeshGroupMaskInfo_t) == 8, "MeshGroupMaskInfo_t size");
