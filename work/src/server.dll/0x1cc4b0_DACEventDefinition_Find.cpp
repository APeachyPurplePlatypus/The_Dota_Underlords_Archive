// src: the event definition of the stored event id; callers server.dll:0x1c5dc1, 0x1c6009 read lists of the returned definition.
#include "source2/dac_event_definitions.h"

// guess: name; the class also has a list of players at +0x3a8 (server.dll:0x1c5d87), not declared here
class CDACEventMatchState {
public:
    CDACEventDefinition* GetEventDefinition() const;

private:
    uint64_t m_aReserved00[51];
    EventID_t m_unEventID; // +0x198
};

// server.dll:0x1cc4b0 (283 B)
CDACEventDefinition* CDACEventMatchState::GetEventDefinition() const {
    return DACEventDefinitionManager().FindDefinition(m_unEventID);
}
