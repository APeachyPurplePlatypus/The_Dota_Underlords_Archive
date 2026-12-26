// src: client.dll:0x2c7320 (91 B), global g_pSoundOpSystem (client.dll:0x111bd40)
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>
#include <string>

class ISoundOpSystemExt {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24();
    virtual void SetSoundEventOperatorParam(uint32_t nGuid, uint32_t nHash, void* pValue, uint16_t nType) = 0; // slot 25 (+0xc8)
    virtual void SetSoundEventOperatorString(uint32_t nGuid, const char* pszValue, int nLen) = 0;              // slot 26 (+0xd0)
};

extern ISoundOpSystemExt* g_pSoundOpSystem;

struct SoundEventParamEntry_t {
    uint8_t m_Header[0x18];      // +0x00..+0x18 // RULE-EXCEPTION: filler-member, opaque param entry header
    const std::string* m_pValue; // +0x18
    uint32_t m_nGuid;            // +0x20
};
static_assert(offsetof(SoundEventParamEntry_t, m_pValue) == 0x18, "m_pValue offset");
static_assert(offsetof(SoundEventParamEntry_t, m_nGuid) == 0x20, "m_nGuid offset");

// src: guess - send a sound event string param to ISoundOpSystem if guid is non-zero (client.dll:0x2c7320)
bool SendSoundEventStringParam(void* pSelf, const SoundEventParamEntry_t* pEntry) {
    const std::string* pStr = pEntry->m_pValue;
    const char* pszVal = pStr->c_str();
    uint32_t nGuid = pEntry->m_nGuid;
    if (nGuid != 0) {
        int nLen = static_cast<int>(pStr->size());
        if (nLen > 0) {
            g_pSoundOpSystem->SetSoundEventOperatorString(nGuid, pszVal, nLen);
        } else {
            g_pSoundOpSystem->SetSoundEventOperatorParam(nGuid, 0xFFFFFFFFu, nullptr, 0);
        }
    }
    return true;
}
