// src: RTTI CDAC_Ability_Wisp_Relocate
#include <cstdint>

__declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszName, uint32_t nFlags, bool bRegister);

extern bool g_bStringTokenRegistration;

void     CDAC_Ability_BaseInit(void* pThis);
uint32_t MurmurHash2(const char* pszKey, uint32_t nSeed);

struct CUtlStringToken
{
    uint32_t    m_nHashCode;
    const char* m_pszDebugName;
};

void* FindSpecialValue(void* pKV, const CUtlStringToken* pToken, int32_t* pDefault);
void  AssignHealthPct(void* pDst, void* pSrc);
void  AssignTimeAway(void* pDst, void* pSrc);

class CDAC_Ability_Wisp_Relocate
{
public:
    void Init();
};

typedef void* (*SpecialKVFn)(void*);

void CDAC_Ability_Wisp_Relocate::Init()
{
    CDAC_Ability_BaseInit(this);

    if (void* pKV = reinterpret_cast<SpecialKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this))
    {
        const char* pszName = "relocate_health_pct";
        uint32_t nHash = MurmurHash2(pszName, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(nHash, pszName, 0, true);

        int32_t nDefault = -1;
        CUtlStringToken token;
        token.m_nHashCode = nHash;
        token.m_pszDebugName = pszName;
        if (void* pVal = FindSpecialValue(pKV, &token, &nDefault))
            AssignHealthPct(reinterpret_cast<char*>(this) + 0x538, pVal);
    }

    if (void* pKV = reinterpret_cast<SpecialKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this))
    {
        const char* pszName = "relocate_time_away";
        uint32_t nHash = MurmurHash2(pszName, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(nHash, pszName, 0, true);

        int32_t nDefault = -1;
        CUtlStringToken token;
        token.m_nHashCode = nHash;
        token.m_pszDebugName = pszName;
        if (void* pVal = FindSpecialValue(pKV, &token, &nDefault))
            AssignTimeAway(reinterpret_cast<char*>(this) + 0x550, pVal);
    }
}
