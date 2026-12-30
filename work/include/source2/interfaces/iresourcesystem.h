#pragma once
// src: build 552 libresourcesystem.dylib CResourceSystem (89 slots, RTTI verified) ("ResourceSystem013").
//      __PRETTY_FUNCTION__ & string anchors verified in libresourcesystem.dylib:
//        slot 11 (+0x58): "InstallResourceTypeManager" / "___error_resource__"
//        slot 22 (+0xb0): "%s.%s" / "vrgrp" (CreateResourceManifestGroup)
//        slot 23 (+0xb8): "%s.%s" / "vrnmd" (CreateNamedResourceManifest)
//        slot 28 (+0xe0): "RESOURCE_MANIFEST_HANDLE_INVALID" (DestroyResourceManifest)
//        slot 29 (+0xe8): "Blocking Manifest Load" (BlockingLoadResourceManifest)
//        slot 32 (+0x100): virtual ResourceHandle_t CResourceSystem::FindOrRegisterResourceByName(const CResourceName&, bool)
//        slot 59 (+0x1d8): lookup in m_Resources (+0x15f0) -> slot 74 (+0x250) returning 0..3 resource state
//        slot 71 (+0x238): "CResourceSystem::BlockingFinishAllCurrentlyLoadingManifests is blocking"
//        slot 74 (+0x250): GetResourceBindingState(const ResourceBinding_t*) -> 0..3

#include <stdint.h>
#include "iapp_system.h"
#include "../resource_strong_handle.h"

class CResourceName;
struct ResourceBinding_t;
typedef void* HResourceManifest;

// The id of a resource as an object: slot 40 returns it through memory. guess: name
struct ResourceIdValue_t {
    ResourceIdValue_t(ResourceId_t nId) : m_nId(nId) {}
    ResourceId_t m_nId;
};

// src: client.dll:0x850187..0x8501cf (56-byte request passed to IResourceSystem slot 24 +0xc0); guess: struct & field names
struct ResourceManifestLoadRequest_t {
    int m_nResourceCount;            // +0x00
    const char* const* m_pResources; // +0x08
    int m_nLoadFlags;                // +0x10
    int m_nLoadMode;                 // +0x14
    const char* m_pszDebugName;      // +0x18
    int m_nPriority;                 // +0x20
    void* m_pCallback;               // +0x28 guess: completion callback pointer
    int m_nCallbackFlags;            // +0x30 guess: callback flags (zeroed with m_nGroupId)
    int m_nGroupId;                  // +0x34 guess: group id
};

// src: server.dll:0xb2f0a8..0xb2f2a0 / client.dll:0xa5c9b8..0xa5cbb0 (returned by IResourceSystem slot 68 +0x220);
//      guess: class and virtual method names.
class IResourceEventTracker {
public:
    virtual void InitTracker() = 0;                                                                   // slot 0 (+0x00)
    virtual void ShutdownTracker() = 0;                                                               // slot 1 (+0x08)
    virtual void RegisterEntity(uint32_t hEntity, const char* pszName, const char* pszClassName) = 0; // slot 2 (+0x10)
    virtual void RecordEntityEvent(uint32_t hEntity, int nEventType, int nEventPhase) = 0;            // slot 3 (+0x18)
    virtual void FlushTracker() = 0;                                                                  // slot 4 (+0x20)
    virtual bool IsTrackingEnabled() = 0;                                                             // slot 5 (+0x28)
};

