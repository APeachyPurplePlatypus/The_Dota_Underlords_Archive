// src: RTTI (.?AVCAssetModifier@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!V_stricmp_fast).
// Reconstructed Source 2 server CAssetModifier method (1 RVA / 38 B):
//   MatchesAssetName (0x9da860, 38 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_asset_modifier.h"

// server.dll:0x9da860 (38 B)
bool CAssetModifier::MatchesAssetName(const char* pszAssetName) const {
    return V_stricmp_fast(m_sAsset.Get(), pszAssetName) == 0;
}
