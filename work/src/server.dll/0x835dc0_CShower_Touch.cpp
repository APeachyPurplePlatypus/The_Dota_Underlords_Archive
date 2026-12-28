// src: RTTI (.?AVCShower@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CShower sizeof 0x440, 0 fields, base CPointEntity 0x440);
//      public Source SDK game/server/env_spark.cpp CShower::Touch;
//      calls CBaseEntity::CalcAbsoluteVelocity (server.dll:0x7dcf30),
//            CBaseEntity::SetAbsVelocity (server.dll:0x3acbb0).
// Reconstructed Source 2 server CShower::Touch (server.dll:0x835dc0, 176 B).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"
#include "source2/mathlib/vector_inlines.h"

enum {
    SHOWER_FL_ONGROUND = 1,
    SHOWER_EFL_DIRTY_ABSVELOCITY = 1 << 12,
};

// ---- CShower (schema server.dll.json: sizeof 0x440, 0 fields, base CPointEntity 0x440) ----
class CShower : public CPointEntity {
public:
    void Touch(CBaseEntity* pOther) override; // server.dll:0x835dc0 (176 B)
};
static_assert(sizeof(CShower) == 0x440, "CShower size");

// server.dll:0x835dc0 (176 B)
void CShower::Touch(CBaseEntity* pOther) {
    (void)pOther;
    if (IsEFlagSet(SHOWER_EFL_DIRTY_ABSVELOCITY)) {
        CalcAbsoluteVelocity();
    }
    Vector vecVelocity = m_vecAbsVelocity;
    if (m_fFlags & SHOWER_FL_ONGROUND) {
        vecVelocity *= 0.1f;
    } else {
        vecVelocity *= 0.6f;
    }
    if ((vecVelocity.x * vecVelocity.x + vecVelocity.y * vecVelocity.y) < 10.0f) {
        m_flSpeed = 0.0f;
    }
    SetAbsVelocity(vecVelocity);
}
