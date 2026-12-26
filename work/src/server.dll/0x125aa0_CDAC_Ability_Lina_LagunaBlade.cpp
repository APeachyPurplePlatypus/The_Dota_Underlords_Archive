// src: RTTI CDAC_Ability_Lina_LagunaBlade
struct KVValue;
struct AbilitySpecials;
struct SpecialValue { unsigned long long a, b, c; };

struct StringTokenKey {
    unsigned int hash;
    const char*  name;
};

extern unsigned int MurmurHash2(const char* s, unsigned int seed);
extern bool g_bStringTokensEnabled;
__declspec(dllimport) void RegisterStringToken(unsigned int hash, const char* str, int a, bool b);
extern KVValue* FindSpecial(AbilitySpecials* sp, StringTokenKey* key, int* def);
extern void SetSpecialInt(SpecialValue* dst, KVValue* v);
extern void SetSpecialFloat(SpecialValue* dst, KVValue* v);

static KVValue* LookupSpecial(AbilitySpecials* sp, const char* name)
{
    unsigned int h = MurmurHash2(name, 0x31415926u);
    if (g_bStringTokensEnabled)
        RegisterStringToken(h, name, 0, true);
    int def = -1;
    StringTokenKey key;
    key.hash = h;
    key.name = name;
    return FindSpecial(sp, &key, &def);
}

class CDAC_Ability {
public:
    virtual ~CDAC_Ability();
    void PrecacheBase();
};

class CDAC_Ability_Lina_LagunaBlade : public CDAC_Ability {
public:
    void OnPrecache();
};

typedef AbilitySpecials* (*GetSpecialsFn)(CDAC_Ability*);

static AbilitySpecials* CallGetSpecials(CDAC_Ability* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    return reinterpret_cast<GetSpecialsFn>(vtbl[0x830 / sizeof(void*)])(self);
}

static SpecialValue* FieldAt(CDAC_Ability* self, unsigned int off)
{
    return reinterpret_cast<SpecialValue*>(reinterpret_cast<char*>(self) + off);
}

void CDAC_Ability_Lina_LagunaBlade::OnPrecache()
{
    PrecacheBase();

    if (AbilitySpecials* sp = CallGetSpecials(this)) {
        if (KVValue* v = LookupSpecial(sp, "damage"))
            SetSpecialInt(FieldAt(this, 0x538), v);
    }
    if (AbilitySpecials* sp = CallGetSpecials(this)) {
        if (KVValue* v = LookupSpecial(sp, "damage_delay"))
            SetSpecialFloat(FieldAt(this, 0x550), v);
    }
    if (AbilitySpecials* sp = CallGetSpecials(this)) {
        if (KVValue* v = LookupSpecial(sp, "fire_duration"))
            SetSpecialFloat(FieldAt(this, 0x568), v);
    }
}
