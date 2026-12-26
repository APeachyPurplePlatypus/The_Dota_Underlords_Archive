#pragma once
// src: RTTI (.?AVCTempEntsSystem@@, .?AVITempEntsSystem@@, .?AVIPredictionSystem@@ in server.dll, COL off=0x0);
//      reads server_entities.h read-only.
// Standalone Source 2 server CTempEntsSystem header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "entityindex.h"

class IRecipientFilter;
class CMsgTEExplosion;
class CModel;
template<class T> class CWeakHandle;

class CTempEntsPredictionSystem {
public:
    virtual void PsSlot0();
    virtual bool SuppressTE(const IRecipientFilter& filter); // server.dll:0xa58b00

    void* m_pNextSystem;            // +0x08
    bool m_bSuppressEvent;          // +0x10
    CBaseEntity* m_pSuppressHost;   // +0x18
    int32_t m_nStatusPushed;        // +0x20
};
static_assert(offsetof(CTempEntsPredictionSystem, m_pSuppressHost) == 0x18, "m_pSuppressHost");
static_assert(offsetof(CTempEntsPredictionSystem, m_nStatusPushed) == 0x20, "m_nStatusPushed");

class IServerTempEntsSystem : public CTempEntsPredictionSystem {
public:
    virtual void ArmorRicochet(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir);
    virtual void BeamEntPoint(IRecipientFilter& filter, float delay, CEntityIndex startEntity, const Vector* start,
                  CEntityIndex endEntity, const Vector* end,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed);
    virtual void BeamEnts(IRecipientFilter& filter, float delay, CEntityIndex startEntity, CEntityIndex endEntity,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed);
    virtual void BeamPoints(IRecipientFilter& filter, float delay, const Vector* start, const Vector* end,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed);
    virtual void TeSlot6();
    virtual void BloodStream(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, int r, int g, int b, int a, int amount);
    virtual void BSPDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, const Vector* sAxis, uint32_t entity, uint32_t index);
    virtual void ProjectedDecal(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float distance, int index);
    virtual void Bubbles(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float height, uint32_t count, float speed);
    virtual void BubbleTrail(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float waterz, int count, float speed);
    virtual void Decal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* start, uint32_t entity, uint32_t hitbox, uint32_t index);
    virtual void Explosion(IRecipientFilter& filter, float delay, const CMsgTEExplosion& explosion);
    virtual void ShatterSurface(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles,
                        const Vector* force, const Vector* forcePos, float width, float height, float shardSize,
                        uint32_t surfaceType, int frontR, int frontG, int frontB, int backR, int backG, int backB);
    virtual void GlowSprite(IRecipientFilter& filter, float delay, const Vector* origin, float life, float scale, uint32_t brightness);
    virtual void Fizz(IRecipientFilter& filter, float delay, CBaseEntity* entity, uint32_t density, int32_t current);
    virtual void LargeFunnel(IRecipientFilter& filter, float delay, const Vector* origin, uint32_t reversed);
    virtual void EnergySplash(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir, bool explosive);
    virtual void TeSlot19(); virtual void TeSlot20();
    virtual void Sparks(IRecipientFilter& filter, float delay, const Vector* origin, int magnitude, int length, const Vector* direction);
    virtual void WorldDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, int index);
    virtual void MuzzleFlash(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float scale, uint32_t type);
    virtual void Dust(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, float size, float speed);
    virtual void PhysicsProp(IRecipientFilter& filter, float delay, CWeakHandle<CModel> model, uint32_t skin,
                     const Vector* origin, const QAngle* angles, float scale, const Vector* velocity,
                     uint32_t flags, uint32_t effects, int r, int g, int b);
    virtual float GetServerTime(); // slot 26 (+0xd0)
};

class CTempEntsSystem : public IServerTempEntsSystem {
public:
    void ArmorRicochet(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir) override;
    void BeamEntPoint(IRecipientFilter& filter, float delay, CEntityIndex startEntity, const Vector* start,
                  CEntityIndex endEntity, const Vector* end,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed) override;
    void BeamEnts(IRecipientFilter& filter, float delay, CEntityIndex startEntity, CEntityIndex endEntity,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed) override;
    void BeamPoints(IRecipientFilter& filter, float delay, const Vector* start, const Vector* end,
                  CWeakHandle<CModel> model, CWeakHandle<CModel> halo, int startFrame, int frameRate,
                  float life, float width, float endWidth, int fadeLength, float amplitude,
                  int r, int g, int b, int a, int speed) override;
    void BloodStream(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, int r, int g, int b, int a, int amount) override;
    void BSPDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, const Vector* sAxis, uint32_t entity, uint32_t index) override;
    void ProjectedDecal(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float distance, int index) override;
    void Bubbles(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float height, uint32_t count, float speed) override;
    void BubbleTrail(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float waterz, int count, float speed) override;
    void Decal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* start, uint32_t entity, uint32_t hitbox, uint32_t index) override;
    void Explosion(IRecipientFilter& filter, float delay, const CMsgTEExplosion& explosion) override;
    void ShatterSurface(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles,
                        const Vector* force, const Vector* forcePos, float width, float height, float shardSize,
                        uint32_t surfaceType, int frontR, int frontG, int frontB, int backR, int backG, int backB) override;
    void GlowSprite(IRecipientFilter& filter, float delay, const Vector* origin, float life, float scale, uint32_t brightness) override;
    void Fizz(IRecipientFilter& filter, float delay, CBaseEntity* entity, uint32_t density, int32_t current) override;
    void LargeFunnel(IRecipientFilter& filter, float delay, const Vector* origin, uint32_t reversed) override;
    void EnergySplash(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir, bool explosive) override;
    void Sparks(IRecipientFilter& filter, float delay, const Vector* origin, int magnitude, int length, const Vector* direction) override;
    void WorldDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, int index) override;
    void MuzzleFlash(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float scale, uint32_t type) override;
    void Dust(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, float size, float speed) override;
    void PhysicsProp(IRecipientFilter& filter, float delay, CWeakHandle<CModel> model, uint32_t skin,
                     const Vector* origin, const QAngle* angles, float scale, const Vector* velocity,
                     uint32_t flags, uint32_t effects, int r, int g, int b) override;
    float GetServerTime() override; // server.dll:0x2a3200 (66 B)
};
