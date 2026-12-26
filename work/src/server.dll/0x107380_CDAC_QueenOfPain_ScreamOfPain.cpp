// src: RTTI CDAC_QueenOfPain_ScreamOfPain
#include <cstdint>
#include <cstddef>

struct SpecialValueKey {
    uint32_t    hash;
    const char* name;
};

extern bool g_bStringTokenRegistration;

uint32_t MurmurHash2(const char* data, uint32_t seed);
__declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* name, int flags, bool add);
void* LookupSpecialValue(void* abilityData, SpecialValueKey* key, int* pDefault);
void  AssignSpecialValue(void* dst, void* value);

class CDAC_Ability {
public:
    virtual ~CDAC_Ability();
};

void CDAC_Ability_Init(CDAC_Ability* self);

class CDAC_QueenOfPain_ScreamOfPain : public CDAC_Ability {
public:
    void OnPrecache();
};

__forceinline static void* QueryAbilityData(CDAC_Ability* self)
{
    typedef void* (*Fn)(CDAC_Ability*);
    char* vtbl = *reinterpret_cast<char**>(self);
    return (*reinterpret_cast<Fn*>(vtbl + 0x830))(self);
}

__forceinline static void LoadValue(CDAC_Ability* self, const char* name, size_t off)
{
    void* data = QueryAbilityData(self);
    if (!data)
        return;

    uint32_t h = MurmurHash2(name, 0x31415926);
    if (g_bStringTokenRegistration)
        RegisterStringToken(h, name, 0, true);

    int def = -1;
    SpecialValueKey key;
    key.hash = h;
    key.name = name;
    void* v = LookupSpecialValue(data, &key, &def);
    if (v)
        AssignSpecialValue(reinterpret_cast<char*>(self) + off, v);
}

void CDAC_QueenOfPain_ScreamOfPain::OnPrecache()
{
    CDAC_Ability_Init(this);
    LoadValue(this, "damage", 0x538);
    LoadValue(this, "radius", 0x550);
    LoadValue(this, "projectile_speed", 0x568);
}
