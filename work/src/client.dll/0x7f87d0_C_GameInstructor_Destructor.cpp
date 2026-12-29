// src: RTTI .?AVC_GameInstructor@@; public SDK (Alien Swarm) c_gameinstructor.cpp
//      client.dll:0x7f87d0 (399 B) the implicit destructor, 0x7f8790 (52 B) the scalar deleting destructor
#include "source2/client_game_instructor.h"

// Brings the vtable and with it both destructors into the object.
C_GameInstructor::C_GameInstructor() = default;
