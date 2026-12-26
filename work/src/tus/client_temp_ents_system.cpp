// Slots of C_TempEntsSystem that fill the message of a temporary entity and play it, one /GL group with the TE_ functions behind them.
// src: RTTI .?AVC_TempEntsSystem@@ (vtable client.dll:0xea5660); each TE_ function ends with the call of the handler that the entity's Init
//      registers (client_temp_entity_init.cpp), which names the slot. guess: the names of the TE_ functions, after the public Source SDK te.h.
// The TE_ functions are real neighbours that do not match yet, so they have no row: shipped sets the three has-bits of a CMsgVector with
//      three `or` on memory, ours keeps them in a register. They do not read filter and delay, so the link removes both from the calls.
#include "source2/tempents_system.h"
#include "source2/client_temp_entities.h"
#include "networkbasetypes.pb.cc"

template <class TMessage, class TVector>
static inline void SetVectorMessage(TMessage* pMsg, const TVector& vec) { // guess: name
    pMsg->set_x(vec.x);
    pMsg->set_y(vec.y);
    pMsg->set_z(vec.z);
}

extern CTEArmorRicochet g_TEArmorRicochet;

// client.dll:0x8c6cf0 (476 B), real neighbour, does not match yet
void TE_ArmorRicochet(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir) {
    CMsgTEArmorRicochet& msg = g_TEArmorRicochet.m_Msg;
    SetVectorMessage(msg.mutable_pos(), *pos);
    SetVectorMessage(msg.mutable_dir(), *dir);
    g_TEArmorRicochet.OnMessage(msg);
}

// client.dll:0x8c14c0, slot 2
void C_TempEntsSystem::ArmorRicochet(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir) {
    if (!SuppressTE(filter))
        TE_ArmorRicochet(filter, delay, pos, dir);
}

extern CTEBubbles g_TEBubbles;

// client.dll:0x8c8460 (530 B), real neighbour, does not match yet
void TE_Bubbles(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float height, uint32_t count, float speed) {
    CMsgTEBubbles& msg = g_TEBubbles.m_Msg;
    SetVectorMessage(msg.mutable_mins(), *mins);
    SetVectorMessage(msg.mutable_maxs(), *maxs);
    msg.set_height(height);
    msg.set_count(count);
    msg.set_speed(speed);
    g_TEBubbles.OnMessage(msg);
}

// client.dll:0x8c1580, slot 10
void C_TempEntsSystem::Bubbles(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float height, uint32_t count, float speed) {
    if (!SuppressTE(filter))
        TE_Bubbles(filter, delay, mins, maxs, height, count, speed);
}

extern CTEBubbleTrail g_TEBubbleTrail;

// client.dll:0x8c8af0 (543 B), real neighbour, does not match yet
void TE_BubbleTrail(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float waterz, int count, float speed) {
    CMsgTEBubbleTrail& msg = g_TEBubbleTrail.m_Msg;
    SetVectorMessage(msg.mutable_mins(), *mins);
    SetVectorMessage(msg.mutable_maxs(), *maxs);
    msg.set_waterz(waterz);
    msg.set_count(count);
    msg.set_speed(speed);
    g_TEBubbleTrail.OnMessage(msg);
}

// client.dll:0x8c15e0, slot 11
void C_TempEntsSystem::BubbleTrail(IRecipientFilter& filter, float delay, const Vector* mins, const Vector* maxs, float waterz, int count, float speed) {
    if (!SuppressTE(filter))
        TE_BubbleTrail(filter, delay, mins, maxs, waterz, count, speed);
}

extern CTEEnergySplash g_TEEnergySplash;

// client.dll:0x8ceaa0 (497 B), real neighbour, does not match yet
void TE_EnergySplash(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir, bool explosive) {
    CMsgTEEnergySplash& msg = g_TEEnergySplash.m_Msg;
    SetVectorMessage(msg.mutable_pos(), *pos);
    SetVectorMessage(msg.mutable_dir(), *dir);
    msg.set_explosive(explosive);
    g_TEEnergySplash.OnMessage(msg);
}

// client.dll:0x8c1bf0, slot 18
void C_TempEntsSystem::EnergySplash(IRecipientFilter& filter, float delay, const Vector* pos, const Vector* dir, bool explosive) {
    if (!SuppressTE(filter))
        TE_EnergySplash(filter, delay, pos, dir, explosive);
}

extern CTESparks g_TESparks;

// client.dll:0x8d1fa0 (574 B), real neighbour, does not match yet
void TE_Sparks(IRecipientFilter& filter, float delay, const Vector* origin, int magnitude, int length, const Vector* direction) {
    CMsgTESparks& msg = g_TESparks.m_Msg;
    SetVectorMessage(msg.mutable_origin(), *origin);
    msg.set_magnitude(magnitude);
    msg.set_length(length);
    Vector vecDirection(0.0f, 0.0f, 0.0f);
    if (direction)
        vecDirection = *direction;
    SetVectorMessage(msg.mutable_direction(), vecDirection);
    g_TESparks.OnMessage(msg);
}

