#include "source2/server_entities.h"
#include "source2/gameeventmanager.h"
#include "source2/interfaces/ivengineserver2.h"

// src: schema - CLogicGameEvent derives from CLogicalEntity and has one event name.
class CLogicGameEvent : public CLogicalEntity {
public:
    void InputFireEvent(inputdata_t& inputdata);

    CUtlSymbolLarge m_iszEventName;
};
static_assert(offsetof(CLogicGameEvent, m_iszEventName) == 0x440, "event name");
static_assert(sizeof(CLogicGameEvent) == 0x448, "CLogicGameEvent");

// src: str - "InputFireEvent" in the datamap initializer at server.dll:0x072d60.
void CLogicGameEvent::InputFireEvent(inputdata_t& inputdata) {
    IGameEvent* event = g_pGameEventManager->CreateEvent(m_iszEventName.String());
    if (!event)
        return;

    if (m_spawnflags & 1) {
        CBaseEntity* activator = static_cast<CBaseEntity*>(inputdata.pActivator);
        if (activator && activator->IsPlayer()) {
            CEntityIndex index = activator->GetEntityIndex();
            int userId = engine->GetPlayerUserId(index.Get() - 1);
            event->SetInt("userid", userId);
        }
    }

    g_pGameEventManager->FireEvent(event);
}
