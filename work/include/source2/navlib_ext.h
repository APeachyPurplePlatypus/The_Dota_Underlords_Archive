#pragma once
// Standalone Source 2 navlib attribute lookup, sphere bounds/containment, and volume draw declarations.
// src: RTTI (??_7CNavVolumeAll@@6B@, ??_7CNavVolumeSphere@@6B@ in server.dll);
//      imp:tier0.dll!V_stricmp_fast;
//      verified against server.dll:0xbb8460 (FindNavAttributeByName, 140 B),
//      server.dll:0xbaf0d0 (CNavVolumeAll::Draw, 222 B),
//      server.dll:0xbada70 (CNavVolumeSphere::ContainsArea, 140 B),
//      and server.dll:0xbadbb0 (CNavVolumeSphere::GetBounds, 105 B, exact-refs).
// Canonical recipe: plain 14.29.30037 --profile valve (0 /d2, 0 /fp:fast; reads navlib_volumes.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "source2/navlib_volumes.h"

// src: server.dll:0xbb8460 (g_NavAttributes table entry: name@+0x00, bitmask@+0x08)
struct NavAttributeEntry_t {
    const char* m_pszName;
    uint64_t m_nMask;
};
static_assert(sizeof(NavAttributeEntry_t) == 16, "NavAttributeEntry_t size");

extern CUtlVector<NavAttributeEntry_t> g_NavAttributes; // src: server.dll:0x125a148

// src: server.dll:0xbb7a30 (2,189 B, 3 chunks; str "CROUCH".."CLIFF"); guess: name
void InitNavAttributeTable();

// src: server.dll:0x8914a0 (N = 256; called by server.dll:0xbbcab0 InitNavGenParams)
template <int N>
void FormatToBuffer(char* pDest, const char* pFormat, ...);

class KeyValues;
extern CNavGenParams g_DefaultNavGenParams; // src: server.dll:0x11360d0; guess: name
extern bool g_bNavGenParamsDirty;           // src: server.dll:0x1136158; guess: name
extern bool g_bNavGenParamsInitialized;     // src: server.dll:0x125a1dc; guess: name
void InitNavGenParams(KeyValues* pGameInfo); // src: server.dll:0xbbcab0 (814 B, 5 chunks); guess: name

// src: server.dll:0xbb8460 (8-byte nav attribute mask wrapper returned via hidden sret pointer)
struct NavAttributeMask_t {
    uint64_t m_nMask;

    NavAttributeMask_t() : m_nMask(0) {}
    NavAttributeMask_t(uint64_t nMask) : m_nMask(nMask) {}
};
static_assert(sizeof(NavAttributeMask_t) == 8, "NavAttributeMask_t size");

NavAttributeMask_t FindNavAttributeByName(const char* pszName); // src: server.dll:0xbb8460 (140 B)

// src: server.dll:0xbaf0d0, 0xbadbb0 (axis-aligned bounding box min/max pair)
struct NavBoundsBox_t {
    Vector m_vMinBounds;
    Vector m_vMaxBounds;
};
static_assert(sizeof(NavBoundsBox_t) == 24, "NavBoundsBox_t size");

struct NavVolumeBounds_t {
    NavVector3 m_vMinBounds;
    NavVector3 m_vMaxBounds;
};
static_assert(sizeof(NavVolumeBounds_t) == 24, "NavVolumeBounds_t size");

// src: server.dll:0xbaf0d0 (CNavMesh spatial grid view at CNavMesh+0xa0..+0xd0:
//      m_flCellSize@+0xb8, m_nGridSizeX@+0xbc, m_nGridSizeY@+0xc0, m_flMinX@+0xc4, m_flMinY@+0xc8)
struct NavSpatialGridView_t {
    void* m_pGridCells;
    int32_t m_nBucketCount;
    int32_t m_nBucketCapacity;
    void* m_pBucketStorage;
    float m_flCellSize;
    int32_t m_nGridSizeX;
    int32_t m_nGridSizeY;
    float m_flMinX;
    float m_flMinY;
    int32_t m_nGridFlags;

    float GetMinX() const { return m_flMinX; }
    float GetMinY() const { return m_flMinY; }
    float GetMaxX() const { return m_flMinX + static_cast<float>(m_nGridSizeX) * m_flCellSize; }
    float GetMaxY() const { return m_flMinY + static_cast<float>(m_nGridSizeY) * m_flCellSize; }
};
static_assert(sizeof(NavSpatialGridView_t) == sizeof(NavMeshSpatialGrid_t), "NavSpatialGridView_t size");
static_assert(offsetof(NavSpatialGridView_t, m_flCellSize) == 0x18, "NavSpatialGridView_t::m_flCellSize");
static_assert(offsetof(NavSpatialGridView_t, m_flMinX) == 0x24, "NavSpatialGridView_t::m_flMinX");
static_assert(offsetof(NavSpatialGridView_t, m_flMinY) == 0x28, "NavSpatialGridView_t::m_flMinY");

// src: RTTI (.?AVCNavVolumeAll@@ in server.dll:0xc793d0), server.dll:0xbaf0d0 (Draw, 222 B)
class CNavVolumeAll : public CNavVolume {
public:
    void Draw(float flDuration) const override; // src: server.dll:0xbaf0d0 (222 B)
};

// src: RTTI (.?AVCNavVolumeSphere@@ in server.dll:0xc79258), server.dll:0xbada70 (ContainsArea, 140 B)
class CNavVolumeSphereQueries : public CNavVolumeSphere {
public:
    bool ContainsArea(const CNavArea* pArea) const override; // src: server.dll:0xbada70 (140 B)
};

// src: RTTI (.?AVCNavVolumeSphericalShell@@ in server.dll:0xc792b8), server.dll:0xbadbb0 (GetBounds, 105 B, exact-refs)
class CNavVolumeSphericalShellBounds : public CNavVolumeSphericalShell {
public:
    void GetSphereBounds(NavVolumeBounds_t* pOutBounds) const; // src: server.dll:0xbadbb0 (105 B, exact-refs)
};
