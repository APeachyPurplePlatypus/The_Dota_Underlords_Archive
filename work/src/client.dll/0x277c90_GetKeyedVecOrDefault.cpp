// src: guess - key-indexed Vector table lookup with fallback (client.dll:0x277c90, 90 B)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

struct Vec3_LookupView {
    float x;
    float y;
    float z;
};

class CKeyedVecTable_View {
public:
    uint8_t m_Opaque000[0x700];    // +0x000..+0x700 // RULE-EXCEPTION: filler-member, opaque prefix before m_Keys
    int m_Keys[16];                 // +0x700
    uint8_t m_Opaque740[0xf3c];    // +0x740..+0x167c // RULE-EXCEPTION: filler-member, opaque storage before m_Values
    Vec3_LookupView m_Values[16];   // +0x167c

    Vec3_LookupView GetValueOrDefault(int nKey, const Vec3_LookupView& vecDefault) const;
};
static_assert(offsetof(CKeyedVecTable_View, m_Keys) == 0x700, "m_Keys offset");
static_assert(offsetof(CKeyedVecTable_View, m_Values) == 0x167c, "m_Values offset");

Vec3_LookupView CKeyedVecTable_View::GetValueOrDefault(int nKey, const Vec3_LookupView& vecDefault) const {
    int nFound = -1;
    for (int i = 0; i < 16; ++i) {
        if (nKey == m_Keys[i]) {
            nFound = i;
            break;
        }
    }
    const Vec3_LookupView* pOut = &vecDefault;
    if (nFound != -1) {
        pOut = &m_Values[nFound];
    }
    return *pOut;
}
