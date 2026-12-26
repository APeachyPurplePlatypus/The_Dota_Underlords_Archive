#pragma once
// The sound event guid that an entity input carries: the guid and its stack hash in one 64-bit value. A script number names
// the guid alone. src: server.dll:0x94cc85..0x94ccaa, 0x95ca64..0x95ca86.
// guess: name; the 16-bit cut of the number is the shipped one (movzx edx, ax at server.dll:0x94cc91 and 0x95ca70).
#include "source2/server_lerpdata.h" // SndOpEventGuid_t
#include "source2/variant.h"

inline uint64_t InputValueSoundEventGuid(const CVariant& value) {
    if (value.m_type == FIELD_FLOAT64)
        return static_cast<uint16_t>(value.m_dValue);
    return value.m_u64;
}
inline void SetSoundEventGuid(SndOpEventGuid_t& guid, int32_t nGuid, int32_t hStackHash) {
    guid.m_nGuid = nGuid;
    guid.m_hStackHash = hStackHash;
}
inline void SetSoundEventGuid(SndOpEventGuid_t& guid, uint64_t nValue) {
    SetSoundEventGuid(guid, static_cast<int32_t>(nValue), static_cast<int32_t>(nValue >> 32));
}
