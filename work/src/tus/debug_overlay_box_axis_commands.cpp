// The console commands "cl_box" / "box" and "cl_axis" (registrations: ent_text_filter_instances.cpp).
// src: str "Draw a bbox\n\tArguments:  minx miny miny maxx maxy maxz <lifetime = 10.0> <r g b a>\n" (client.dll:0x27360)
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "../../include/source2/client_command_args.h"
#include "../../include/source2/debug_overlay_game_system.h"
#include "../../include/source2/mathlib_types.h"
#include "../../include/source2/mathlib/vector_inlines.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);
extern "C" __declspec(dllimport) int V_atoi(const char* pStr);
extern "C" __declspec(dllimport) double V_atof(const char* pStr);

extern const Quaternion quat_identity; // src: client.dll:0x104a850, server.dll:0x1134be0
extern void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix); // src: client.dll:0xad5770

#define MAX(a, b) (((a) > (b)) ? (a) : (b)) // public SDK basetypes.h

// guess: names; the forms of client.dll:0x6db960 / 0x6dbbd0 (debug_overlay_wrappers_g14.cpp), expanded in the commands
static inline void DrawOrientedBox(IDebugOverlay* pOverlay, const Vector& vecOrigin, const Vector& vecMins, const Vector& vecMaxs,
                                   const Quaternion& qOrientation, int r, int g, int b, int a, bool bNoDepthTest, float flDuration) {
    ColorRGBA_t color(static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b), static_cast<uint8_t>(a));
    pOverlay->AddBoxOverlay(vecOrigin, vecMins, vecMaxs, qOrientation, color, bNoDepthTest, flDuration);
}

static inline void DrawCoordFrame(IDebugOverlay* pOverlay, const Vector& vecOrigin, const QAngle& angles, float flScale, bool bNoDepthTest, float flDuration) {
    matrix3x4_t frame;
    AngleMatrix(angles, vecOrigin, frame);
    pOverlay->AddCoordFrameOverlay(frame, flScale, bNoDepthTest, flDuration);
}

// client.dll:0x2b1c50 (command "cl_box")
void CC_DrawBox(const CCommandContext& context, const CCommand& args) { // guess: name
    if (args.ArgC() < 4) {
        Msg("Usage:  %s minx miny miny maxx maxy maxz <lifetime = 10.0> <r g b a>\n", args[0]);
        return;
    }

    Vector vecMins(V_atof(args[1]), V_atof(args[2]), V_atof(args[3]));
    Vector vecMaxs = vecMins + Vector(4.0f, 4.0f, 4.0f);
    if (args.ArgC() >= 7) {
        vecMaxs = Vector(V_atof(args[4]), V_atof(args[5]), V_atof(args[6]));
    }

    float flLifetime = 10.0f;
    if (args.ArgC() >= 8) {
        flLifetime = MAX(V_atof(args[7]), 0.001f);
    }

    uint8_t rgba[4] = {255, 255, 255, 255};
    for (int i = 8; i < args.ArgC(); i++) {
        rgba[i - 8] = V_atoi(args[i]);
    }

    Vector vecCenter = (vecMins + vecMaxs) * 0.5f;
    vecMins -= vecCenter;
    vecMaxs -= vecCenter;
    DrawOrientedBox(g_pCurrentDebugOverlay, vecCenter, vecMins, vecMaxs, quat_identity, rgba[0], rgba[1], rgba[2], rgba[3], false, flLifetime);
}

// client.dll:0x2b1f80 (command "cl_axis")
void CC_DrawAxis(const CCommandContext& context, const CCommand& args) { // guess: name
    if (args.ArgC() < 7) {
        Msg("Usage:  %s x y z pitch yaw rol <lifetime = 10.0> <r g b a>\n", args[0]);
        return;
    }

    Vector vecOrigin(V_atof(args[1]), V_atof(args[2]), V_atof(args[3]));
    QAngle angles(V_atof(args[4]), V_atof(args[5]), V_atof(args[6]));

    float flLifetime = 10.0f;
    if (args.ArgC() >= 8) {
        flLifetime = MAX(V_atof(args[7]), 0.001f);
    }

    DrawCoordFrame(g_pCurrentDebugOverlay, vecOrigin, angles, 5.0f, false, flLifetime);
}
