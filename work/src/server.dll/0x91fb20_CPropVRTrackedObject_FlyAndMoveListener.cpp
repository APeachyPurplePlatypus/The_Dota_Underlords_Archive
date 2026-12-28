// src: RTTI .?AVCPropVRTrackedObject@@ (second and third vtable: 0xf6d450, 0xf6d438); the method names are guesses
#define GAME_DLL
#include "source2/server_prop_vr_tracked_object.h"
#include "source2/server_collision_attribute_change.h"

extern bool g_bVRFlyDoesNoclip; // src: server.dll:0x11e7d88, str "vr_vrfly_does_noclip"

constexpr int64_t COLLISION_LAYER_VR_FLY = 0x40000000; // guess: name; bit 30, excluded while the VR flight ignores walls

// server.dll:0x91fb20 (196 B)
void CPropVRTrackedObject::OnVRFlyStarted() {
    if (g_bVRFlyDoesNoclip)
        CollisionProp_AddInteractsExclude(&m_Collision, COLLISION_LAYER_VR_FLY);
}

// server.dll:0x91fbf0 (179 B)
void CPropVRTrackedObject::OnVRFlyStopped() {
    CollisionProp_RemoveInteractsExclude(&m_Collision, COLLISION_LAYER_VR_FLY);
}

// server.dll:0x91fcb0 (179 B)
void CPropVRTrackedObject::OnFakeVRMoveStarted() {
    CollisionProp_AddInteractsExclude(&m_Collision, COLLISION_LAYER_VR_FLY);
}

// server.dll:0x91fd70 (179 B)
void CPropVRTrackedObject::OnFakeVRMoveStopped() {
    CollisionProp_RemoveInteractsExclude(&m_Collision, COLLISION_LAYER_VR_FLY);
}
