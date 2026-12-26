// src: RTTI CDAC_Ability_Luna_MoonGlaive
#include <cstdint>

struct StringTokenWithText
{
    uint32_t    m_nHashCode;
    const char* m_pszString;
};

struct KeyValues;

struct CSpecialValue
{
    void* m_pData;
    void* m_pExtra;
    void* m_pOwner;
};

__declspec(dllimport) uint32_t RegisterStringToken(uint32_t nHash, const char* pszString, int nFlags, bool bPermanent);

uint32_t MurmurHash2LowerCase(const char* pszString, uint32_t nSeed);
KeyValues* FindKeyValue(KeyValues* pParent, StringTokenWithText* pToken, int* pnIndex);
void ReadSpecialValue(CSpecialValue* pDest, KeyValues* pSrc);

extern bool g_bStringTokensEnabled;

class CDAC_Ability
{
public:
    virtual void OnPrecache();
};

static inline uint32_t MakeToken(const char* pszString)
{
    uint32_t nHash = MurmurHash2LowerCase(pszString, 0x31415926);
    if (g_bStringTokensEnabled)
        RegisterStringToken(nHash, pszString, 0, true);
    return nHash;
}

class CDAC_Ability_Luna_MoonGlaive : public CDAC_Ability
{
public:
    void OnPrecache() override;
};

#define LOAD_SPECIAL(NAME, OFFSET)                                                              \
    {                                                                                           \
        void** vtbl = *reinterpret_cast<void***>(this);                                         \
        KeyValues* pKV = reinterpret_cast<KeyValues* (*)(void*)>(vtbl[0x830 / 8])(this);        \
        if (pKV)                                                                                \
        {                                                                                       \
            uint32_t nHash = MakeToken(NAME);                                                   \
            StringTokenWithText token;                                                          \
            int nIndex = -1;                                                                    \
            token.m_nHashCode = nHash;                                                          \
            token.m_pszString = NAME;                                                           \
            KeyValues* pValue = FindKeyValue(pKV, &token, &nIndex);                             \
            if (pValue)                                                                         \
                ReadSpecialValue(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + (OFFSET)), pValue); \
        }                                                                                       \
    }

void CDAC_Ability_Luna_MoonGlaive::OnPrecache()
{
    CDAC_Ability::OnPrecache();

    LOAD_SPECIAL("range", 0x558)
    LOAD_SPECIAL("bounces", 0x570)
    LOAD_SPECIAL("damage_reduction_percent", 0x588)
}
