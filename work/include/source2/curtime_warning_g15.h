#pragma once
// src: disasm server.dll:0x792780 / client.dll:0x79fb80 (173 B x2, exact-refs on CommandLine + Warning);
//      str ("-curtimewarnings", "gpGlocals->curtime() called while IsInSimulation() is false\n",
//           "gpGlocals->rendertime() called while IsInSimulation() is true\n").
// Standalone Source 2 simulation curtime/rendertime warning check header.

#include <stdint.h>

#include "source2/tier0_commandline.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

void CheckCurtimeSimulationWarning(int32_t nMode);
