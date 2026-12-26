#pragma once
// src: RTTI .?AVC_TempEntsSystem@@ (vtable client.dll:0xea5660, 30 slots). The names and the order of slots 2 to 25 are those of the server class
//      (server_tempents.h) and of the public Source SDK itempents.h. Proven for slots 2, 10, 11, 15, 17, 18 and 20 to 24 by the temporary entity
//      whose message the slot fills, for slot 13 by CMsgTEExplosion::Clear (0x585c20), for slot 25 by its argument list. Slots 3 to 7 are empty.
#include "source2/client_recipient_filter.h" // IRecipientFilter, IPredictionSystem

class CModel;
class CMsgTEExplosion;
template <class T> class CWeakHandle;

class ITempEntsSystem : public IPredictionSystem {
public:
    virtual bool SuppressTE(const IRecipientFilter& filter); // slot 1, client.dll:0x8c1490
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
    virtual void BeamRing();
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
    virtual void Fizz(IRecipientFilter& filter, float delay, C_BaseEntity* entity, uint32_t density, int32_t current);
    virtual void LargeFunnel(IRecipientFilter& filter, float delay, const Vector* origin, uint32_t reversed);
    virtual void EnergySplash(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir, bool explosive);
    virtual void PlayerDecal(IRecipientFilter& filter, float delay, const Vector* origin, int player, int entity); // guess: signature after the public SDK
    virtual void Smoke(IRecipientFilter& filter, float delay, const Vector* origin, float scale);
    virtual void Sparks(IRecipientFilter& filter, float delay, const Vector* origin, int magnitude, int length, const Vector* direction);
    virtual void WorldDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, int index);
    virtual void MuzzleFlash(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float scale, uint32_t type);
    virtual void Dust(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, float size, float speed);
    virtual void PhysicsProp(IRecipientFilter& filter, float delay, CWeakHandle<CModel> model, uint32_t skin,
                     const Vector* origin, const QAngle* angles, float scale, const Vector* velocity,
                     uint32_t flags, uint32_t effects, int r, int g, int b);
};

class C_TempEntsSystem : public ITempEntsSystem {
public:
    bool SuppressTE(const IRecipientFilter& filter) override;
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
    void Fizz(IRecipientFilter& filter, float delay, C_BaseEntity* entity, uint32_t density, int32_t current) override;
    void LargeFunnel(IRecipientFilter& filter, float delay, const Vector* origin, uint32_t reversed) override;
    void EnergySplash(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir, bool explosive) override;
    void PlayerDecal(IRecipientFilter& filter, float delay, const Vector* origin, int player, int entity) override; // guess: signature after the public SDK
    void Smoke(IRecipientFilter& filter, float delay, const Vector* origin, float scale) override;
    void Sparks(IRecipientFilter& filter, float delay, const Vector* origin, int magnitude, int length, const Vector* direction) override;
    void WorldDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, int index) override;
    void MuzzleFlash(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float scale, uint32_t type) override;
    void Dust(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, float size, float speed) override;
    void PhysicsProp(IRecipientFilter& filter, float delay, CWeakHandle<CModel> model, uint32_t skin,
                     const Vector* origin, const QAngle* angles, float scale, const Vector* velocity,
                     uint32_t flags, uint32_t effects, int r, int g, int b) override;
};
