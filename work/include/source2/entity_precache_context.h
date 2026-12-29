#pragma once
// src: public Source 2 SDK entity2/entitysystem.h IEntityResourceManifest & CEntityPrecacheContext;
//      used by CEntitySystem::BuildResourceManifestForClass (server.dll:0xb20cb0 / client.dll:0xa4ed90).

#include <stdint.h>

class CEntityKeyValues;
class IEntityPrecacheConfiguration;
struct EntitySpawnInfo_t;

class IEntityResourceManifest {
public:
    virtual void AddResource(const char* pszResourceName) = 0;                          // slot 0 (+0x00)
    virtual void PrecacheResource(const char* pszPath, void* pCallback) = 0;            // slot 1 (+0x08)
    virtual void AddParticleSystem(const char* pszName) = 0;                            // slot 2 (+0x10)
    virtual void AddResourceBlock(int nCount, const char* const* ppResources) = 0;      // slot 3 (+0x18) guess: name
    virtual void AddResourceManifest(const char* pszManifest) = 0;                      // slot 4 (+0x20) guess: name
    virtual bool IsSkippingPrecache() = 0;                                              // slot 5 (+0x28)
    virtual void* GetManifestContext() = 0;                                             // slot 6 (+0x30) guess: name
    virtual uint32_t GetManifestFlags() = 0;                                            // slot 7 (+0x38) guess: name
    virtual EntitySpawnInfo_t SetCurrentSpawnInfo(const EntitySpawnInfo_t& info) = 0;   // slot 8 (+0x40) guess: name
};

class CEntityPrecacheContext {
public:
    CEntityPrecacheContext() : m_bPrecacheDependencies(false) {}

    const CEntityKeyValues* m_pKeyValues;           // +0x00
    IEntityPrecacheConfiguration* m_pConfiguration; // +0x08
    IEntityResourceManifest* m_pManifest;           // +0x10
    bool m_bPrecacheDependencies;                   // +0x18
};
