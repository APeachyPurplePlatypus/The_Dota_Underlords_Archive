// src: RTTI CDAC_Ability_BountyHunter_ShurikenToss
#include <cstdint>

struct SpecialKey {
    uint32_t    hash;
    const char* name;
};

struct CSpecialValueF {
    void* m_pData[3];
    void Set(void* pSrc);
};

struct CSpecialValueD {
    void* m_pData[3];
    void Set(void* pSrc);
};

extern bool g_bStringTokensEnabled;

uint32_t MurmurHash2(const char* pszKey, uint32_t nSeed);
__declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszName, int nFlags, bool bRegister);
void* FindSpecialValue(void* pTable, SpecialKey* pKey, int* pIndex);

class CDAC_Ability {
public:
    virtual ~CDAC_Ability();
    void BaseInit();

protected:
    void* m_Reserved[166];
};

class CDAC_Ability_BountyHunter_ShurikenToss : public CDAC_Ability {
public:
    void OnInit();

private:
    CSpecialValueF m_flSpeed;        // +0x538
    CSpecialValueF m_flDamage;       // +0x550
    CSpecialValueD m_flStunDuration; // +0x568
};

static inline void* GetSpecials(CDAC_Ability* self)
{
    return (*reinterpret_cast<void* (***)(CDAC_Ability*)>(self))[0x830 / 8](self);
}

static inline void* LookupSpecial(void* pTable, const char* pszName)
{
    uint32_t h = MurmurHash2(pszName, 0x31415926);
    if (g_bStringTokensEnabled)
        RegisterStringToken(h, pszName, 0, true);

    int idx = -1;
    SpecialKey key;
    key.hash = h;
    key.name = pszName;
    return FindSpecialValue(pTable, &key, &idx);
}

void CDAC_Ability_BountyHunter_ShurikenToss::OnInit()
{
    BaseInit();

    if (void* t = GetSpecials(this)) {
        if (void* v = LookupSpecial(t, "damage"))
            m_flDamage.Set(v);
    }
    if (void* t = GetSpecials(this)) {
        if (void* v = LookupSpecial(t, "speed"))
            m_flSpeed.Set(v);
    }
    if (void* t = GetSpecials(this)) {
        if (void* v = LookupSpecial(t, "stun_duration"))
            m_flStunDuration.Set(v);
    }
}
