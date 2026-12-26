#pragma once
// src: RTTI (.?AVCColorCorrectionMaterialOverrideModifier@@ in server.dll, COL off=0x0);
//      str ("precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads entity_common.h read-only.
// Standalone Source 2 server CColorCorrectionMaterialOverrideModifier header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "entity_common.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* path);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

namespace ColorCorrMatModDetail {

class IMaterialPrecacheSink {
public:
    virtual void Mp00(); virtual void Mp01();
    virtual void PrecacheMaterial(const char* pszPath); // slot 2 (+0x10)
};

struct CColorCorrPrecacheContext {
    uint64_t m_nContextMeta00;               // +0x00
    uint64_t m_nContextMeta08;               // +0x08
    IMaterialPrecacheSink* m_pPrecacheSink;  // +0x10
};
static_assert(offsetof(CColorCorrPrecacheContext, m_pPrecacheSink) == 0x10, "m_pPrecacheSink");

class CColorCorrEntitySystemHost {
public:
    virtual ~CColorCorrEntitySystemHost();
    IMaterialPrecacheSink* m_pDefaultSink;   // +0x08
};
static_assert(offsetof(CColorCorrEntitySystemHost, m_pDefaultSink) == 0x08, "m_pDefaultSink");

extern CColorCorrEntitySystemHost* g_pColorCorrEntitySystem; // src: server.dll:0x12538a0

} // namespace ColorCorrMatModDetail

class CColorCorrectionMaterialOverrideModifier {
public:
    virtual ~CColorCorrectionMaterialOverrideModifier();

    void Precache(ColorCorrMatModDetail::CColorCorrPrecacheContext* pCtx); // server.dll:0x99a310 (101 B)

    uint64_t m_nModifierMeta08;      // +0x08
    const char* m_pszMaterialPath;   // +0x10
};
static_assert(offsetof(CColorCorrectionMaterialOverrideModifier, m_pszMaterialPath) == 0x10, "m_pszMaterialPath");
