// src: RTTI (.?AVCNavObstacleEntity@@ in server.dll), disasm (server.dll:0xa19950, 405 B)
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/debug_overlay_game_system.h"

extern Vector vec3_origin;                   // src: server.dll:0x12557a0
extern const Quaternion quat_identity;       // src: server.dll:0x1134be0
extern const ColorRGBA_t COLOR_AQUAMARINE;   // src: server.dll:0x11faf14 (127, 255, 212, 255)
extern const ColorRGBA_t COLOR_YELLOW;       // src: server.dll:0x11faedc (255, 255, 0, 255)

// src: RTTI (.?AVCNavObstacleEntity@@ in server.dll); vtable slots +0x18 GetWorldBounds, +0x20 GetBounds
class CNavObstacleEntity {
public:
    virtual ~CNavObstacleEntity();                                                                      // +0x00
    virtual void Slot1();                                                                               // +0x08
    virtual void Slot2();                                                                               // +0x10
    virtual void GetWorldBounds(Vector& vMins, Vector& vMaxs) const;                                    // +0x18
    virtual void GetBounds(Vector& vOrigin, Vector& vMins, Vector& vMaxs, QAngle& angAngles) const;     // +0x20

    void DrawDebug(float flDuration) const; // src: guess - server.dll:0xa19950 (405 B)
};

void CNavObstacleEntity::DrawDebug(float flDuration) const {
    if (!g_pDebugOverlay) {
        return;
    }

    {
        Vector vOrigin;
        Vector vMins;
        Vector vMaxs;
        QAngle angAngles;
        GetBounds(vOrigin, vMins, vMaxs, angAngles);

        Quaternion qOrientation{ RadianEuler(angAngles) };
        g_pDebugOverlay->AddBoxOverlay(vOrigin, vMins, vMaxs, qOrientation, COLOR_AQUAMARINE, true, flDuration);
    }

    {
        Vector vWorldMins;
        Vector vWorldMaxs;
        vWorldMins += -0.01f;
        vWorldMaxs += 0.01f;
        GetWorldBounds(vWorldMins, vWorldMaxs);
        g_pDebugOverlay->AddBoxOverlay(vec3_origin, vWorldMins, vWorldMaxs, quat_identity, COLOR_YELLOW, true, flDuration);
    }
}
