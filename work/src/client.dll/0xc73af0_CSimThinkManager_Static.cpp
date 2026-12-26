// src: RTTI CSimThinkManager : ISimulationThinkManager; same shape as the public SDK simthinkmanager (an entity index ->
//      list slot table filled with 0xffff, plus the list of thinking entities). Object client.dll:0x10abbc0.
//      In the server the object is server.dll:0x11f4118.
//   atexit destructor     client.dll:0xc73af0, server.dll:0xc3dd60 (233 B, .text$yd)
//   dynamic initialiser   client.dll:0x283e0, server.dll:0x57b00 (288 B; not matched from here: ours calls the constructor
//                         out of line, while the shipped code has it expanded)

#include "source2/sim_think_manager.h"

static CSimThinkManager g_SimThinkManager; // public SDK name
