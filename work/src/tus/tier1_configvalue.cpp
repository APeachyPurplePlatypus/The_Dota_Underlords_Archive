// src: str `C:\buildworker\dac_rel_win64\build\src\tier1\configvalue.cpp`,
//      `CGlobalConfigValueRegistry::HookUpConfigValue`, `ConfigurationSystem_001` (host.dll:0x2e2e18 -> 0x3a7d10),
//      RTTI `?AVIConfigurationSystem@@` / `CTier1AppSystem<IConfigurationSystem>` / vtable 0x5bf58 in vstdlib.dll
//      (host.dll:0x2a36f0, server.dll:0xbf7f90, client.dll:0xc061f0, 419 B x3)
// Reconstructed Source 2 Translation Unit: tier1/configvalue.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/utlmemory.h"

// src: RTTI `CTier1AppSystem<IConfigurationSystem>` / `CBaseAppSystem<IConfigurationSystem>` in vstdlib.dll
class IAppSystem {
public:
    virtual bool Connect(void* pFactory) = 0;       // slot 0  (+0x00)
    virtual void Disconnect() = 0;                  // slot 1  (+0x08)
    virtual void* QueryInterface(const char* pName) = 0; // slot 2 (+0x10)
    virtual int Init() = 0;                         // slot 3  (+0x18)
    virtual void Shutdown() = 0;                    // slot 4  (+0x20)
    virtual void PreShutdown() = 0;                 // slot 5  (+0x28)
    virtual const void* GetDependencies() = 0;      // slot 6  (+0x30)
    virtual int GetTier() = 0;                      // slot 7  (+0x38)
    virtual void Reconnect(void* pFactory, const char* pInterfaceName) = 0; // slot 8 (+0x40)
    virtual bool IsSingleton() = 0;                 // slot 9  (+0x48)
    virtual int GetBuildType() = 0;                 // slot 10 (+0x50)
};

// src: RTTI `?AVIConfigurationSystem@@`, CConfigurationSystem vtable vstdlib.dll:0x5bf58 (slots 11..53)
class IConfigurationSystem : public IAppSystem {
public:
    virtual bool ReadConfiguration(const char* pszFilename) = 0;                  // slot 11 (+0x58)
    virtual bool WriteConfiguration(const char* pszFilename) = 0;                 // slot 12 (+0x60)
    virtual void* FindConfigValue(const char* pszName) = 0;                       // slot 13 (+0x68)
    virtual void* GetConfigValue(int hHandle) = 0;                                // slot 14 (+0x70)
    virtual bool SetConfigValue(const char* pszName, const void* pValue) = 0;     // slot 15 (+0x78)
    virtual bool SetConfigValueByHandle(int hHandle, const void* pValue) = 0;     // slot 16 (+0x80)
    virtual bool SetConfigValueFromString(const char* pszName, const char* pszVal) = 0; // slot 17 (+0x88)
    virtual void QueueSetConfigValue(const char* pszName, const void* pValue) = 0;// slot 18 (+0x90)
    virtual void QueueSetConfigValueFromString(const char* pszName, const char* pszVal) = 0; // slot 19 (+0x98)
    virtual void ResetConfigValue(const char* pszName) = 0;                       // slot 20 (+0xa0)
    virtual void ResetConfigValueByHandle(int hHandle) = 0;                       // slot 21 (+0xa8)
    virtual void ResetAllConfigValues() = 0;                                      // slot 22 (+0xb0)
    virtual void ApplyQueuedChanges() = 0;                                        // slot 23 (+0xb8)
    virtual bool GetConfigBool(int hHandle) = 0;                                  // slot 24 (+0xc0)
    virtual int GetConfigInt(int hHandle) = 0;                                    // slot 25 (+0xc8)
    virtual float GetConfigFloat(int hHandle) = 0;                                // slot 26 (+0xd0)
    virtual const char* GetConfigString(int hHandle) = 0;                         // slot 27 (+0xd8)
    virtual void GetConfigVector(int hHandle, float* pOut) = 0;                   // slot 28 (+0xe0)
    virtual uint32_t GetConfigColor(int hHandle) = 0;                             // slot 29 (+0xe8)
    virtual int GetConfigType(int hHandle) = 0;                                   // slot 30 (+0xf0)
    virtual int GetConfigFlags(int hHandle) = 0;                                  // slot 31 (+0xf8)
    virtual const char* GetConfigName(int hHandle) = 0;                           // slot 32 (+0x100)
    virtual const char* GetConfigDefault(int hHandle) = 0;                        // slot 33 (+0x108)
    virtual bool IsConfigPerUser(int hHandle) = 0;                                // slot 34 (+0x110)
    virtual bool IsConfigModified(int hHandle) = 0;                               // slot 35 (+0x118)
    virtual bool HasConfigValue(const char* pszName) = 0;                         // slot 36 (+0x120)
    virtual void ClearConfigValue(int hHandle) = 0;                               // slot 37 (+0x128)
    virtual void* GetPerUserConfigValue(int hHandle, int nSlot) = 0;              // slot 38 (+0x130)
    virtual void FormatConfigValue(int hHandle, char* pBuf, int nBufSize) = 0;    // slot 39 (+0x138)
    virtual int GetConfigValueCount() = 0;                                        // slot 40 (+0x140)
    virtual int GetConfigValueHandleAtIndex(int nIndex) = 0;                      // slot 41 (+0x148)
    virtual void LoadConfigSchema() = 0;                                          // slot 42 (+0x150, str `configschema.vcfg`)
    virtual void LoadDefaultConfigSchema() = 0;                                   // slot 43 (+0x158)
    virtual void LockChangeQueue() = 0;                                           // slot 44 (+0x160)
    virtual void UnlockChangeQueue() = 0;                                         // slot 45 (+0x168)
    virtual void AddRegistrationListener(void* pListener) = 0;                    // slot 46 (+0x170)
    virtual void RemoveRegistrationListener(void* pListener) = 0;                 // slot 47 (+0x178)
    virtual void SaveUserConfiguration(int nSlot) = 0;                            // slot 48 (+0x180)
    virtual void LoadUserConfiguration(int nSlot) = 0;                            // slot 49 (+0x188)
    virtual void SaveGlobalConfiguration() = 0;                                   // slot 50 (+0x190)
    virtual bool SetConfigValueTyped(int hHandle, int nType, const void* pValue) = 0; // slot 51 (+0x198)
    virtual void* RegisterConfigValue(const char* pszName, int nType, int nFlags, const char* pszDefault) = 0; // slot 52 (+0x1a0)
};

