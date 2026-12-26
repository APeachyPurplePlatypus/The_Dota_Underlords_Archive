#pragma once
// src: disasm server.dll:0xa71490 / 0x870d30 (Precache with particle + model resource helpers);
//      PrecacheModelResource body is server.dll:0x3ac580 (see work/include/source2/shared_engine_helpers_g13.h,
//      which names the manifest interface IModelResourcePrecacher and omits the particle slot).
// Local view of the entity precache context: manifest interface with the slots Precache uses.
#include <stdint.h>

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pPath);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class IEntityResourceManifest {
public:
    virtual void Slot0();
    virtual void PrecacheResource(const char* pszPath, void* pCallback); // slot 1 (+0x08)
    virtual void AddParticleSystem(const char* pszName);                 // slot 2 (+0x10)
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsSkippingPrecache();                                   // slot 5 (+0x28)
};

struct CEntityPrecacheContext {
    void* m_pUnk00; // +0x00
    void* m_pUnk08; // +0x08
    IEntityResourceManifest* m_pManifest; // +0x10
};

struct CEntitySystemManifestHolder {
    void* m_pReserved00;
    IEntityResourceManifest* m_pDefaultManifest; // +0x08
};
extern CEntitySystemManifestHolder* g_pEntitySystemManifest; // src: server.dll:0x12538a0

void PrecacheModelResource(const char* pszModelName, IEntityResourceManifest* pPrecacher); // src: server.dll:0x3ac580