// client.dll:0x8c1e40, slot 21
void C_TempEntsSystem::Sparks(IRecipientFilter& filter, float delay, const Vector* origin, int magnitude, int length, const Vector* direction) {
    if (!SuppressTE(filter))
        TE_Sparks(filter, delay, origin, magnitude, length, direction);
}

extern CTEWorldDecal g_TEWorldDecal;

// client.dll:0x8d24b0 (496 B), real neighbour, does not match yet
void TE_WorldDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, int index) {
    CMsgTEWorldDecal& msg = g_TEWorldDecal.m_Msg;
    SetVectorMessage(msg.mutable_origin(), *origin);
    SetVectorMessage(msg.mutable_normal(), *normal);
    msg.set_index(index);
    g_TEWorldDecal.OnMessage(msg);
}

// client.dll:0x8c1e80, slot 22
void C_TempEntsSystem::WorldDecal(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* normal, int index) {
    if (!SuppressTE(filter))
        TE_WorldDecal(filter, delay, origin, normal, index);
}

extern CTEMuzzleFlash g_TEMuzzleFlash;

// client.dll:0x8d0a00 (460 B), real neighbour, does not match yet
void TE_MuzzleFlash(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float scale, uint32_t type) {
    CMsgTEMuzzleFlash& msg = g_TEMuzzleFlash.m_Msg;
    SetVectorMessage(msg.mutable_origin(), *origin);
    SetVectorMessage(msg.mutable_angles(), *angles);
    msg.set_scale(scale);
    msg.set_type(type);
    g_TEMuzzleFlash.OnMessage(msg);
}

// client.dll:0x8c1ec0, slot 23
void C_TempEntsSystem::MuzzleFlash(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles, float scale, uint32_t type) {
    if (!SuppressTE(filter))
        TE_MuzzleFlash(filter, delay, origin, angles, scale, type);
}

extern CTEDust g_TEDust;

// client.dll:0x8cfa90 (517 B), real neighbour, does not match yet
void TE_Dust(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, float size, float speed) {
    CMsgTEDust& msg = g_TEDust.m_Msg;
    SetVectorMessage(msg.mutable_origin(), *origin);
    SetVectorMessage(msg.mutable_direction(), *direction);
    msg.set_size(size);
    msg.set_speed(speed);
    g_TEDust.OnMessage(msg);
}

// client.dll:0x8c1f00, slot 24
void C_TempEntsSystem::Dust(IRecipientFilter& filter, float delay, const Vector* origin, const Vector* direction, float size, float speed) {
    if (!SuppressTE(filter))
        TE_Dust(filter, delay, origin, direction, size, speed);
}

extern CTEShatterSurface g_TEShatterSurface;

// client.dll:0x74430, shared by all handlers that do nothing
bool CTEShatterSurface::OnMessage(const CMsgTEShatterSurface& msg) {
    return true;
}

// client.dll:0x8cfda0 (1,007 B), real neighbour, does not match yet; the blue part of the front colour is not read, as in server.dll:0xa5ef80
void TE_ShatterSurface(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles,
                        const Vector* force, const Vector* forcePos, float width, float height, float shardSize,
                        uint32_t surfaceType, int frontR, int frontG, int frontB, int backR, int backG, int backB) {
    CMsgTEShatterSurface& msg = g_TEShatterSurface.m_Msg;
    SetVectorMessage(msg.mutable_origin(), *origin);
    SetVectorMessage(msg.mutable_angles(), *angles);
    SetVectorMessage(msg.mutable_force(), *force);
    SetVectorMessage(msg.mutable_forcepos(), *forcePos);
    msg.set_width(width);
    msg.set_height(height);
    msg.set_shardsize(shardSize);
    msg.set_surfacetype(surfaceType);
    msg.set_frontcolor(uint8_t(frontR) | (uint8_t(frontG) << 8) | (uint8_t(frontG) << 16) | 0xff000000u);
    msg.set_backcolor(uint8_t(backR) | (uint8_t(backG) << 8) | (uint8_t(backB) << 16) | 0xff000000u);
    g_TEShatterSurface.OnMessage(msg);
}

// client.dll:0x8c16f0, slot 14
void C_TempEntsSystem::ShatterSurface(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles,
                        const Vector* force, const Vector* forcePos, float width, float height, float shardSize,
                        uint32_t surfaceType, int frontR, int frontG, int frontB, int backR, int backG, int backB) {
    if (!SuppressTE(filter))
        TE_ShatterSurface(filter, delay, origin, angles, force, forcePos, width, height, shardSize,
                          surfaceType, frontR, frontG, frontB, backR, backG, backB);
}
