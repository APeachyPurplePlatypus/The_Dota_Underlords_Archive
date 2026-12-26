// src: RTTI .?AVClientModeDACNormal@@ (vtable client.dll:0xe2e2b8, slot 2), .?AVCExternalWebApiService@@
// Link-time (/GL) group: every caller passes the one global object, so the link drops the argument of LoadConfigFile, which then
// uses the object's address itself.
#include "source2/client_external_web_api_service.h"
#include "source2/clientmode_shared.h"
#include "source2/filesystem.h"
#include "source2/flexscene_filesystem.h"
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/keyvalues.h"

extern "C" __declspec(dllimport) void Msg(const char* pszFormat, ...);     // imp:tier0.dll!Msg (client.dll:0xc89c78)
extern "C" __declspec(dllimport) void Warning(const char* pszFormat, ...); // imp:tier0.dll!Warning (client.dll:0xc89ca0)

extern IFileSystem* g_pFullFileSystem; // src: client.dll:0x111bc20

class IGameIntegrationDataService {
public:
    virtual ~IGameIntegrationDataService(); // slot 0 of the vtable client.dll:0xe52690
};

class CExternalWebApiService : public IGameIntegrationDataService {
public:
    CExternalWebApiService(const char* pszName, KeyValues* pConfig); // src: client.dll:0x6e6710

    uint8_t m_Opaque08[0xe0]; // +0x08..+0xe8 // RULE-EXCEPTION: filler-member, members that the constructor sets; none is used here
};
static_assert(sizeof(CExternalWebApiService) == 0xe8, "CExternalWebApiService size"); // the allocation at client.dll:0x6e72bc

// client.dll:0x6e7220 (453 B)
void CGameIntegrationServices::LoadConfigFile(const char* pszFileName) {
    Msg("Loading Game State Integration: %s\n", pszFileName);
    KeyValues config(pszFileName);
    if (!config.LoadFromFile(g_pFullFileSystem, CFmtStr("%s%s", "cfg/gamestate_integration/", pszFileName))) {
        Warning("Failed to parse %s\n", pszFileName);
        return;
    }
    m_vecServices.AddToTail(new CExternalWebApiService(pszFileName, &config));
}

// Expanded in client.dll:0x65f390
inline void CGameIntegrationServices::LoadConfigFiles() {
    if (!m_bLoadConfigFiles)
        return;
    CFlexFileFindHandle hFind;
    const char* pszFileName = g_pFlexFullFileSystem->FindFirst("cfg/gamestate_integration/gamestate_integration_*.cfg", &hFind);
    while (pszFileName && *pszFileName) {
        LoadConfigFile(pszFileName);
        pszFileName = g_pFlexFullFileSystem->FindNext(&hFind);
    }
    g_pFlexFullFileSystem->FindClose(&hFind);
    m_bLoadConfigFiles = false;
}

// client.dll:0x65f390 (160 B)
void ClientModeDACNormal::v002() {
    ClientModeShared::v002();
    g_GameIntegrationServices.LoadConfigFiles();
}
