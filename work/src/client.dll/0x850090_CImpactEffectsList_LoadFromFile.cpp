// src: RTTI (.?AVCImpactEffectsList@@ in client.dll:0x850090, 481 B);
//      str ("Parse error on %s: %s\n" @ 0xe4d4e0, "SurfacePropDataTable" @ 0xe89258);
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log, tier0.dll!g_pMemAlloc);
//      callees (0xbe4a90 CKV3FileContext ctor, 0xbe5030 CSurfacePropDataTableBase::Load,
//               0xbe4dc0 CKV3FileContext::CollectResourceList, 0xaa86e0 CKeyValues3Context::~CKeyValues3Context,
//               0xaf4d00 CUtlString::FreeMemoryBlock).
#include "source2/client_impact_effects_manager.h"
#include "source2/tier1/kv3_context.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(int nChannelID, LoggingSeverity_t eSeverity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log

extern int32_t g_nClientLogChannel; // src: client.dll:0x115ac8c

// src: server_surface_properties.h / surface_properties_load.cpp (slot 6 +0x30 GetSurfaceCount; guess: slots 0..5 names)
class ISurfacePropsRegistry {
public:
    virtual ~ISurfacePropsRegistry();
    virtual void* FindSurfaceByToken();
    virtual int32_t GetBaseSurfaceCount();
    virtual const void* GetSurfaceEntryByIndex();
    virtual const void* GetSurfaceDataByIndex();
    virtual const char* GetSurfaceNameByIndex();
    virtual int32_t GetSurfaceCount(); // slot 6 (+0x30)
};

// src: work/src/tus/surface_properties_load.cpp (CKV3FileContext, 0x640 B; ctor client.dll:0xbe4a90)
class CKV3FileContext {
public:
    explicit CKV3FileContext(const char* pszPath); // src: client.dll:0xbe4a90
    void CollectResourceList(CUtlVector<const char*>& outResources); // src: client.dll:0xbe4dc0 guess: name

    CUtlString m_strError;        // +0x00
    CKeyValues3Context m_Context; // +0x08
    bool m_bLoaded;               // +0x638
};
static_assert(sizeof(CKV3FileContext) == 0x640, "CKV3FileContext size");

bool SurfacePropsLoadFromKV3(CSurfacePropDataTableBase* pTable, CKV3FileContext* pFile, ISurfacePropsRegistry* pRegistry); // src: client.dll:0xbe5030

// client.dll:0x850090 (481 B)
void CImpactEffectsList::LoadFromFile(ISurfacePropsRegistry* pRegistry) {
    if (m_hManifest) {
        g_pResourceSystem->DestroyResourceManifest(m_hManifest);
        m_hManifest = nullptr;
    }

    CKV3FileContext file(m_FileName.Get());
    if (!SurfacePropsLoadFromKV3(this, &file, pRegistry)) {
        if (LoggingSystem_IsChannelEnabled(g_nClientLogChannel, static_cast<LoggingSeverity_t>(2))) {
            LoggingSystem_Log(
                g_nClientLogChannel,
                static_cast<LoggingSeverity_t>(2),
                "Parse error on %s: %s\n",
                m_FileName.Get(),
                file.m_strError.Get());
        }
    } else {
        CUtlVector<const char*> vecResources;
        file.CollectResourceList(vecResources);
        if (vecResources.Count() != 0) {
            m_hManifest = g_pResourceSystem->CreateResourceManifestFromList(
                vecResources.Count(),
                vecResources.Base(),
                "SurfacePropDataTable");
        }
    }

    m_nSurfaceCount = pRegistry->GetSurfaceCount();
}
