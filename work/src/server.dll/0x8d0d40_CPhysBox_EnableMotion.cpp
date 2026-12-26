// src: public Source SDK game/server/physobj.cpp CPhysBox::EnableMotion.
#define GAME_DLL
#include "source2/server_disable_motion.h"
#include "source2/server_phys_box.h"

// server.dll:0x8d0d40 (216 B)
void CPhysBox::EnableMotion() {
    EntityEnableMotion(this);

    m_damageToEnableMotion = 0;
    m_flForceToEnableMotion = 0;

    m_OnMotionEnabled.FireOutput(this, this);
}
