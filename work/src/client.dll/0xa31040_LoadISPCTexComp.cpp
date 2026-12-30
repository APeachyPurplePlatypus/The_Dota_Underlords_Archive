#include "source2/bitmap_texcomp_loader.h"
#include "source2/interfaces/ifilesystem.h"
#include "source2/tier1/utlmemory.h"

// src: tier0.dll imports in bitmap\ispc_compressor_loader.cpp
extern "C" __declspec(dllimport) void* Plat_LoadModule(const char* name, int* error);
extern "C" __declspec(dllimport) void* Plat_GetModuleProcAddress(void* module, const char* name);

// src: guess - cached module and readiness flag at client.dll:0x1117070 and 0x111706c.
static void* s_texCompModule;
static bool s_texCompReady;

CompressBlocksBC6H_t g_pfnCompressBlocksBC6H;
CompressBlocksBC7_t g_pfnCompressBlocksBC7;
GetProfile_bc6h_t g_pfnGetProfileBC6H[k_nTexCompQualityCount];
GetProfile_bc7_t g_pfnGetProfileBC7[k_nTexCompQualityCount];
GetProfile_bc7_t g_pfnGetProfileBC7Alpha[k_nTexCompQualityCount];

// src: client.dll:0x102bdf8..0x102be87. Adjacent quality levels share a profile at the ends.
static const char* s_bc7Profiles[k_nTexCompQualityCount] = {
    "GetProfile_ultrafast", "GetProfile_veryfast", "GetProfile_fast",
    "GetProfile_basic", "GetProfile_slow", "GetProfile_slow"
};
static const char* s_bc7AlphaProfiles[k_nTexCompQualityCount] = {
    "GetProfile_alpha_ultrafast", "GetProfile_alpha_veryfast", "GetProfile_alpha_fast",
    "GetProfile_alpha_basic", "GetProfile_alpha_slow", "GetProfile_alpha_slow"
};
static const char* s_bc6hProfiles[k_nTexCompQualityCount] = {
    "GetProfile_bc6h_veryfast", "GetProfile_bc6h_veryfast", "GetProfile_bc6h_fast",
    "GetProfile_bc6h_basic", "GetProfile_bc6h_slow", "GetProfile_bc6h_veryslow"
};

// src: str
bool LoadISPCTexComp()
{
    if (s_texCompModule)
        return s_texCompReady;

    const char* moduleName = "ispc_texcomp.dll";
    const char* sourceFile = "C:\\buildworker\\dac_rel_win64\\build\\src\\bitmap\\ispc_compressor_loader.cpp";
    int error;
    s_texCompModule = Plat_LoadModule(moduleName, &error);
    if (!s_texCompModule) {
        if (g_pFullFileSystem)
            g_pFullFileSystem->ReportModuleFailure(0, moduleName);
        UTL_ERROR(sourceFile, 94, __FUNCTION__, "Unable to load %s, error %d\n", moduleName, error);
    }

    g_pfnCompressBlocksBC6H = reinterpret_cast<CompressBlocksBC6H_t>(
        Plat_GetModuleProcAddress(s_texCompModule, "CompressBlocksBC6H"));
    g_pfnCompressBlocksBC7 = reinterpret_cast<CompressBlocksBC7_t>(
        Plat_GetModuleProcAddress(s_texCompModule, "CompressBlocksBC7"));

    // The shipped loader checks only BC6H before resolving the profiles.
    if (!g_pfnCompressBlocksBC6H)
        goto missingEntryPoint;

    for (int i = 0; i < k_nTexCompQualityCount; ++i) {
        g_pfnGetProfileBC6H[i] = reinterpret_cast<GetProfile_bc6h_t>(
            Plat_GetModuleProcAddress(s_texCompModule, s_bc6hProfiles[i]));
        g_pfnGetProfileBC7[i] = reinterpret_cast<GetProfile_bc7_t>(
            Plat_GetModuleProcAddress(s_texCompModule, s_bc7Profiles[i]));
        g_pfnGetProfileBC7Alpha[i] = reinterpret_cast<GetProfile_bc7_t>(
            Plat_GetModuleProcAddress(s_texCompModule, s_bc7AlphaProfiles[i]));
        if (!g_pfnGetProfileBC6H[i] || !g_pfnGetProfileBC7[i] || !g_pfnGetProfileBC7Alpha[i])
            goto missingEntryPoint;
    }

    s_texCompReady = true;
    return true;

missingEntryPoint:
    if (g_pFullFileSystem)
        g_pFullFileSystem->ReportModuleFailure(0, moduleName);
    UTL_ERROR(sourceFile, 103, __FUNCTION__, "Unable find required entry points in %s\n", moduleName);
}
