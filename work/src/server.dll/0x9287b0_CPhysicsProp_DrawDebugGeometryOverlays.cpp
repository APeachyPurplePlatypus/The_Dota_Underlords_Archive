// src: RTTI (.?AVCPhysicsProp@@ in server.dll, vtable 0xf69ce0 slot 13: server.dll:0x9287b0 [503 B, 5 chunks]);
//      ConVar prop_debug_vr_collision (server.dll:0x128bd20, help string 0xf66700 naming every collision group and color);
//      public Source SDK props.cpp CPhysicsProp::DrawDebugGeometryOverlays;
//      g_pDebugOverlay (0x12b6380), vec3_angle (0x12557b0), CBaseProp::DrawDebugGeometryOverlays (0x708bf0).
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW

#include "source2/collision_property_inlines.h"
#include "source2/interfaces/idebugoverlay.h"

extern ConVar prop_debug_vr_collision; // src: server.dll:0x128bd20

enum {
    OVERLAY_BBOX_BIT = 0x20,
    COLLISION_GROUP_DEFAULT = 4,
    COLLISION_GROUP_DEBRIS = 5,
    COLLISION_GROUP_PROPS = 24,
    COLLISION_GROUP_PROPS_VR_INTERACTIVE_DEBRIS = 25,
    COLLISION_GROUP_PROPS_VR_DEBRIS = 26,
};

static inline bool IsBoundsDefinedInEntitySpace(const CCollisionProperty& collision) {
    return (collision.m_nSolidType != 0 && collision.m_nSolidType != 2);
}

// server.dll:0x9287b0 (503 B, 5 chunks: 0x9287b0, 0x9287db, 0x9288da, 0x928980, 0x928996)
void CPhysicsProp::DrawDebugGeometryOverlays(uint64_t nDebugBits) {
    if (prop_debug_vr_collision.GetBool() && (nDebugBits & OVERLAY_BBOX_BIT) != 0) {
        int r = 0;
        int g = 0;
        int b = 0;

        if ((!GetCollisionProp() ? COLLISION_GROUP_DEFAULT : GetCollisionProp()->m_CollisionGroup) == COLLISION_GROUP_PROPS) {
            r = g = b = 255;
        } else if ((!GetCollisionProp() ? COLLISION_GROUP_DEFAULT : GetCollisionProp()->m_CollisionGroup) == COLLISION_GROUP_PROPS_VR_INTERACTIVE_DEBRIS) {
            g = 255;
        } else if ((!GetCollisionProp() ? COLLISION_GROUP_DEFAULT : GetCollisionProp()->m_CollisionGroup) == COLLISION_GROUP_PROPS_VR_DEBRIS) {
            r = PropSlot262() ? 255 : 128;
        } else if ((!GetCollisionProp() ? COLLISION_GROUP_DEFAULT : GetCollisionProp()->m_CollisionGroup) == COLLISION_GROUP_DEBRIS) {
            b = 255;
        } else {
            g = b = r = 90;
        }

        if (m_pCollision) {
            const QAngle& angles =
                IsBoundsDefinedInEntitySpace(m_Collision) ? m_Collision.GetCollisionAngles() : vec3_angle;
            const Vector& origin = m_Collision.GetCollisionOrigin();
            if (g_pDebugOverlay) {
                g_pDebugOverlay->AddBoxOverlayLegacy(
                    origin,
                    m_Collision.m_vecMins,
                    m_Collision.m_vecMaxs,
                    &angles,
                    r, g, b, 0, 0.0);
            }
        }

        nDebugBits &= ~static_cast<uint64_t>(OVERLAY_BBOX_BIT);
    }

    CBaseProp::DrawDebugGeometryOverlays(nDebugBits);
}
