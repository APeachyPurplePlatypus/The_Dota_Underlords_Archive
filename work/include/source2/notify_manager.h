#pragma once

#include "gameentitysystem.h"
#include "gamesystem_factory.h"

// src: public Source SDK notify.h: what ReportEvent passes with an event
enum notify_system_event_t : int {
    NOTIFY_EVENT_TELEPORT = 0,
    NOTIFY_EVENT_DESTROY,
};

struct notify_teleport_params_t; // notify_teleport_params.h

struct notify_destroy_params_t {};

struct notify_system_event_params_t {
    union {
        const notify_teleport_params_t* pTeleport;
        const notify_destroy_params_t* pDestroy;
    };
    explicit notify_system_event_params_t(const notify_teleport_params_t* pInTeleport) { pTeleport = pInTeleport; }
    explicit notify_system_event_params_t(const notify_destroy_params_t* pInDestroy) { pDestroy = pInDestroy; }
};

// src: RTTI - server.dll:0xe34c48, five INotify entries at CNotifyManager +0x10.
class INotify {
public:
    // src: guess - listener and target pairs in server.dll:0x3f4d10..0x3f5240.
    virtual void AddListener(CEntityInstance* listener, CEntityInstance* target) = 0;
    virtual void RemoveListener(CEntityInstance* listener, CEntityInstance* target) = 0;
    virtual void NotifyEntityDestroyed(CEntityInstance* entity, void* data) = 0;
    virtual void ReportEvent(CEntityInstance* entity, int event, void* data) = 0;
    virtual void ClearEntity(CEntityInstance* entity) = 0;

    // src: public Source SDK notify.h; expanded in server.dll:0x7d9ab0
    void ReportDestroyEvent(CEntityInstance* entity) {
        notify_destroy_params_t destroy;
        notify_system_event_params_t params(&destroy);
        ReportEvent(entity, NOTIFY_EVENT_DESTROY, &params);
    }
};

// src: RTTI - server.dll:0xe34b00, 0xe34c48 and 0xe34ad8.
// The INotify methods see the vector at +0x18 relative to their secondary base.
class CNotifyManager : public CAutoGameSystem, public INotify, public IEntityListener {
public:
    ~CNotifyManager() override;
    void SetGameSystemGlobal(IGameSystem* system) override;

    void AddListener(CEntityInstance* listener, CEntityInstance* target) override;
    void RemoveListener(CEntityInstance* listener, CEntityInstance* target) override;
    void NotifyEntityDestroyed(CEntityInstance* entity, void* data) override;
    void ReportEvent(CEntityInstance* entity, int event, void* data) override;
    void ClearEntity(CEntityInstance* entity) override;

    void OnEntityCreated(CEntityInstance* entity) override;
    void OnEntitySpawned(CEntityInstance* entity) override;
    void OnEntityDeleted(CEntityInstance* entity) override;
    void OnEntityParentChanged(CEntityInstance* entity, CEntityInstance* parent) override;

    struct ListenerEntry {
        CEntityInstance* listener;
        CEntityInstance* target;
    };
    void* m_pActiveDispatch; // src: guess - dispatch state before the listener vector
    CUtlVector<ListenerEntry> m_Listeners;
};
static_assert(offsetof(CNotifyManager, m_Listeners) == 0x28, "listener vector offset");
static_assert(sizeof(CNotifyManager) == 0x40, "manager size");

// src: RTTI - server.dll:0x4102f0 returns the primary IGameSystem pointer.
// INotify is the published interface, at a different address.
template <>
class CGameSystemReallocatingFactory<CNotifyManager, INotify> {
public:
    virtual bool Init();
    virtual void PostInit();
    virtual void Shutdown();
    virtual IGameSystem* CreateGameSystem();
    virtual void DestroyGameSystem(IGameSystem* system);
};
