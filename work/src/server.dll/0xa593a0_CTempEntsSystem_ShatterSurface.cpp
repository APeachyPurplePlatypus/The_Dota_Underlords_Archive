#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_tempents.h"
#include "source2/server_te_shatter_surface.h"

extern CTEShatterSurface g_ShatterSurface; // server.dll:0x11fb990

// src: guess - server.dll:0xa5ef80 builds and posts TE_ShatterSurfaceId.
void TE_ShatterSurface(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles,
                        const Vector* force, const Vector* forcePos, float width, float height, float shardSize,
                        uint32_t surfaceType, int frontR, int frontG, int frontB, int backR, int backG, int backB) {
    auto& msg = g_ShatterSurface.m_Msg;
    auto* pos = msg.mutable_origin();
    pos->set_x(origin->x);
    pos->set_y(origin->y);
    pos->set_z(origin->z);
    auto* rot = msg.mutable_angles();
    rot->set_x(angles->x);
    rot->set_y(angles->y);
    rot->set_z(angles->z);
    auto* impulse = msg.mutable_force();
    impulse->set_x(force->x);
    impulse->set_y(force->y);
    impulse->set_z(force->z);
    auto* point = msg.mutable_forcepos();
    point->set_x(forcePos->x);
    point->set_y(forcePos->y);
    point->set_z(forcePos->z);
    msg.set_width(width);
    msg.set_height(height);
    msg.set_shardsize(shardSize);
    msg.set_surfacetype(surfaceType);
    // The shipped helper uses green for both channels at 0xa5f319 and 0xa5f320.
    msg.set_frontcolor(uint8_t(frontR) | (uint8_t(frontG) << 8) | (uint8_t(frontG) << 16) | 0xff000000u);
    msg.set_backcolor(uint8_t(backR) | (uint8_t(backG) << 8) | (uint8_t(backB) << 16) | 0xff000000u);

    auto* events = g_pGameEventSystem;
    auto* message = g_pShatterSurfaceEvent;
    g_pNetworkMessages->PrepareNetworkMessage(message);
    events->PostEventAbstract(-1, false, &filter, message, &msg, sizeof(msg));
}

// src: guess - slot 14 suppresses predicted surface shatter events.
void CTempEntsSystem::ShatterSurface(IRecipientFilter& filter, float delay, const Vector* origin, const QAngle* angles,
                        const Vector* force, const Vector* forcePos, float width, float height, float shardSize,
                        uint32_t surfaceType, int frontR, int frontG, int frontB, int backR, int backG, int backB) {
    if (!SuppressTE(filter))
        TE_ShatterSurface(filter, delay, origin, angles, force, forcePos, width, height, shardSize,
                          surfaceType, frontR, frontG, frontB, backR, backG, backB);
}
