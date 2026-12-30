#include "source2/client_env_cubemap.h"
#include "source2/interfaces/iapplication.h"
#include "source2/tier1/keyvalues.h"

static int GetEnvironmentMapCacheSize()
{
    if (g_nEnvironmentMapCacheSize == -1) {
        g_nEnvironmentMapCacheSize = 0;
        if (g_pApplication) {
            auto* settings = static_cast<KeyValues*>(g_pApplication->GetAppSystemInterface());
            if (settings)
                g_nEnvironmentMapCacheSize = settings->GetInt("WorldRenderer/EnvironmentMapCacheSize", g_nEnvironmentMapCacheSize);
        }
    }
    return g_nEnvironmentMapCacheSize;
}

// src: guess - C_EnvCubemap and C_EnvCombinedLightProbeVolume pass their slot by address.
void ReleaseEnvironmentMapSlot(int& slot)
{
    if (GetEnvironmentMapCacheSize() < 1 || slot == -1)
        return;

    // src: str - tier0 lock diagnostics retain the shipped source path and line.
    g_EnvironmentMapMutex.Lock(R"(C:\buildworker\dac_rel_win64\build\src\game\shared\env_cubemap.cpp)", 240);
    g_EnvironmentMapSlots.Clear(slot);
    slot = -1;
    if (g_EnvironmentMapSlots.IsAllClear())
        g_hEnvironmentMapCache.Release();
    g_EnvironmentMapMutex.Unlock(nullptr, -1);
}
