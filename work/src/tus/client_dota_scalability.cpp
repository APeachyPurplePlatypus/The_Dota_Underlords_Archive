// CDota_Scalability: drops its materials when a new map is there and reads the map's fog file.
// src: RTTI .?AVCDota_Scalability@@ (vtable client.dll:0xe53010), slot 15 and the function it calls
#include "source2/entity_common.h"
#include "source2/filesystem.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/resource_strong_handle.h"
#include "source2/spawngroup_callback_g11.h"
#include "source2/tier1/keyvalues.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
extern "C" __declspec(dllimport) void _V_SetExtension(char* path, const char* extension, int pathBufferSize);

template <int N>
void FormatToBuffer(char* pDest, const char* pFormat, ...); // client.dll:0x2d26a0 (N = 260)

class CDota_Scalability : public CAutoGameSystem {
public:
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;

    void LoadMapFogSettings(); // guess: name

    bool m_bInitialized;                                      // +0x10 guess: name
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMaterial18; // +0x18 guess: name and resource type
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMaterial20; // +0x20 guess: name and resource type
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMaterial28; // +0x28 guess: name and resource type
    bool m_bMapLoaded;                                        // +0x30 guess: name; cleared by GameShutdown (client.dll:0x6e1f10)
};
static_assert(sizeof(CDota_Scalability) == 0x38, "CDota_Scalability size");

// client.dll:0x6e1f20 (456 B). The two keys are looked up and not used.
void CDota_Scalability::LoadMapFogSettings() {
    m_hMaterial20 = nullptr;
    m_hMaterial28 = nullptr;

    if (V_stricmp_fast(g_pEngineClient->GetLevelNameShort(), "<empty>") == 0)
        return;

    char szFileName[260];
    FormatToBuffer<260>(szFileName, "materials/%s", g_pEngineClient->GetLevelName());
    _V_SetExtension(szFileName, ".txt", sizeof(szFileName));

    KeyValues* pFog = new KeyValues("Fog");
    pFog->LoadFromFile(filesystem, szFileName);
    pFog->FindKey("FogVars");
    pFog->FindKey("Water");
    pFog->deleteThis();
}

// client.dll:0x6e1e60 (169 B)
void CDota_Scalability::PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) {
    if (msg.m_sSpawnGroupName.IsEmpty() || !msg.m_sLandmarkName.IsEmpty())
        return;
    m_hMaterial18 = nullptr;
    LoadMapFogSettings();
    m_bMapLoaded = true;
}
