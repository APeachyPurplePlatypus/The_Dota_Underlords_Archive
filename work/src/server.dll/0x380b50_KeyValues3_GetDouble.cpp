// src: public Source 2 SDK tier1/keyvalues3.h (KeyValues3::GetDouble);
//      callers server.dll:0xb5d854, 0xb6cd50, 0xb6d910.
// Reconstructed KeyValues3::GetDouble (server.dll:0x380b50, 155 B).

#include "source2/tier1/kv3.h"

double KeyValues3::GetDouble() const {
    uint8_t nType = GetType();
    if (nType == 2) {
        return static_cast<double>(m_bValue);
    }
    if (nType == 3) {
        return static_cast<double>(m_nInt64);
    }
    if (nType == 4) {
        return static_cast<double>(m_nValue);
    }
    if (nType == 5) {
        return m_flDouble;
    }
    if (nType == 6) {
        return V_atofloat64(GetString(""));
    }
    return 0.0;
}
