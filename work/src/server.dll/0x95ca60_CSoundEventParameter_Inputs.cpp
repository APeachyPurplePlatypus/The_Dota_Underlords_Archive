// src: str "CSoundEventParameter" input table ("InputSetEventGuid", "InputSetFloatValue"; server.dll:0x0835b0).
#include "source2/server_sound_event_parameter.h"
#include "source2/entity_io.h"
#include "source2/server_sound_event_guid_input.h"
#include "source2/sound_event_field_value.h"

// src: server.dll:0x7b2740 (hashes the name and sends the value to every client); guess: name. The first argument is the
//      entity: rcx still holds it at every call, and the body does not read it.
void EntitySetSoundEventField(CBaseEntity* pEntity, SndOpEventGuid_t guid, const char* pszName, const SoundEventFieldValue_t& value, int nIndex);

// guess: name
inline void CSoundEventParameter::SendFloatValue() {
    if (m_nGUID.m_nGuid == 0)
        return;
    float flValue = m_flFloatValue;
    SoundEventFieldValue_t value(flValue);
    EntitySetSoundEventField(this, m_nGUID, m_iszParamName.String(), value, 0);
}

// server.dll:0x95ca60 (173 B)
void CSoundEventParameter::InputSetEventGuid(inputdata_t& inputdata) {
    SetSoundEventGuid(m_nGUID, InputValueSoundEventGuid(inputdata.value));
    SendFloatValue();
}

// server.dll:0x95cb10 (161 B)
void CSoundEventParameter::InputSetFloatValue(inputdata_t& inputdata) {
    m_flFloatValue = InputValueFloat(inputdata.value);
    SendFloatValue();
}
