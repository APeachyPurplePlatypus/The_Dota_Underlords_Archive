// src: guess - looks up a 3-float vector entry by key in a 16-slot table (client.dll:0x277c90, 90 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stdint.h>

struct Vec3f {
    float x;
    float y;
    float z;
};

struct VecLookupTable_277c90 {
    uint8_t m_Opaque00[0x700]; // RULE-EXCEPTION: filler-member, opaque prefix before m_Keys (+0x700)
    int32_t m_Keys[16];        // +0x700
    uint8_t m_Opaque740[0xf3c]; // RULE-EXCEPTION: filler-member, opaque gap before m_Values (+0x167c)
    Vec3f m_Values[16];        // +0x167c (0x59f * 4 = 0x167c)

    Vec3f FindVecByKey_277c90(int32_t nKey, const Vec3f& fallback) const;
};

// src: guess - finds vector by integer key in 16-slot array (client.dll:0x277c90, 90 B)
Vec3f VecLookupTable_277c90::FindVecByKey_277c90(int32_t nKey, const Vec3f& fallback) const {
    const Vec3f* pResult = &fallback;
    int nFound = -1;
    for (int i = 0; i < 16; ++i) {
        if (nKey == m_Keys[i]) {
            nFound = i;
            break;
        }
    }
    if (nFound != -1) {
        pResult = &m_Values[nFound];
    }
    return *pResult;
}
