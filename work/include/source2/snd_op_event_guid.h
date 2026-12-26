#pragma once
// Moved here unchanged from server_lerpdata.h, which includes this file.
#include <stdint.h>

// guess: type name (public Source 2 name of the 8-byte sound event guid: integer guid + stack hash). Its holders give
// it the empty value {0, -1}: CSoundEventParameter stores it after a later member (server.dll:0x95cf40), which a default in this
// type does not give.
struct SndOpEventGuid_t {
    SndOpEventGuid_t() = default;
    SndOpEventGuid_t(int32_t nGuid, int32_t hStackHash) : m_nGuid(nGuid), m_hStackHash(hStackHash) {}

    int32_t m_nGuid;      // +0x00
    int32_t m_hStackHash; // +0x04
};
static_assert(sizeof(SndOpEventGuid_t) == 0x08, "SndOpEventGuid_t size");
