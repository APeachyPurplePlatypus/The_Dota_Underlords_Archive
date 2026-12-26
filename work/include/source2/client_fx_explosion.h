#pragma once
// Client explosion effects. src: RTTI .?AVC_BaseExplosionEffect@@ (vtable client.dll:0xe84348), .?AVC_WaterExplosionEffect@@ (0xe842f8);
//      public Source SDK game/client/fx_explosion.h (names of the methods and members).
#include "mathlib_types.h"
#include <stddef.h>
#include <stdint.h>

class C_BaseExplosionEffect {
public:
    virtual void Create(const Vector& position, float force, float scale, int flags); // slot 0, client.dll:0x84e610
    virtual void PlaySound();                                                         // slot 1, 0x84eb30
    virtual void CreateCore();                                                        // slot 2, 0x84e810
    virtual void CreateDebris();                                                      // slot 3, empty
    virtual void CreateMisc();                                                        // slot 4, empty
    virtual void ExplosionSlot5();                                                    // slot 5, empty // src: guess
    virtual void CreateDynamicLight();                                                // slot 6, 0x84ea80
    virtual bool IsLowExplosionLevel(int nLevel);                                     // slot 7, 0x84e800: nLevel <= 6 // src: guess

    Vector m_vecOrigin;    // +0x08
    Vector m_vecDirection; // +0x14
    float m_flForce;       // +0x20
    float m_flScale;       // +0x24 src: 0x84ea80
    int m_fFlags;          // +0x28 src: 0x84ea80
};
static_assert(offsetof(C_BaseExplosionEffect, m_vecDirection) == 0x14, "C_BaseExplosionEffect::m_vecDirection");
static_assert(offsetof(C_BaseExplosionEffect, m_fFlags) == 0x28, "C_BaseExplosionEffect::m_fFlags");

class C_WaterExplosionEffect : public C_BaseExplosionEffect {
public:
    void Create(const Vector& position, float force, float scale, int flags) override; // client.dll:0x84f310
    void CreateCore() override;                                                         // 0x84f5e0
    void CreateDebris() override;                                                       // 0x84f650
    void CreateMisc() override;                                                         // 0x84f6d0
    virtual void WaterExplosionSlot8();                                                 // slot 8, 0x84f780 // src: guess

    Vector m_vecWaterSurface; // +0x30
    float m_flDepth;          // +0x3c depth below the surface, 512 when there is none (0x84f56f)
};
static_assert(offsetof(C_WaterExplosionEffect, m_vecWaterSurface) == 0x30, "C_WaterExplosionEffect::m_vecWaterSurface");
static_assert(offsetof(C_WaterExplosionEffect, m_flDepth) == 0x3c, "C_WaterExplosionEffect::m_flDepth");

// src: RTTI .?AVC_MegaBombExplosionEffect@@ (vtable client.dll:0xe842a0, 10 slots; slots 0 to 7 are those of the base)
class C_MegaBombExplosionEffect : public C_BaseExplosionEffect {
public:
    virtual void CreateMegaBombParticles(); // slot 8, client.dll:0x84fc10 // src: guess
    virtual void MegaBombExplosionSlot9();  // slot 9, empty // src: guess
};
