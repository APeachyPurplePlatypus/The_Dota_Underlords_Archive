// src: RTTI (.?AVCBaseGameStats@@ in server.dll, vtable 0xf2b138 slot 42);
//      RTTI (.?AVCRegistry@@ in server.dll, vtable 0xfacc28);
//      str ("MOD", "Steam", "");
//      imp:tier0.dll!Plat_FloatTime, imp:tier0.dll!g_pMemAlloc;
//      public Source SDK game/shared/gamestats.cpp CBaseGameStats::UploadStatsFileNOW
//      + public/iregistry.h + public/registry.cpp (InstanceRegistry / ReleaseInstancedRegistry).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/filesystem.h"
#include "source2/server_gamestats.h"

extern "C" __declspec(dllimport) double Plat_FloatTime(); // src: imp:tier0.dll!Plat_FloatTime

// src: public Source SDK public/iregistry.h
class IRegistry {
public:
    virtual ~IRegistry() {}
    virtual bool Init(const char* platformName) = 0;
    virtual void Shutdown() = 0;
    virtual int ReadInt(const char* key, int defaultValue = 0) = 0;
    virtual int ReadInt(const char* pKeyBase, const char* pKey, int defaultValue = 0) = 0;
    virtual void WriteInt(const char* key, int value) = 0;
    virtual void WriteInt(const char* pKeyBase, const char* pKey, int value) = 0;
    virtual const char* ReadString(const char* key, const char* defaultValue = 0) = 0;
    virtual const char* ReadString(const char* pKeyBase, const char* pKey, const char* defaultValue = 0) = 0;
    virtual void WriteString(const char* key, const char* value) = 0;
    virtual void WriteString(const char* pKeyBase, const char* pKey, const char* value) = 0;
    virtual bool DirectInit(const char* subkey) = 0;
};

// src: public Source SDK public/registry.cpp (RTTI .?AVCRegistry@@, server.dll vtable 0xfacc28)
class CRegistry : public IRegistry {
public:
    CRegistry() : m_bValid(false), m_hKey(nullptr) {}
    ~CRegistry() override;

    bool Init(const char* platformName) override;
    void Shutdown() override;
    int ReadInt(const char* key, int defaultValue = 0) override;
    int ReadInt(const char* pKeyBase, const char* pKey, int defaultValue = 0) override;
    void WriteInt(const char* key, int value) override;
    void WriteInt(const char* pKeyBase, const char* pKey, int value) override;
    const char* ReadString(const char* key, const char* defaultValue = 0) override;
    const char* ReadString(const char* pKeyBase, const char* pKey, const char* defaultValue = 0) override;
    void WriteString(const char* key, const char* value) override;
    void WriteString(const char* pKeyBase, const char* pKey, const char* value) override;
    bool DirectInit(const char* subkey) override;

private:
    bool m_bValid; // +0x08
    void* m_hKey;  // +0x10 (HKEY)
};
static_assert(sizeof(CRegistry) == 0x18, "CRegistry size");

static IRegistry* InstanceRegistry(const char* subkey) {
    CRegistry* instance = new CRegistry();
    instance->DirectInit(subkey);
    return instance;
}

static void ReleaseInstancedRegistry(IRegistry* reg) {
    reg->Shutdown();
    delete reg;
}

// server.dll:0x860900 (552 B, chained 0x860900..0x860b28)
bool CBaseGameStats::UploadStatsFileNOW() {
    if (!g_bStatsUploadEnabled ||
        !gamestats->HaveValidData() ||
        !ShouldTrackStandardStats() ||
        !gamestats->UseOldFormat()) {
        return false;
    }

    if (!filesystem->FileExists(gamestats->GetStatSaveFileName(), "MOD")) {
        return false;
    }

    int curtime = (int)Plat_FloatTime();
    g_tStatsLastUpload = curtime;

    const char* pszKey = GetStatUploadRegistryKeyName();
    IRegistry* reg = InstanceRegistry("Steam");
    reg->WriteInt(pszKey, curtime);
    ReleaseInstancedRegistry(reg);

    CUtlBuffer buf;
    filesystem->ReadFile(GetStatSaveFileName(), "MOD", buf);
    unsigned int uBlobSize = buf.TellPut();
    if (uBlobSize == 0) {
        return false;
    }

    if (g_pStatsSteamCheck) {
        return g_pStatsSteamCheck->UploadGameStats("", 1, uBlobSize, buf.Base());
    }
    return false;
}
