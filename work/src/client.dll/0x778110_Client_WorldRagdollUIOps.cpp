// src: RTTI (.?AVCClientInput@@ in client.dll)
//      imp (tier0.dll!g_pMemAlloc, tier0.dll!LOG_GENERAL,
//           tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log)
//      disasm client.dll:0x82a890 (164 B)
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_entities.h"
#include "source2/client_dac_input.h"

// client.dll:0x82a890 (164 B)
void CClientInput::Shutdown() {
    m_Sub148.Reset();
    delete[] m_pArr10;
    m_pArr10 = nullptr;
    delete[] m_pArr68;
    m_pArr68 = nullptr;
}
