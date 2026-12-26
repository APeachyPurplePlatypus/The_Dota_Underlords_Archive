// src: str "CLoopModeGame::OnServerSimulate", "CLoopModeGame::OnServerPostSimulate", "CLoopModeGame::OnFrameBoundary" (server.dll:0x75fa70); str
//      "...\\public\\tier1\\eventdispatcher.h" lines 0x481 and 0x49a; the map type is named in the growth assert at server.dll:0xeed040.
#include "source2/tier1/eventdispatcher.h"
#include "include/utlrbtree_insert_body.h"

const CSchemaClassInfo* GetSchemaStaticBinding(void* pBindingStorage); // src: server.dll:0xbd9e10. guess: name

struct EventServerSimulate_t { static uint8_t s_SchemaBinding[]; };     // src: server.dll:0x1173520. guess: name of the static
struct EventServerPostSimulate_t { static uint8_t s_SchemaBinding[]; }; // src: server.dll:0x1173410
struct EventFrameBoundary_t { static uint8_t s_SchemaBinding[]; };      // src: server.dll:0x1174700

template <class Event>
inline const CSchemaClassInfo* CEventIDManager_Default::GetEventID() {
    return GetSchemaStaticBinding(Event::s_SchemaBinding);
}

enum EventMapRegistrationType_t : int32_t { EVENT_MAP_REGISTER = 0, EVENT_MAP_UNREGISTER }; // src: public hl2sdk (dota branch) iloopmode.h

// src: public hl2sdk (dota branch) iloopmode.h, up to the slot that is overridden here; RTTI .?AVCLoopModeGame@@: CLoopModeBase (: ILoopMode)
//      at +0x00 and ILoopModeGameSharedState at +0x10
class KeyValues;
class ILoopModePrerequisiteRegistry;
struct EngineLoopState_t;
class ILoopMode {
public:
    virtual bool LoopInit(KeyValues* pKeyValues, ILoopModePrerequisiteRegistry* pRegistry) = 0;
    virtual void LoopShutdown() = 0;
    virtual void OnLoopActivate(const EngineLoopState_t& state, CEventDispatcher<CEventIDManager_Default>* pEventDispatcher) = 0;
    virtual void OnLoopDeactivate(const EngineLoopState_t& state, CEventDispatcher<CEventIDManager_Default>* pEventDispatcher) = 0;
    virtual void RegisterEventMap(CEventDispatcher<CEventIDManager_Default>* pEventDispatcher, EventMapRegistrationType_t nRegistrationType) = 0;
};
class CLoopModeBase : public ILoopMode {
    void* m_pUnknown08;
};
class ILoopModeGameSharedState {
public:
    virtual void SharedState0() = 0;
};

class CLoopModeGame : public CLoopModeBase, public ILoopModeGameSharedState {
public:
    void RegisterEventMap(CEventDispatcher<CEventIDManager_Default>* pEventDispatcher, EventMapRegistrationType_t nRegistrationType) override;

    void OnServerSimulate(const EventServerSimulate_t& msg);         // server.dll:0x761ef0
    void OnServerPostSimulate(const EventServerPostSimulate_t& msg); // server.dll:0x761f00
    void OnFrameBoundary(const EventFrameBoundary_t& msg);           // server.dll:0x762020
};

// src: public SDK tier1/utlmap.h CUtlMap::Insert(const KeyType_t&); expanded at server.dll:0x76bf92
template <typename K, typename T, typename I, typename L>
I CUtlMap<K, T, I, L>::Insert(const KeyType_t& key) {
    Node_t node;
    node.key = key;
    return m_Tree.Insert(node);
}

// server.dll:0x75fa70 (433 B)
void CLoopModeGame::RegisterEventMap(CEventDispatcher<CEventIDManager_Default>* pEventDispatcher, EventMapRegistrationType_t nRegistrationType) {
    if (nRegistrationType == EVENT_MAP_REGISTER) {
        pEventDispatcher->RegisterEventListener(this, &CLoopModeGame::OnServerSimulate, "CLoopModeGame::OnServerSimulate");
        pEventDispatcher->RegisterEventListener(this, &CLoopModeGame::OnServerPostSimulate, "CLoopModeGame::OnServerPostSimulate");
        pEventDispatcher->RegisterEventListener(this, &CLoopModeGame::OnFrameBoundary, "CLoopModeGame::OnFrameBoundary");
    } else {
        pEventDispatcher->UnregisterEventListener(this, &CLoopModeGame::OnServerSimulate);
        pEventDispatcher->UnregisterEventListener(this, &CLoopModeGame::OnServerPostSimulate);
        pEventDispatcher->UnregisterEventListener(this, &CLoopModeGame::OnFrameBoundary);
    }
}
