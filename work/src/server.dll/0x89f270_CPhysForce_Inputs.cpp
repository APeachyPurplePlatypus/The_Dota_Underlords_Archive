// src: public Source SDK game/server/physconstraint.cpp CPhysForce (InputActivate, InputForceScale, ForceOn, ScaleForce).
#include "source2/server_phys_force.h"
#include "source2/entity_io.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"

inline void CPhysForce::ForceOn() {
    if (m_pController)
        return;

    ActivateForce();
    if (m_forceTime) {
        Entity_SetNextThink(this, CurTime() + m_forceTime, ThinkContextToken());
        Entity_SetThink(this, static_cast<BASEPTR>(&CPhysForce::ForceOff), 0.0f, ThinkContextToken(), nullptr);
    }
}

inline void CPhysForce::ScaleForce(float scale) {
    if (!m_pController)
        ForceOn();
    m_integrator.ScaleConstantForce(scale);
    m_pController->WakeObjects();
}

// server.dll:0x89f270 (179 B)
void CPhysForce::InputActivate(inputdata_t& inputdata) {
    ForceOn();
}

// server.dll:0x89f340 (281 B)
void CPhysForce::InputForceScale(inputdata_t& inputdata) {
    ScaleForce(InputValueFloat(inputdata.value));
}
