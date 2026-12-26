#pragma once
// src: RTTI (.?AVCDACClientUI@@, .?AVC_PlayerResource@@ in client.dll)
//      str ("client" @ 0xd78a60, "Source2Client002" @ 0xe38e80, "PanoramaUIClient001" @ 0xd01338)
//      disasm client.dll:0x67a670, 0x7ff1d0 (verified shipped inline jle local-static guards < 0xa44650)
// Canonical Source 2 client static-local initializer methods (/d2OptimizeMagicStatics- TU;
// reads frozen client_dac_ui.h & client_entities.h 100% read-only; 0 pad virtuals, 0 ODR, 0 ??__F).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_dac_ui.h"
#include "source2/client_entities.h"

struct ClientAppSystemInfo_t {
    const char* m_pModuleName;
    const char* m_pInterfaceName;

    ClientAppSystemInfo_t(const char* pMod, const char* pIface)
        : m_pModuleName(pMod), m_pInterfaceName(pIface) {}
};

class CDACClientUIDepOps : public CDACClientUI {
public:
    const ClientAppSystemInfo_t* GetDependencies(); // src: client.dll:0x67a670 (144 B)
};