class IResourceSystem : public IAppSystem {
public:
    virtual void InstallResourceTypeManager(void* pMgr, uint64_t nType, const char* pszExt, void* pDesc) = 0; // slot 11 (+0x58)
    virtual void ResSlot12() = 0;
    virtual void ResSlot13() = 0;
    virtual void ResSlot14() = 0;
    virtual void ResSlot15() = 0;
    virtual void ResSlot16() = 0;
    virtual void ResSlot17() = 0;
    virtual void ResSlot18() = 0;
    virtual void ResSlot19() = 0;
    virtual void ResSlot20() = 0;
    virtual void ResSlot21() = 0;
    virtual HResourceManifest CreateResourceManifestGroup(const char* pszName, void* pDesc, int nFlags, const char* pszDebug) = 0; // slot 22 (+0xb0) // src: guess - "vrgrp"
    // slot 23 (+0xb8) src: guess - "vrnmd"; arguments: client.dll:0x83dbbd, 0x2b6da0, 0x64dae0 (flags 1), server.dll:0x3f67d0, 0x75ff80, all with -1 last
    virtual HResourceManifest CreateNamedResourceManifest(const char* pszName, int nFlags, const char* pszDebug, int nUnknown = -1) = 0;
    virtual HResourceManifest CreateResourceManifestFromList(const ResourceManifestLoadRequest_t& req) = 0;   // slot 24 (+0xc0) // src: client.dll:0x8501cf guess: name
    virtual void ResSlot25() = 0;
    virtual void ResSlot26() = 0;
    virtual void DestroyResourceManifest(HResourceManifest hManifest) = 0;                                    // slot 27 (+0xd8) // src: client.dll:0x850a94, client.dll:0x84fee6, host.dll:0x1e4630
    virtual void ResSlot28() = 0;                                                                             // slot 28 (+0xe0)
    virtual void BlockingLoadResourceManifest(HResourceManifest hManifest) = 0;                               // slot 29 (+0xe8) // src: guess - "Blocking Manifest Load"
    virtual void ResSlot30() = 0;
    virtual void ResSlot31() = 0;
    virtual ResourceHandle_t FindOrRegisterResourceByName(const CResourceName& name, bool bLoad) = 0;         // slot 32 (+0x100)
    virtual void* GetResourceDataByHandle(ResourceHandle_t hResource, void* pOut) = 0;                        // slot 33 (+0x108) // src: guess - utltshash lookup on +0x15f0
    virtual void ResSlot34() = 0;
    virtual void ResSlot35() = 0;
    virtual void ResSlot36() = 0;
    virtual void ResSlot37() = 0;
    virtual void ResSlot38() = 0;
    virtual void ResSlot39() = 0;
    virtual ResourceIdValue_t GetResourceId(ResourceHandle_t hResource) = 0;                                  // slot 40 (+0x140) guess: name; the key of the light texture table, client.dll:0x5c92be
    virtual void ResSlot41() = 0;
    virtual const char* GetResourceName(ResourceHandle_t hResource, char* pszBuffer, int nBufferSize) = 0;    // slot 42 (+0x150) // src: guess - client.dll:0x8aa8b5, 0xbc9876
    virtual void ResSlot43() = 0;
    virtual ResourceType_t GetResourceType(ResourceHandle_t hResource) = 0;                                   // slot 44 (+0x160) // src: guess - client.dll:0x260f20 compares it with 'vmdl'
    virtual ResourceHandle_t GetErrorResource(uint64_t nType) = 0;                                            // slot 45 (+0x168) // src: guess - client.dll:0x86e1bf ('vmdl' when an entity has no model)
    virtual void ResSlot46() = 0;
    virtual void ResSlot47() = 0;
    virtual void ResSlot48() = 0;
    virtual void ResSlot49() = 0;
    virtual ResourceHandle_t LoadResourceByName(const CResourceName& name, const void* pUnk) = 0;             // slot 50 (+0x190) // src: guess - client.dll:0x6e8590, called when the resource is not known yet; its null is set up apart from the bool of slot 32
    virtual void ResSlot51() = 0;
    virtual void ResSlot52() = 0;
    virtual void ResSlot53() = 0;
    virtual void ResSlot54() = 0;
    virtual void ResSlot55() = 0;
    virtual void ResSlot56() = 0;
    virtual void ResSlot57() = 0;
    virtual int GetResourceSystemMode() = 0;                                                                  // slot 58 (+0x1d0) // src: guess - called by slot 50, compared == 3
    virtual int GetResourceState(const CResourceName& name) = 0;                                              // slot 59 (+0x1d8) // src: guess - lookup +0x15f0 -> slot 74 (0..3 state); every caller passes the address of a CResourceName (client.dll:0x6e8579, 0x8b6b30)
    virtual void ResSlot60() = 0;
    virtual void ResSlot61() = 0;
    virtual void ResSlot62() = 0;
    virtual void ResSlot63() = 0;
    virtual void ResSlot64() = 0;
    virtual void ResSlot65() = 0;
    virtual void ResSlot66() = 0;
    virtual void ResSlot67() = 0;
    virtual IResourceEventTracker* GetResourceEventTracker() = 0;                                             // slot 68 (+0x220) // src: guess - server.dll:0xb2f0a8 / client.dll:0xa5c9b8
    virtual void ResSlot69() = 0;
    virtual void ResSlot70() = 0;
    virtual void BlockingFinishAllCurrentlyLoadingManifests() = 0;                                            // slot 71 (+0x238)
    virtual void ResSlot72() = 0;
    virtual void ResSlot73() = 0;
    virtual int GetResourceBindingState(const ResourceBinding_t* pBinding) = 0;                               // slot 74 (+0x250) // src: guess - returns 0/1/2/3 from flags+0x10/data+0x18

    // src: client.dll:0x850187..0x8501d5; guess: inline convenience overload building ResourceManifestLoadRequest_t
    HResourceManifest CreateResourceManifestFromList(int nCount, const char* const* ppResources, const char* pszDebugName, int nLoadMode = 1, int nPriority = -1, int nLoadFlags = 0) {
        ResourceManifestLoadRequest_t req;
        req.m_nResourceCount = nCount;
        req.m_pResources = ppResources;
        req.m_pszDebugName = pszDebugName;
        req.m_pCallback = nullptr;
        req.m_nCallbackFlags = 0;
        req.m_nGroupId = 0;
        req.m_nLoadMode = nLoadMode;
        req.m_nPriority = nPriority;
        req.m_nLoadFlags = nLoadFlags;
        return CreateResourceManifestFromList(req);
    }
};

extern IResourceSystem* g_pResourceSystem; // src: client.dll:0x111bc60, server.dll:0x1254360, host.dll:0x03a7da0
