// src: str - client.dll:0xa30df0, bitmap\ati_compress_loader.cpp
#include "source2/bitmap_texcomp_loader.h"
#include "source2/interfaces/ifilesystem.h"
#include "source2/tier1/utlmemory.h"

// src: imp:tier0.dll
extern "C" __declspec(dllimport) void* Plat_LoadModule(const char* moduleName, int* error);
extern "C" __declspec(dllimport) void* Plat_GetModuleProcAddress(void* module, const char* name);

extern void* g_hAtiCompress; // src: guess - module handle at client.dll:0x1117050

void LoadAtiCompress()
{
    if (g_pfnATI_TC_ConvertTexture)
        return;

    constexpr const char* moduleName = "ati_compress_wrapper.dll";
    constexpr const char* sourceFile = R"(C:\buildworker\dac_rel_win64\build\src\bitmap\ati_compress_loader.cpp)";
    int error;
    g_hAtiCompress = Plat_LoadModule(moduleName, &error);
    if (!g_hAtiCompress) {
        if (g_pFullFileSystem)
            g_pFullFileSystem->ReportModuleFailure(0, moduleName);
        UTL_ERROR(sourceFile, 35, __FUNCTION__, "Unable to load %s, error %d\n", moduleName, error);
    }

    g_pfnATI_TC_ConvertTexture = reinterpret_cast<ATI_TC_ConvertTexture_t>(
        Plat_GetModuleProcAddress(g_hAtiCompress, "ATI_TC_ConvertTexture_Wrapper"));
    g_pfnATI_TC_CalculateBufferSize = reinterpret_cast<ATI_TC_CalculateBufferSize_t>(
        Plat_GetModuleProcAddress(g_hAtiCompress, "ATI_TC_CalculateBufferSize_Wrapper"));
    if (!g_pfnATI_TC_ConvertTexture || !g_pfnATI_TC_CalculateBufferSize) {
        if (g_pFullFileSystem)
            g_pFullFileSystem->ReportModuleFailure(0, moduleName);
        UTL_ERROR(sourceFile, 47, __FUNCTION__, "Unable find required entry points in %s\n", moduleName);
    }
}
