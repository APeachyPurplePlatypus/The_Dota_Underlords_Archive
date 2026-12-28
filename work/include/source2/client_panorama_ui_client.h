#pragma once
// src: RTTI (.?AVCPanoramaUIClient@@ in client.dll:0x07bd70, 0x07bdb0, 0x07bdf0)
//      str "PanoramaUIClient001" @ 0xd01338; imp:tier0.dll!_V_strncmp
// Canonical Source 2 CPanoramaUIClient header (standalone, 0 overlap with frozen headers).

#include "panorama/iuiengine.h"
#include "tier1/utlstring.h"
#include <stddef.h>
#include <stdint.h>

extern "C" __declspec(dllimport) void Warning(const char* format, ...);
extern bool LoadPanoramaConfig(); // src: str "panorama/panorama_config.txt" in client.dll:0x07c140

extern "C" __declspec(dllimport) int _V_strncmp(const char* s1, const char* s2, int count);
extern void DisconnectSchemaModule();                             // src: client.dll:0xc22bb0
extern void ConVar_Unregister();                                  // src: client.dll:0xbf9e60
extern void DisconnectTier1Libraries(void* pCtx, int32_t nCount); // src: client.dll:0xc22c00
extern void DisconnectTier0Libraries();                           // src: client.dll:0xc063b0
extern void* g_pPanoramaCVar;                                     // src: client.dll:0x111bb48

// src: str "PanoramaUIEngine setup failed" at client.dll:0xd013a0
class IPanoramaUIEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual bool Setup() = 0;
    virtual void Release() = 0;
    virtual panorama::IUIEngine* GetUIEngine() = 0;
};

extern IPanoramaUIEngine* g_pPanoramaUIEngine; // src: client.dll:0x111bcd8

namespace panorama {
    void SetUIEngine(IUIEngine* engine); // src: guess - installs the engine at client.dll:0xaf4470

    class IUISettings {
    public:
        virtual const char* GetName() const = 0;
    };
}

// src: RTTI CPanoramaUISettings, slot 0 at client.dll:0x07bce0
class CPanoramaUISettings : public panorama::IUISettings {
public:
    const char* GetName() const override;
    CUtlString m_name;
};

class CPanoramaUIClient {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void OnDisconnectSubsystems(); // slot 12 (+0x60)

    int32_t m_nTier1Count;      // +0x08
    uint32_t m_nPad0C;          // +0x0c
    void* m_pTier1Context;      // +0x10
    uint64_t m_nReserved18;     // +0x18
    int32_t m_nSchemaRefCount;  // +0x20

    panorama::IUIEngine* Setup(const char* name, PlatWindow_t window);
    void Disconnect();                                  // src: client.dll:0x07bd70
    void* QueryInterface(const char* pszInterfaceName); // src: client.dll:0x07bdb0
    void Shutdown();                                    // src: client.dll:0x07bdf0
};
static_assert(offsetof(CPanoramaUIClient, m_nTier1Count) == 0x08, "m_nTier1Count");
static_assert(offsetof(CPanoramaUIClient, m_pTier1Context) == 0x10, "m_pTier1Context");
static_assert(offsetof(CPanoramaUIClient, m_nSchemaRefCount) == 0x20, "m_nSchemaRefCount");
