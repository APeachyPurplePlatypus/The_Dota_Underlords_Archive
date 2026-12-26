// server.dll:0xc6ff0, client.dll:0x12e310 (94 B): the value of a KeyValues3 as a 64-bit integer, the integer sister of KV3_GetFloat (0xc71b0)
// src: imp:tier0.dll!V_atoi64; KeyValues3::GetString (server.dll:0xb5f740) with ""; the conversion is the one that the recorded member loaders
//      expand (kv3_transfer_load.h). guess: name
#include "source2/kv3_transfer_load.h"

int64_t KV3_GetInt64(const KeyValues3* pValue) {
    return KV3_GetNumber<int64_t>(pValue);
}
