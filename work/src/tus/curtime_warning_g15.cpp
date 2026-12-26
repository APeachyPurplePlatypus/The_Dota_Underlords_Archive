// src: disasm server.dll:0x792780 / client.dll:0x79fb80 (173 B x2, exact-refs; requires /d2OptimizeMagicStatics-)
#include "source2/curtime_warning_g15.h"

void CheckCurtimeSimulationWarning(int32_t nMode) {
    static bool s_bCurtimeWarnings = (CommandLine()->FindParm("-curtimewarnings", nullptr) != 0);
    if (s_bCurtimeWarnings) {
        switch (nMode) {
            case 0:
                Warning("gpGlocals->rendertime() called while IsInSimulation() is true\n");
                break;
            case 1:
                Warning("gpGlocals->curtime() called while IsInSimulation() is false\n");
                break;
        }
    }
}
