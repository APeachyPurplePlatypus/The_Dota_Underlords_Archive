// src: RTTI (.?AVCDAC_Underlord_Thinker@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_dac_underlord_thinker.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Underlord_Thinker scalar deleting destructor (1 RVA / 120 B):
//   ~CDAC_Underlord_Thinker (0x39ddc0, 120 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_dac_underlord_thinker.h"

// server.dll:0x39ddc0 (120 B, ??_GCDAC_Underlord_Thinker@@UEAAPEAXI@Z)
CDAC_Underlord_Thinker::~CDAC_Underlord_Thinker() {
    if (m_pModifierManager) {
        delete m_pModifierManager;
        m_pModifierManager = nullptr;
    }
}
