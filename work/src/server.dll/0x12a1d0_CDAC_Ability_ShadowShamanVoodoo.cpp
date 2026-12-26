// src: RTTI CDAC_Ability_ShadowShamanVoodoo
#include <stdint.h>

struct StringTokenKey
{
    uint32_t    m_nHash;
    const char* m_pszName;
};

struct CSpecialValues
{
    void* FindKey(const StringTokenKey* pKey, const int* pDefault);
};

struct CAbilityMoveSpeed
{
    void SetFromKey(void* pKey);
};

struct CAbilityDuration
{
    void SetFromKey(void* pKey);
};

uint32_t MurmurHash2(const char* pszData, uint32_t nSeed);

extern bool g_bStringTokenRegistration;

__declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszName, int nFlags, bool bReplace);

class CDAC_Ability
{
public:
    void LoadBaseSpecials();
};

class CDAC_Ability_ShadowShamanVoodoo : public CDAC_Ability
{
public:
    void OnDataLoaded();

private:
    // Source 2 schema: m_pPreviousTarget lives at +0x568, after the two special values.
    CAbilityMoveSpeed& MoveSpeed() { return *reinterpret_cast<CAbilityMoveSpeed*>(reinterpret_cast<char*>(this) + 0x538); }
    CAbilityDuration&  Duration()  { return *reinterpret_cast<CAbilityDuration*>(reinterpret_cast<char*>(this) + 0x550); }

    CSpecialValues* GetSpecialValues()
    {
        typedef CSpecialValues* (*Fn)(void*);
        return reinterpret_cast<Fn>((*reinterpret_cast<void***>(this))[0x830 / 8])(this);
    }
};

void CDAC_Ability_ShadowShamanVoodoo::OnDataLoaded()
{
    LoadBaseSpecials();

    if (CSpecialValues* pSpecials = GetSpecialValues())
    {
        const char* pszName = "movespeed";
        uint32_t nHash = MurmurHash2(pszName, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(nHash, pszName, 0, true);

        int nDefault = -1;
        StringTokenKey key;
        key.m_nHash = nHash;
        key.m_pszName = pszName;
        if (void* pResult = pSpecials->FindKey(&key, &nDefault))
            MoveSpeed().SetFromKey(pResult);
    }

    if (CSpecialValues* pSpecials = GetSpecialValues())
    {
        const char* pszName = "duration";
        uint32_t nHash = MurmurHash2(pszName, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(nHash, pszName, 0, true);

        int nDefault = -1;
        StringTokenKey key;
        key.m_nHash = nHash;
        key.m_pszName = pszName;
        if (void* pResult = pSpecials->FindKey(&key, &nDefault))
            Duration().SetFromKey(pResult);
    }
}
