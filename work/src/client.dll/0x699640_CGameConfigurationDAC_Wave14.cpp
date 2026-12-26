// src: RTTI (.?AVCGameConfigurationDAC@@ in client.dll & server.dll;
//      str "game" @ 0xd6dadc, str "console" @ 0xd6db30, str "options" @ 0xe3cf60,
//      str "localonly" @ 0xd6dc78, str "listenserver" @ 0xd5faa8, str "mode" @ 0xd119bc,
//      str "loadmap" @ 0xe3cfa8, str "<empty>" @ 0xd37e40, str "levelname" @ 0xd6dd20,
//      str "dac_dashboard" @ 0xe3cfb0)
// Reconstructed Source 2 CGameConfigurationDAC Wave 14 method (client.dll:0x699640, 287 B + server.dll:0x1a2e80, 287 B):
//   GetInitialLoopMode (client.dll:0x699640, server.dll:0x1a2e80, 287 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/game_config_dac.h"

struct ConfigUtlString_t {
    char* m_pString;

    void Set(const char* pszValue); // src: client.dll:0xbf6550
};
static_assert(sizeof(ConfigUtlString_t) == 0x08, "ConfigUtlString_t size");

struct ConfigKeyValues_t {
    static void* operator new(size_t nSize);                   // src: client.dll:0xbfc8e0
    explicit ConfigKeyValues_t(const char* pszSetName);        // src: client.dll:0xbfc780
    void SetInt(const char* pszKey, int32_t nValue);           // src: client.dll:0xc050c0
    void SetString(const char* pszKey, const char* pszValue);  // src: client.dll:0xc052d0

    uint8_t m_OpaqueKV[0x14]; // RULE-EXCEPTION: filler-member, opaque KeyValues body (sizeof 0x14)
};
static_assert(sizeof(ConfigKeyValues_t) == 0x14, "ConfigKeyValues_t size");

class IApplication {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32();
    virtual int32_t GetRunMode(); // slot 33 (+0x108)
};
extern IApplication* g_pApplication; // src: client.dll:0x111bb40, server.dll:0x1254240 (VApplication001)

// client.dll:0x699640 (287 B), server.dll:0x1a2e80 (287 B)
void CGameConfigurationDAC::GetInitialLoopMode(
    int32_t eMode,
    ConfigUtlString_t* pOutLoopMode,
    ConfigKeyValues_t** ppOutOptions)
{
    *ppOutOptions = nullptr;
    switch (eMode) {
    case 0: {
        if (g_pApplication->GetRunMode() == 2) {
            pOutLoopMode->Set("console");
            return;
        }
        pOutLoopMode->Set("game");
        ConfigKeyValues_t* pKV = new ConfigKeyValues_t("options");
        pKV->SetInt("localonly", 1);
        pKV->SetString("mode", "listenserver");
        pKV->SetInt("loadmap", 1);
        pKV->SetString("levelname", "<empty>");
        pKV->SetInt("dac_dashboard", 1);
        *ppOutOptions = pKV;
        return;
    }
    case 1:
        pOutLoopMode->Set("game");
        return;
    default:
        pOutLoopMode->Set("console");
        return;
    }
}
