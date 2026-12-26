// src: public Source SDK mathlib/collisionutils.cpp — IntersectRayWithBox (CBaseTrace overload)
//      server.dll:0x98f110 / client.dll:0x8b9cd0 (550 B x2, single chunk)

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_collision.h"
#include "source2/mathlib_vector_inlines.h"

extern const Vector vec3_origin; // src: server.dll:0x12557a0 / client.dll (public SDK mathlib/vector.h)

// src: public Source SDK cmodel.h — cplane_t
struct cplane_t {
    Vector normal;
    float dist;
    uint8_t type;
    uint8_t signbits;
    uint8_t m_nReserved0;
    uint8_t m_nReserved1;
};
static_assert(sizeof(cplane_t) == 0x14, "cplane_t size");

// src: public Source SDK cmodel.h — CBaseTrace (Source 2 layout matching CGameTrace prefix in gamemovement.h)
class CBaseTrace {
public:
    Vector startpos;
    Vector endpos;
    Vector hitpoint;
    cplane_t plane;
    float fraction;
    uint64_t contents;
    bool startsolid;
};
static_assert(offsetof(CBaseTrace, plane) == 0x24, "CBaseTrace::plane");
static_assert(offsetof(CBaseTrace, fraction) == 0x38, "CBaseTrace::fraction");
static_assert(offsetof(CBaseTrace, contents) == 0x40, "CBaseTrace::contents");
static_assert(offsetof(CBaseTrace, startsolid) == 0x48, "CBaseTrace::startsolid");

static const uint64_t CONTENTS_SOLID = 0x1;

bool IntersectRayWithBox(
    const Vector& vecRayStart,
    const Vector& vecRayDelta,
    const Vector& boxMins,
    const Vector& boxMaxs,
    float flTolerance,
    CBaseTrace* pTrace)
{
    pTrace->startpos = vecRayStart;
    pTrace->endpos = vecRayStart;
    pTrace->endpos += vecRayDelta;
    pTrace->startsolid = false;
    pTrace->fraction = 1.0f;
    pTrace->contents = 0;

    BoxTraceInfo_t trace;
    if (!IntersectRayWithBox(vecRayStart, vecRayDelta, boxMins, boxMaxs, flTolerance, &trace)) {
        return false;
    }

    pTrace->startsolid = trace.startsolid;

    if (trace.t1 < trace.t2 && trace.t1 >= 0.0f) {
        if (trace.startsolid) {
            trace.t1 = 0.0f;
        }
        pTrace->fraction = trace.t1;
        VectorMA(pTrace->startpos, trace.t1, vecRayDelta, pTrace->endpos);
        pTrace->contents = CONTENTS_SOLID;
        pTrace->plane.normal = vec3_origin;
        if (trace.hitside >= 3) {
            trace.hitside -= 3;
            pTrace->plane.dist = boxMaxs[trace.hitside];
            pTrace->plane.normal[trace.hitside] = 1.0f;
        } else {
            pTrace->plane.dist = -boxMins[trace.hitside];
            pTrace->plane.normal[trace.hitside] = -1.0f;
        }
        pTrace->plane.type = static_cast<uint8_t>(trace.hitside);
        return true;
    }

    if (trace.startsolid) {
        pTrace->fraction = 0.0f;
        pTrace->endpos = vecRayStart;
        pTrace->contents = CONTENTS_SOLID;
        pTrace->plane.dist = pTrace->startpos[0];
        pTrace->plane.normal.Init(1.0f, 0.0f, 0.0f);
        pTrace->plane.type = 0;
        pTrace->startpos = vecRayStart + vecRayDelta * trace.t2;
        return true;
    }

    return false;
}