extern IConfigurationSystem* g_pConfigSystem; // src: host.dll:0x3a7d10 (`ConfigurationSystem_001`)

struct ConfigValueEntry_t {
    const char* m_pszName;
    int m_nType;
    int m_nFlags;
    char m_szDefault[64];
    void** m_ppHandle;
};

struct ConfigValueBlock_t {
    int m_nCount;
    ConfigValueEntry_t m_Entries[100];
    ConfigValueBlock_t* m_pNext;
};

class CGlobalConfigValueRegistry {
public:
    static bool s_bHookedUp;
    static ConfigValueBlock_t* s_pBlocks;

    static void HookUpConfigValue(const char* pszName, int nType, int nFlags, const char* pszDefault, void** ppHandle) {
        void* pVal = g_pConfigSystem->RegisterConfigValue(pszName, nType, nFlags, pszDefault);
        *ppHandle = pVal;
        if (!pVal) {
            UTL_ERROR(
                "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\configvalue.cpp",
                40,
                "CGlobalConfigValueRegistry::HookUpConfigValue",
                "RegisterConfigValue: Unknown error constructing config value \"%s\"!\n",
                pszName);
        }
    }

    static void HookUpConfigValues();
};

bool CGlobalConfigValueRegistry::s_bHookedUp = false;
ConfigValueBlock_t* CGlobalConfigValueRegistry::s_pBlocks = nullptr;

void CGlobalConfigValueRegistry::HookUpConfigValues() { // src: host.dll:0x2a36f0 (419B x3)
    if (!s_bHookedUp && g_pConfigSystem) {
        s_bHookedUp = true;
        ConfigValueBlock_t* pBlock = s_pBlocks;
        while (pBlock) {
            for (int i = 0; i < pBlock->m_nCount; ++i) {
                ConfigValueEntry_t& entry = pBlock->m_Entries[i];
                HookUpConfigValue(entry.m_pszName, entry.m_nType, entry.m_nFlags, entry.m_szDefault, entry.m_ppHandle);
            }
            ConfigValueBlock_t* pNext = pBlock->m_pNext;
            delete pBlock;
            pBlock = pNext;
        }
    }
    g_pConfigSystem->LoadConfigSchema();
}
