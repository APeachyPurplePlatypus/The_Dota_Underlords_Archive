// src: RTTI (.?AVCDACClientUI@@, .?AVC_PlayerResource@@ in client.dll)
//      str ("client" @ 0xd78a60, "Source2Client002" @ 0xe38e80, "PanoramaUIClient001" @ 0xd01338)
//      disasm client.dll:0x67a670, 0x7ff1d0 (2 unchained fns, 259 B, verified shipped inline jle local-static guards)
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include /d2OptimizeMagicStatics-).

#include "source2/client_static_init_ops.h"

// client.dll:0x67a670 (144 B)
const ClientAppSystemInfo_t* CDACClientUIDepOps::GetDependencies() {
    static ClientAppSystemInfo_t s_Dependencies[] = {
        { "client", "Source2Client002" },
        { "client", "PanoramaUIClient001" },
        { nullptr, nullptr },
    };
    return s_Dependencies;
}

// client.dll:0x7ff1d0 (115 B)
const Color& C_PlayerResource::GetPlayerColor(int iIndex) {
    if (static_cast<uint32_t>(iIndex) <= 31u) {
        return m_Colors[iIndex];
    }
    static Color s_DefaultColor(0, 0, 0, 0);
    return s_DefaultColor;
}
