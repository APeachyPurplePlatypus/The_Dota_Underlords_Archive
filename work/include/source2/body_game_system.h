#pragma once
// src: RTTI (.?AVCBodyGameSystem@@);
//      disasm server.dll:0x3e6b30 (71 B) / 0x3e6b80 (71 B), client.dll:0x2a9840 / 0x2a9890.
// Source 2 CBodyGameSystem shared header.

#include <stdint.h>

#include "source2/entity_common.h" // CAutoGameSystem
#include "source2/reloaded_scene_node.h"
#include "source2/tier1/utlvector.h"

struct IBodyResourceManager {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual bool IsActive(); // slot 22 (+0xb0)
};

// src: guess - resource change records consumed by the secondary listener
// at client.dll:0x2a9f80 and server.dll:0x3e72a0. Offset zero is unconfirmed.
struct BodyResourceChange_t {
    const void* m_pContext;
    uint64_t m_nResourceId;
    uint64_t m_nResourceType;
    int m_nChange;
};
static_assert(sizeof(BodyResourceChange_t) == 0x20, "resource change stride");

class IToolsResourceListener { // RTTI name
public:
    virtual void OnResourceChanges(const BodyResourceChange_t* changes, int count) = 0;
};

struct IBodyServiceManager {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual void RegisterListener(IToolsResourceListener* pListener);   // slot 63 (+0x1f8)
    virtual void UnregisterListener(IToolsResourceListener* pListener); // slot 64 (+0x200)
};

extern IBodyResourceManager* g_pBodyResourceManager;
extern IBodyServiceManager* g_pBodyServiceManager;

// size 0x58 from the factory (server.dll:0x4106f0) and the deleting destructor (0x3e69c0)
// RTTI: the bases are IGameSystem (+0x00) and IToolsResourceListener (+0x10). The class implements every
// slot of the interface itself.
class CBodyGameSystem : public IGameSystem, public IToolsResourceListener {
public:
    ~CBodyGameSystem(); // server.dll:0x3e6a00, client.dll:0x2a9710

    void GameInit(const EventGameInit_t& msg) override;     // slot 3: server.dll:0x3e6b30
    void GameShutdown(const EventGameShutdown_t& msg) override; // slot 4: server.dll:0x3e6b80
    bool Init() override;
    void PostInit() override;
    void Shutdown() override;
    void GamePostInit(const EventGamePostInit_t& msg) override;
    void GamePreShutdown(const EventGamePreShutdown_t& msg) override;
    void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override;
    void ClientDisconnect(const EventClientDisconnect_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; void v19() override; void v20() override; void v21() override;
    void v22() override; void v23() override; void v24() override; void v25() override;
    void v26() override; void v27() override; void v28() override; void v29() override;
    void v30() override; void v31() override; void v32() override; void v33() override;
    const char* GetName() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override; void v37() override;

    void OnResourceChanges(const BodyResourceChange_t* changes, int count) override;
    void OnResourceChange(const void* context, uint64_t id, uint64_t type, int change);

    void* m_pUnk18;                                 // +0x18 not set by the constructor and not read by the code here
    CUtlVector<void*> m_Unk20;                      // +0x20 elements without a destructor. guess: element type
    CUtlVector<ReloadedSceneNode_t> m_ReloadedNodes; // +0x38 guess: name (server.dll:0x3e73fc)
    int32_t m_nUnk50;                               // +0x50 zero at first (server.dll:0x410762)
};
static_assert(sizeof(CBodyGameSystem) == 0x58, "CBodyGameSystem size");
