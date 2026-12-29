#pragma once
// src: RTTI (.?AVCNavVolumeMarkupVolume@@ in server.dll);
//      schema (work/schemas/server.dll.json: CNavVolumeMarkupVolume 0xe0; via work/include/source2/server_entities.h)
// Standalone Source 2 server CNavVolumeMarkupVolume header (reads server_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "mathlib_types.h"

struct CNavDebugColor {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};
static_assert(sizeof(CNavDebugColor) == 4, "CNavDebugColor size");

class IDebugOverlayNavServer {
public:
    virtual void DoSlot0(); virtual void DoSlot1(); virtual void DoSlot2(); virtual void DoSlot3();
    virtual void DoSlot4(); virtual void DoSlot5(); virtual void DoSlot6(); virtual void DoSlot7();
    virtual void DoSlot8(); virtual void DoSlot9(); virtual void DoSlot10(); virtual void DoSlot11();
    virtual void DoSlot12(); virtual void DoSlot13(); virtual void DoSlot14();
    virtual void AddBoxOverlay(
        const Vector& origin,
        const Vector& mins,
        const Vector& maxs,
        const QAngle& orientation,
        const CNavDebugColor& color,
        bool bNoDepthTest,
        double flDuration); // slot 15 (+0x78)
};

class CNavVolumeMarkupVolume {
public:
    virtual void NvSlot0();

    void UpdateBounds();          // server.dll:0xa55b50 (395 B)
    void Draw(float flDuration); // server.dll:0xa55db0 (98 B)

    uint64_t m_aReserved08[14];       // +0x08..+0x78
    CBaseModelEntity* m_pMarkupEntity; // +0x78
    Vector m_vWorldMins;              // +0x80..+0x8c
    Vector m_vWorldMaxs;              // +0x8c..+0x98
    Vector m_vLocalMins;              // +0x98..+0xa4
    Vector m_vLocalMaxs;              // +0xa4..+0xb0
    matrix3x4_t m_matTransform;       // +0xb0..+0xe0
};
static_assert(offsetof(CNavVolumeMarkupVolume, m_pMarkupEntity) == 0x78, "CNavVolumeMarkupVolume::m_pMarkupEntity");
static_assert(offsetof(CNavVolumeMarkupVolume, m_vWorldMins) == 0x80, "CNavVolumeMarkupVolume::m_vWorldMins");
static_assert(offsetof(CNavVolumeMarkupVolume, m_vWorldMaxs) == 0x8c, "CNavVolumeMarkupVolume::m_vWorldMaxs");
static_assert(sizeof(CNavVolumeMarkupVolume) == 0xe0, "CNavVolumeMarkupVolume size");

extern IDebugOverlayNavServer* g_pDebugOverlayNav; // src: server.dll:0x12b6380
extern Vector g_NavVec3Origin;                     // src: server.dll:0x12557a0
extern QAngle g_NavQAngleZero;                     // src: server.dll:0x1134be0

extern void TransformAABB(const matrix3x4_t& transform, const Vector& vecMinsIn, const Vector& vecMaxsIn, Vector& vecMinsOut, Vector& vecMaxsOut); // src: server.dll:0xb8ec20 (public SDK mathlib.h)
extern void SetIdentityMatrix(matrix3x4_t& matrix); // src: server.dll:0xb8e9b0 (public SDK mathlib.h)
