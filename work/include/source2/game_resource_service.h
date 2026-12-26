#pragma once
// src: str "GameResourceServiceServerV001" / "GameResourceServiceClientV001" (interface name table server.dll:0xc734d0).
// IGameResourceService for the server and the client (moved here from entity_spawner.h, slots 31 and 34 named).

#include <stddef.h>
#include <stdint.h>

#include "source2/game_vector_element_types.h" // matrix3x4a_t

class CEntitySystem;
class CEntityResourceManifestLock;
class CGameResourceManifestLock;
class IEntityPrecacheConfiguration;
struct EntitySpawnInfo_t;

struct GameResourceManifest_t;                         // guess: name. Opaque to the game modules
typedef GameResourceManifest_t* HGameResourceManifest; // guess: name (the public SDK handle spelling)

// src: str "GameResourceServiceServerV001" / "GameResourceServiceClientV001". The connect table entry server.dll:0x1118da8
//      is { &g_pGameResourceService, server service, client service }; server.dll:0xb3f365 copies the one that applies.
class IGameResourceService {
public:
    virtual void VSlot0() = 0; virtual void VSlot1() = 0; virtual void VSlot2() = 0; virtual void VSlot3() = 0;
    virtual void VSlot4() = 0; virtual void VSlot5() = 0; virtual void VSlot6() = 0; virtual void VSlot7() = 0;
    virtual void VSlot8() = 0; virtual void VSlot9() = 0; virtual void VSlot10() = 0; virtual void VSlot11() = 0;
    virtual void VSlot12() = 0; virtual void VSlot13() = 0; virtual void VSlot14() = 0; virtual void VSlot15() = 0;
    virtual void VSlot16() = 0; virtual void VSlot17() = 0; virtual void VSlot18() = 0; virtual void VSlot19() = 0;
    virtual void VSlot20() = 0; virtual void VSlot21() = 0; virtual void VSlot22() = 0; virtual void VSlot23() = 0;
    virtual void VSlot24() = 0; virtual void VSlot25() = 0; virtual void VSlot26() = 0; virtual void VSlot27() = 0;
    virtual void VSlot28() = 0; virtual void VSlot29() = 0; virtual void VSlot30() = 0;
    // slot 31 (+0xf8). guess: name. Every caller passes a manifest it owns and then forgets it (CDACClientSimulation::
    // Shutdown client.dll:0x66be70; CSkeletonInstance client.dll:0x769e50, server.dll:0x787310).
    virtual void FreeGameResourceManifest(HGameResourceManifest hManifest) = 0;
    virtual void VSlot32() = 0; virtual void VSlot33() = 0;
    // slot 34 (+0x110). guess: name. Called with the entity system when it is installed (client.dll:0x70772e) and with
    // null when it goes away (client.dll:0x71c848, server.dll:0x76a078).
    virtual void SetEntitySystem(CEntitySystem* pEntitySystem) = 0;
    // slot 35 (+0x118). guess: the public SDK IGameResourceService member with this parameter list.
    virtual void PrecacheEntitiesAndConfirmResourcesAreLoaded(int32_t hSpawnGroup, int nCount, const EntitySpawnInfo_t* pEntities, const void* pWorldOffset) = 0;
    virtual void VSlot36() = 0; virtual void VSlot37() = 0; virtual void VSlot38() = 0; virtual void VSlot39() = 0;
    virtual void VSlot40() = 0; virtual void VSlot41() = 0;
    // slot 42 (+0x150). guess: name. Called with true after the lock's leading members are filled (client.dll:0x6694ae,
    // client.dll:0x6f2f89) and with false by the lock's destructor (client.dll:0x665fe7).
    virtual IEntityPrecacheConfiguration* LockGameResourceManifest(bool bLock, CGameResourceManifestLock* pLock) = 0;
};
extern IGameResourceService* g_pGameResourceService; // src: server.dll:0x1253d98, client.dll:0x111b618

// src: IEntityResourceManifestBuilder is an RTTI base of CEntitySystem (entity_common.h, slots 0..9).
class IEntityResourceManifestBuilder {
public:
    virtual void VSlot0() = 0; virtual void VSlot1() = 0; virtual void VSlot2() = 0; virtual void VSlot3() = 0;
    virtual void VSlot4() = 0; virtual void VSlot5() = 0; virtual void VSlot6() = 0; virtual void VSlot7() = 0;
    virtual void VSlot8() = 0;
    // slot 9 (+0x48). guess: name. CEntitySystem's body (client.dll:0xa57580) swaps the current manifest, spawn group and
    // world offset of the entity system with the ones saved in the lock.
    virtual void LockResourceManifest(bool bLock, CEntityResourceManifestLock* pLock) = 0;
};

// guess: names (the public Source 2 SDK lock class of the entity system). Members: client.dll:0xa57580.
class CEntityResourceManifestLock {
public:
    CEntityResourceManifestLock() : m_bIsLocked(false) {}
    ~CEntityResourceManifestLock() { Unlock(); }

    bool IsLocked() const { return m_bIsLocked; }
    void Unlock() {
        if (m_bIsLocked) {
            m_pManifestBuilder->LockResourceManifest(false, this);
            m_bIsLocked = false;
        }
    }

    IEntityResourceManifestBuilder* m_pManifestBuilder; // +0x00
    IEntityPrecacheConfiguration* m_pPrecacheConfiguration; // +0x08 guess: not read by the entity system
    matrix3x4a_t m_mWorldOffset;                        // +0x10
    int32_t m_hSpawnGroup;                              // +0x40
    void* m_pReserved48;                                // +0x48 guess: not read by the entity system
    void* m_pManifest;                                  // +0x50 IEntityResourceManifest*
    bool m_bIsLocked;                                   // +0x58
};
static_assert(offsetof(CEntityResourceManifestLock, m_mWorldOffset) == 0x10, "CEntityResourceManifestLock::m_mWorldOffset");
static_assert(offsetof(CEntityResourceManifestLock, m_bIsLocked) == 0x58, "CEntityResourceManifestLock::m_bIsLocked");
static_assert(sizeof(CEntityResourceManifestLock) == 0x60, "CEntityResourceManifestLock size");

// guess: names. The game resource service's own lock around the entity system's. Members: client.dll:0x669470..0x6694ae.
class CGameResourceManifestLock {
public:
    ~CGameResourceManifestLock() {
        if (m_EntityLock.IsLocked()) {
            m_pService->LockGameResourceManifest(false, this);
        }
    }

    IGameResourceService* m_pService;         // +0x00
    HGameResourceManifest m_hManifest;        // +0x08
    int32_t m_hSpawnGroup;                    // +0x10
    matrix3x4a_t m_mWorldOffset;              // +0x20
    IEntityPrecacheConfiguration* m_pPrecacheConfiguration; // +0x50 guess: always null in the game modules
    CEntityResourceManifestLock m_EntityLock; // +0x60
};
static_assert(offsetof(CGameResourceManifestLock, m_mWorldOffset) == 0x20, "CGameResourceManifestLock::m_mWorldOffset");
static_assert(offsetof(CGameResourceManifestLock, m_EntityLock) == 0x60, "CGameResourceManifestLock::m_EntityLock");
static_assert(sizeof(CGameResourceManifestLock) == 0xc0, "CGameResourceManifestLock size");
