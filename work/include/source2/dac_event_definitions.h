#pragma once
// src: the function-local static at server.dll:0x12c9120 (guard 0x12c9110), built in place by every user (0x31c446, 0x1cc4e2,
//      0x1a6f80, 0x1a93b3, 0x1d2031, 0x317c29) and destroyed by 0xc3a240 (map first, then the KV3 root); its loader 0x1a1940 reads
//      "scripts/events.json" (str "Can't load events.json file"), stores the active event id at +0x08 (0x1a1ba1) and searches the
//      map by a 16-bit id (0x1a1b27).
#include <stddef.h>
#include <stdint.h>

#include "dac_event_ids.h"
#include "tier1/utlmap.h"
#include "tier1/utlstring.h"

struct KeyValues3;
class CDACEventDefinition; // 0x430 bytes on the server (server.dll:0x1a1bad)

// guess: name of the class and its members
class CDACEventDefinitionManager {
public:
    CDACEventDefinitionManager() : m_pEventsKV(nullptr), m_mapDefinitions(CDefLess<EventID_t>()) {}
    ~CDACEventDefinitionManager();

    bool Load(bool bDevelopment, CUtlString* pError); // server.dll:0x1a1940

    CDACEventDefinition* FindDefinition(EventID_t unEventID) const {
        int i = m_mapDefinitions.FindKey(unEventID);
        return i != m_mapDefinitions.InvalidIndex() ? m_mapDefinitions[i] : nullptr;
    }

private:
    KeyValues3* m_pEventsKV;                                                                  // +0x00
    EventID_t m_unActiveEventID;                                                           // +0x08
    CUtlMap<EventID_t, CDACEventDefinition*, int, CDefLess<EventID_t>> m_mapDefinitions; // +0x10
};
static_assert(sizeof(CDACEventDefinitionManager) == 0x40, "CDACEventDefinitionManager size");

inline CDACEventDefinitionManager& DACEventDefinitionManager() {
    static CDACEventDefinitionManager s_manager;
    return s_manager;
}

// guess: name. The id is copied before the manager is built (client.dll:0x1093fd).
inline CDACEventDefinition* GetEventDefinition(EventID_t unEventID) {
    return DACEventDefinitionManager().FindDefinition(unEventID);
}
