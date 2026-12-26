// src: str "CPhysBox" input table ("InputDisableMotion"; server.dll:0x8cf510).
#define GAME_DLL
#include "source2/server_phys_box.h"
#include "source2/server_disable_motion.h"

// server.dll:0x8d0e20 (206 B)
void CPhysBox::InputDisableMotion(inputdata_t&) {
    EntityDisableMotion(this);
}
