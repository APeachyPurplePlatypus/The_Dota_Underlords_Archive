// src: RTTI CDAC_Ability_EmberSpirit_SleightOfFist
#include <stdint.h>

struct SpecialValue;

struct SpecialKey {
    uint32_t    hash;
    const char* name;
};

extern bool g_bTokenRegistryEnabled;
__declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* str, int a, bool b);

uint32_t      MurmurHash2Seeded(const char* s, uint32_t seed);
SpecialValue* LookupSpecial(void* kv, SpecialKey* key, int* def);
void          ReadSpecialInt(void* dst, SpecialValue* v);
void          ReadSpecialFloat(void* dst, SpecialValue* v);
void          CDAC_Ability_BaseInit(void* self);

static inline void* GetAbilityKV(void* self)
{
    typedef void* (*Fn)(void*);
    return (*reinterpret_cast<Fn**>(self))[0x830 / 8](self);
}

static inline SpecialValue* FindSpecial(void* kv, const char* name)
{
    uint32_t h = MurmurHash2Seeded(name, 0x31415926);
    if (g_bTokenRegistryEnabled)
        RegisterStringToken(h, name, 0, true);
    SpecialKey key;
    int def = -1;
    key.hash = h;
    key.name = name;
    return LookupSpecial(kv, &key, &def);
}

class CDAC_Ability_EmberSpirit_SleightOfFist {
public:
    virtual void OnPostInit();
};

void CDAC_Ability_EmberSpirit_SleightOfFist::OnPostInit()
{
    char* self = reinterpret_cast<char*>(this);
    CDAC_Ability_BaseInit(this);

    if (void* kv = GetAbilityKV(this)) {
        if (SpecialValue* v = FindSpecial(kv, "bonus_damage"))
            ReadSpecialInt(self + 0x540, v);
    }
    if (void* kv = GetAbilityKV(this)) {
        if (SpecialValue* v = FindSpecial(kv, "cells"))
            ReadSpecialInt(self + 0x558, v);
    }
    if (void* kv = GetAbilityKV(this)) {
        if (SpecialValue* v = FindSpecial(kv, "attack_interval"))
            ReadSpecialFloat(self + 0x570, v);
    }
}
