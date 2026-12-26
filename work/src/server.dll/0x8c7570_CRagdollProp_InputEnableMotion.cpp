// src: the "EnableMotion" input of CRagdollProp (server.dll:0x8bd640).
#define GAME_DLL
#include "source2/server_disable_motion.h"

// server.dll:0x8c7570 (138 B)
void CRagdollProp::InputEnableMotion(inputdata_t& inputdata) {
    EntityEnableMotion(this);
}
