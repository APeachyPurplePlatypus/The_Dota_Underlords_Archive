#pragma once
// src: RTTI (.?AVCGCClientSystem@@ in client.dll & server.dll;
//      client.dll:0x936820..0x936a90, 0x8f26a0_CDACInventoryManager.cpp)
// Canonical Source 2 CGCClientSystem header.

#include <stddef.h>
#include <stdint.h>

class CPlayerInventory;
template <class T, size_t MAX_SIZE> class CUtlVectorFixedGrowable;

namespace GCSDK {
struct CSOID;                     // gcsdk_shared_object_cache.h
class CGCClientSharedObjectCache; // gcsdk_shared_object_cache.h
class ISharedObjectListener;      // gcsdk_shared_object_listener.h
class CProtoBufMsgBase;           // gcsdk_protobufmsg.h
}

class IMobileEventListener {
public:
    virtual void v00();
};

struct GCFrameTime_t {
    float m_flFrameTime;
};

// Embedded CGCClient / SOCache manager at CGCClientSystem+0x30
struct CGCClientCore {
    bool BInit(uint32_t nAppID, void* pSteamClient, int32_t hUser, int32_t hPipe); // src: client.dll:0xa8c170
    void SetGCSecret(const char* pszSecret);                                       // src: server.dll:0xb4bf80 guess: name
    void SetSimulateGCDown(bool bSim);                                             // src: client.dll:0xa94b70
    void Uninit();                                                                 // src: client.dll:0xa94cd0
    void AddListener(CPlayerInventory* pInventory);                                // src: client.dll:0xa8bd30
    void RemoveListener(CPlayerInventory* pInventory);                             // src: client.dll:0xa938d0
    // guess: name; reconnects when the version in use is another one
    void SetClientVersion(uint32_t unVersion, bool bForce);                        // src: server.dll:0xb4c2a0
    // src: guess - client.dll:0xa8e880 collects caches for one owner type
    void GetSOCachesByType(uint32_t ownerType, CUtlVectorFixedGrowable<GCSDK::CGCClientSharedObjectCache*, 1>& caches);
    bool AddSOCacheListener(GCSDK::ISharedObjectListener* pListener);              // src: server.dll:0xb43bc0
    GCSDK::CGCClientSharedObjectCache* FindSOCache(GCSDK::CSOID owner);            // src: server.dll:0xb46680
    bool BSendMessage(GCSDK::CProtoBufMsgBase& msg);                               // src: client.dll:0xa8c4c0, server.dll:0xb44350
};

class CGCClientSystemBase {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual void DispatchFrameUpdate(const GCFrameTime_t& dt); // slot 29 (+0xe8)
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40();
    virtual void SetupGCClient();    // slot 41 (+0x148)
    virtual void PreInitGCClient();  // slot 42 (+0x150)
    virtual void PostInitGCClient(); // slot 43 (+0x158)

    void* m_pSystemMeta; // +0x08
};
static_assert(sizeof(CGCClientSystemBase) == 0x10, "CGCClientSystemBase size");

class CGCClientSystem : public CGCClientSystemBase, public IMobileEventListener {
public:
    uint8_t m_OpaqueMobileFlag[0x10]; // +0x18..+0x28 // RULE-EXCEPTION: filler-member, opaque CGCClientSystem flags before m_bGCInitialized (+0x28)
    bool m_bGCInitialized;            // +0x28
    uint8_t m_OpaqueAlign29[0x07];    // +0x29..+0x30 // RULE-EXCEPTION: filler-member, opaque alignment gap before m_GCClient (+0x30)
    CGCClientCore m_GCClient;         // +0x30

    void SetupGCClient() override; // slot 41: server.dll:0x9dc8f0 (the client form is InitGC below, client.dll:0x9369a0)

    bool Init();
    void PostInit();
    void Shutdown();
    void ConnectGC(); // server.dll:0x9dc750 guess: name; starts the client, or again when the run mode changed
    void InitGC();
    void FrameUpdate(const GCFrameTime_t& dt);
};
static_assert(offsetof(CGCClientSystem, m_bGCInitialized) == 0x28, "m_bGCInitialized offset");
static_assert(offsetof(CGCClientSystem, m_GCClient) == 0x30, "m_GCClient offset");

extern CGCClientSystem* g_pGCClientSystem; // src: client.dll:0x118fd00, server.dll:0x12bdac8
