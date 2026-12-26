// src: RTTI (.?AVCBuildCubemapsGameSystem@@ in client.dll:0x26f4c0)
//      str "-buildcubemaps" @ client.dll:0xd61b48
//      str "ResourceCompiler/DefaultMapBuilders/bakedlighting" @ client.dll:0xd621c8
//      str "Must enable \"%s\" in gameinfo.gi to use -buildcubemaps.\n" @ client.dll:0xd62350
//      str "vis_enable" @ client.dll:0xd62340
//      imp tier0.dll!CommandLine, LoggingSystem_IsChannelEnabled, LoggingSystem_Log, Plat_ExitProcess
// Reconstructed CBuildCubemapsGameSystem::Init (client.dll:0x26f4c0, 263 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_commandline.h"

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int32_t nChannelID, int32_t nSeverity);
extern "C" __declspec(dllimport) void LoggingSystem_Log(int32_t nChannelID, int32_t nSeverity, const char* pszMessage, ...);
extern "C" __declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int32_t nCode);

class IMapBuilderConfig {
public:
    int32_t GetInt(const char* pszKey, int32_t nDefault); // src: client.dll:0xbfd8d0
};

class IResourceCompilerHost {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual IMapBuilderConfig* GetMapBuilderConfig(); // slot 18 (+0x90)
};

extern IResourceCompilerHost* g_pDeferredLightRenderSystem; // src: client.dll:0x111bb40
extern int32_t g_nLogChannelCubemaps;                       // src: client.dll:0x1149d28

class IConVarTarget {
public:
    virtual void v00();
    virtual void SetValue(int32_t nValue); // slot 1 (+0x08)
};

class CConVarRefLocal {
public:
    CConVarRefLocal(const char* pszName); // src: client.dll:0xbf9740
    ~CConVarRefLocal();                   // src: client.dll:0xc728d0

    IConVarTarget* m_pConVar;
};

class CBuildCubemapsGameSystem {
public:
    virtual void v00();

    const char* m_pName;       // +0x08
    bool m_bInitFlag;          // +0x10
    bool m_bBuildingCubemaps;  // +0x11

    static void DisableVis() {
        static CConVarRefLocal vis_enable("vis_enable");
        vis_enable.m_pConVar->SetValue(0);
    }

    bool Init();
};

bool CBuildCubemapsGameSystem::Init() {
    if (CommandLine()->HasParm("-buildcubemaps")) {
        IMapBuilderConfig* pConfig = g_pDeferredLightRenderSystem->GetMapBuilderConfig();
        if (!pConfig->GetInt("ResourceCompiler/DefaultMapBuilders/bakedlighting", 0)) {
            if (LoggingSystem_IsChannelEnabled(g_nLogChannelCubemaps, 2)) {
                LoggingSystem_Log(
                    g_nLogChannelCubemaps,
                    2,
                    "Must enable \"%s\" in gameinfo.gi to use -buildcubemaps.\n",
                    "ResourceCompiler/DefaultMapBuilders/bakedlighting");
            }
            Plat_ExitProcess(0);
        }
        m_bBuildingCubemaps = true;
        static CConVarRefLocal vis_enable("vis_enable");
        vis_enable.m_pConVar->SetValue(0);
    }
    return true;
}
