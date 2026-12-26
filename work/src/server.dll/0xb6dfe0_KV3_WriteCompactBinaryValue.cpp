// src: guess - serializes a KeyValues3 value using compact binary v2 encoding
//      (server.dll:0xb6dfe0, 212 B; calls KV3_SelectCompactBinaryType 0xb6cd50, 0xb6cf10, tail-jumps 0xb6d910).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include "source2/tier1/kv3.h"

struct CKV3BinaryWriter;
int KV3_SelectCompactBinaryType(int eType, const KeyValues3* pKV);                        // src: server.dll:0xb6cd50
void KV3_WriteCompactBinaryHeader(CKV3BinaryWriter* pWriter, const KeyValues3* pKV, int eType); // src: server.dll:0xb6cf10
void KV3_WriteCompactBinaryPayload(CKV3BinaryWriter* pWriter, const KeyValues3* pKV, int eType); // src: server.dll:0xb6d910

static inline int KV3_TypeToCompactBaseType(uint8_t eType) {
    switch (eType) {
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    case 8: return 8;
    case 9: return 9;
    default: return 1;
    }
}

void KV3_WriteCompactBinaryValue(CKV3BinaryWriter* pWriter, const KeyValues3* pKV) {
    int eBaseType = KV3_TypeToCompactBaseType(pKV->GetType());
    int eCompactType = KV3_SelectCompactBinaryType(eBaseType, pKV);
    KV3_WriteCompactBinaryHeader(pWriter, pKV, eCompactType);
    KV3_WriteCompactBinaryPayload(pWriter, pKV, eCompactType);
}
