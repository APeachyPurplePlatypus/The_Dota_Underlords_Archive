// src: str "C:\buildworker\dac_rel_win64\build\src\game\client\c_env_deferred_light.cpp" @ 0xe19c50 (in client.dll:0x5c9630)
//      disasm client.dll:0x02ed50 (109 B) - dynamic initializer for deferred light texture atlas singleton

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "source2/tier0_threadtools.h"

// src: guess - deferred light texture atlas manager in c_env_deferred_light.cpp (client.dll:0x02ed50, 0x5c9630)
class CDeferredLightTextureManager {
public:
    CDeferredLightTextureManager()
        : m_pTexture(nullptr)
        , m_bDirty(false)
        , m_bInitialized(false)
        , m_Mutex(nullptr) {}

    CUtlVectorFixedGrowable<void*, 32> m_Textures; // +0x000
    void* m_pTexture;                              // +0x118
    void* m_pReserved;                             // +0x120
    CUtlVector<uint8_t> m_AtlasData;               // +0x128 (Count at +0x128, Base at +0x130)
    bool m_bDirty;                                 // +0x140
    bool m_bInitialized;                           // +0x141
    alignas(8) CThreadMutex m_Mutex;               // +0x148 (Win64 CRITICAL_SECTION is 8-byte aligned)
};
static_assert(offsetof(CDeferredLightTextureManager, m_pTexture) == 0x118, "m_pTexture");
static_assert(offsetof(CDeferredLightTextureManager, m_AtlasData) == 0x128, "m_AtlasData");
static_assert(offsetof(CDeferredLightTextureManager, m_bDirty) == 0x140, "m_bDirty");
static_assert(offsetof(CDeferredLightTextureManager, m_Mutex) == 0x148, "m_Mutex");

static CDeferredLightTextureManager s_DeferredLightTextureManager;
