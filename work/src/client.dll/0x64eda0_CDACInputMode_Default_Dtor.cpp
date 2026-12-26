// src: RTTI .?AVCDACInputMode_Default@@ (deleted by CDACInput::~CDACInput at client.dll:0x64ec59)
#define CLIENT_DLL
#include "source2/client_dac_input_mode.h"

template <>
void CUtlVector<CDacWpParticleLink, CUtlBlockMemory<CDacWpParticleLink, int> >::Purge(); // src: client.dll:0x633de0

// src: guess - out-of-line compiler-synthesized CDACInputMode_Default::~CDACInputMode_Default (client.dll:0x64eda0)
void DestroyDACInputModeDefault(CDACInputMode_Default* pMode) {
    pMode->~CDACInputMode_Default();
}
