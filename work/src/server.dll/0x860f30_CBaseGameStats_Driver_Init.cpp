// src: RTTI (.?AVCBaseGameStats_Driver@@, .?AVCRegistry@@ in server.dll);
//      str ("_gamestats.dat", "GameStatsUpload_", "-gamestatsloggingtofile", "-gamestatslogging", "Steam");
//      public Source SDK game/shared/gamestats.cpp CBaseGameStats_Driver::Init
// Recipe: game/engine area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_gamestats.h"
#include "source2/server_base_gamestats_driver.h"
#include "source2/interfaces/iapplication.h"
#include "source2/tier0_commandline.h"
#include "source2/tier0_memalloc.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
extern "C" __declspec(dllimport) char* _V_strncat(char* pDest, const char* pSrc, size_t destBufferSize, int max_chars_to_copy);
extern "C" __declspec(dllimport) void V_strlower_fast(char* start);

// src: public Source SDK tier1/iregistry.h + RTTI (.?AVCRegistry@@, server.dll vtable 0xfacc28)
class IRegistry {
public:
    virtual ~IRegistry() {}
    virtual bool DirectInit(const char* subkeyBase) = 0;                                             // slot 1 (+0x08)
    virtual void Shutdown() = 0;                                                                     // slot 2 (+0x10)
    virtual int ReadInt(const char* pKey, int defaultValue = 0) = 0;                                 // slot 4 (+0x20)
    virtual int ReadInt(const char* pKeyBase, const char* pKey, int defaultValue = 0) = 0;           // slot 3 (+0x18)
    virtual void WriteInt(const char* pKey, int value) = 0;                                          // slot 6 (+0x30)
    virtual void WriteInt(const char* pKeyBase, const char* pKey, int value) = 0;                    // slot 5 (+0x28)
    virtual const char* ReadString(const char* pKey, const char* defaultValue = nullptr) = 0;        // slot 8 (+0x40)
    virtual const char* ReadString(const char* pKeyBase, const char* pKey, const char* defaultValue = nullptr) = 0; // slot 7 (+0x38)
    virtual void WriteString(const char* pKey, const char* value) = 0;                               // slot 10 (+0x50)
    virtual void WriteString(const char* pKeyBase, const char* pKey, const char* value) = 0;         // slot 9 (+0x48)
    virtual bool Init(const char* platformName) = 0;                                                 // slot 11 (+0x58)
};

class CRegistry : public IRegistry {
public:
    static void* operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }
    static void operator delete(void* pMem) { g_pMemAlloc->Free(pMem); }

    CRegistry() {
        m_bValid = false;
        m_hKey = nullptr;
    }

    ~CRegistry() override;
    bool DirectInit(const char* subkeyBase) override;
    void Shutdown() override;
    int ReadInt(const char* pKey, int defaultValue = 0) override;
    int ReadInt(const char* pKeyBase, const char* pKey, int defaultValue = 0) override;
    void WriteInt(const char* pKey, int value) override;
    void WriteInt(const char* pKeyBase, const char* pKey, int value) override;
    const char* ReadString(const char* pKey, const char* defaultValue = nullptr) override;
    const char* ReadString(const char* pKeyBase, const char* pKey, const char* defaultValue = nullptr) override;
    void WriteString(const char* pKey, const char* value) override;
    void WriteString(const char* pKeyBase, const char* pKey, const char* value) override;
    bool Init(const char* platformName) override;

    bool m_bValid; // +0x08
    void* m_hKey;  // +0x10
};
static_assert(sizeof(CRegistry) == 0x18, "CRegistry size");

static inline IRegistry* InstanceRegistry(const char* subDirectoryUnderValve) {
    IRegistry* instance = new CRegistry();
    instance->Init(subDirectoryUnderValve);
    return instance;
}

static inline void ReleaseInstancedRegistry(IRegistry* reg) {
    if (reg) {
        reg->Shutdown();
        delete reg;
    }
}

static char s_szPseudoUniqueID[20];       // src: server.dll:0x12b6098
static char g_szStatsUploadFileName[256]; // src: server.dll:0x12b60b0
static char g_szStatsSaveFileName[256];   // src: server.dll:0x12b61b0
CBaseGameStats* gamestats = nullptr;      // src: server.dll:0x11a4588 (defined in gamestats.cpp)

bool CBaseGameStats_Driver::Init() {
    const char* pGameDir = g_pApplication->GetAppName();
    char gamedir[256];
    _V_strncpy(gamedir, pGameDir, sizeof(gamedir));
    V_strlower_fast(gamedir);

    gamestats = gamestats->OnInit(gamestats, gamedir);

    _V_strncpy(g_szStatsSaveFileName, gamedir, sizeof(g_szStatsSaveFileName));
    _V_strncat(g_szStatsSaveFileName, "_gamestats.dat", sizeof(g_szStatsSaveFileName), -1);

    _V_strncpy(g_szStatsUploadFileName, "GameStatsUpload_", sizeof(g_szStatsUploadFileName));
    _V_strncat(g_szStatsUploadFileName, gamedir, sizeof(g_szStatsUploadFileName), -1);

    gamestats->SetLoggingToFile(CommandLine()->FindParm("-gamestatsloggingtofile") ? true : false);
    gamestats->SetLogging(CommandLine()->FindParm("-gamestatslogging") ? true : false);

    if (g_pStatsSteamCheck) {
        m_bEnabled = g_pStatsSteamCheck->IsGameStatsLoggingEnabled();
        if (m_bEnabled) {
            g_pStatsSteamCheck->GetPseudoUniqueId(s_szPseudoUniqueID, sizeof(s_szPseudoUniqueID));
        }
    }

    ResetData();

    if (g_bStatsUploadEnabled && gamestats->HaveValidData()) {
        const char* pKeyName = gamestats->GetStatUploadRegistryKeyName();
        IRegistry* pReg = InstanceRegistry("Steam");
        int nLastUpload = pReg->ReadInt(pKeyName, 0);
        ReleaseInstancedRegistry(pReg);
        m_tLastUpload = nLastUpload;

        gamestats->LoadFromFile();
    }

    if (s_szPseudoUniqueID[0] != '\0') {
        gamestats->Event_Init();

        if (gamestats->UseOldFormat()) {
            if (gamestats->AutoSave_OnInit())
                gamestats->SaveToFileNOW();

            if (gamestats->AutoUpload_OnInit())
                gamestats->UploadStatsFileNOW();
        }
    } else {
        m_bEnabled = false;
    }

    return true;
}
