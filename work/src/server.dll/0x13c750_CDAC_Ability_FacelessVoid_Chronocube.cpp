// src: RTTI CDAC_Ability_FacelessVoid_Chronocube
#include <cstdint>

struct SpecialValue;
struct CAbilityKV;

struct SpecialValueKey {
    uint32_t    token;
    const char* name;
};

extern bool g_bRegisterTokens;
uint32_t MurmurHashString(const char* s, uint32_t seed);
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t token, const char* s, int flags, bool b);
SpecialValue* LookupSpecial(CAbilityKV* kv, SpecialValueKey* key, int* pDefault);

struct SpecialFloat {
    uint64_t m_Storage[3];
    void Init(SpecialValue* v);
};

struct SpecialDuration {
    uint64_t m_Storage[3];
    void Init(SpecialValue* v);
};

class CDAC_Ability {
public:
    virtual ~CDAC_Ability();
    void BaseInit();

    // Ability state occupying 0x08..0x538
    SpecialFloat m_Specials[55];
    uint64_t     m_nFlags;
};

class CDAC_Ability_FacelessVoid_Chronocube : public CDAC_Ability {
public:
    void OnAbilityInit();

    SpecialFloat    m_flRadius;           // +0x538
    SpecialDuration m_flStunDuration;     // +0x550
    SpecialFloat    m_flBonusAttackSpeed; // +0x568
    void*           m_pCubeToAvoid;       // +0x580
};

static inline CAbilityKV* GetAbilityKV(CDAC_Ability* self)
{
    return (*reinterpret_cast<CAbilityKV* (***)(CDAC_Ability*)>(self))[0x830 / 8](self);
}

static inline uint32_t Tok(const char* s)
{
    uint32_t h = MurmurHashString(s, 0x31415926);
    if (g_bRegisterTokens)
        RegisterStringToken(h, s, 0, true);
    return h;
}

void CDAC_Ability_FacelessVoid_Chronocube::OnAbilityInit()
{
    BaseInit();

    if (CAbilityKV* kv = GetAbilityKV(this)) {
        const char* n = "radius";
        uint32_t h = Tok(n);
        int d = -1;
        SpecialValueKey k = { h, n };
        if (SpecialValue* v = LookupSpecial(kv, &k, &d))
            m_flRadius.Init(v);
    }
    if (CAbilityKV* kv = GetAbilityKV(this)) {
        const char* n = "stun_duration";
        uint32_t h = Tok(n);
        int d = -1;
        SpecialValueKey k = { h, n };
        if (SpecialValue* v = LookupSpecial(kv, &k, &d))
            m_flStunDuration.Init(v);
    }
    if (CAbilityKV* kv = GetAbilityKV(this)) {
        const char* n = "bonus_attack_speed";
        uint32_t h = Tok(n);
        int d = -1;
        SpecialValueKey k = { h, n };
        if (SpecialValue* v = LookupSpecial(kv, &k, &d))
            m_flBonusAttackSpeed.Init(v);
    }
}
