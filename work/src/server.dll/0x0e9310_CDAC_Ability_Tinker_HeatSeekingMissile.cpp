// src: RTTI CDAC_Ability_Tinker_HeatSeekingMissile
struct CUtlStringToken
{
    unsigned int m_nHashCode;
    const char*  m_pDebugName;
};

extern bool g_bStringTokenRegistry;

unsigned int MakeStringToken(const char* pszString, unsigned int nSeed);
__declspec(dllimport) void RegisterStringToken(unsigned int nHash, const char* pszName, int nFlags, bool bPersist);
void* FindAbilitySpecial(void* pKV, CUtlStringToken* pToken, int* pDefault);
void  CopyAbilitySpecial(void* pDst, void* pSrc);

class CDAC_Ability
{
public:
    virtual void Spawn();
};

class CDAC_Ability_Tinker_HeatSeekingMissile : public CDAC_Ability
{
public:
    virtual void Spawn();

private:
    typedef void* (*GetKVFn)(CDAC_Ability*);

    __forceinline void* GetAbilityKV()
    {
        void** vtbl = *reinterpret_cast<void***>(this);
        return reinterpret_cast<GetKVFn>(vtbl[0x830 / sizeof(void*)])(this);
    }

    __forceinline void LoadSpecial(unsigned int nOffset, const char* pszName)
    {
        void* pKV = GetAbilityKV();
        if (!pKV)
            return;

        unsigned int nHash = MakeStringToken(pszName, 0x31415926);
        if (g_bStringTokenRegistry)
            RegisterStringToken(nHash, pszName, 0, true);

        int nDefault = -1;
        CUtlStringToken token;
        token.m_nHashCode  = nHash;
        token.m_pDebugName = pszName;

        void* pValue = FindAbilitySpecial(pKV, &token, &nDefault);
        if (pValue)
            CopyAbilitySpecial(reinterpret_cast<char*>(this) + nOffset, pValue);
    }
};

void CDAC_Ability_Tinker_HeatSeekingMissile::Spawn()
{
    CDAC_Ability::Spawn();

    LoadSpecial(0x538, "targets");
    LoadSpecial(0x550, "damage_per_missile");
    LoadSpecial(0x568, "projectile_speed");
}
