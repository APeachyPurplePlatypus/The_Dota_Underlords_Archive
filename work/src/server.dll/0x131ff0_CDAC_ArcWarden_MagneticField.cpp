// src: RTTI CDAC_ArcWarden_MagneticField
#include <cstdint>

struct KeyValues;

struct SpecialValueKey {
    uint32_t    hash;
    const char* name;
};

class CDAC_ArcWarden_MagneticField;

extern bool g_bStringTokenRegistration;                                   // .data+0x14531c
uint32_t MurmurHash2(const char* s, uint32_t seed);                       // 0xbdf690
__declspec(dllimport) void RegisterStringToken(uint32_t h, const char* s, int, bool);
const void* FindSpecialValue(KeyValues* kv, const SpecialValueKey* key, int* outIndex); // 0xb5dc60
void HobgenPassive_LoadSpecialValues(CDAC_ArcWarden_MagneticField* self); // 0xc9570
void AssignSpecialValueFloat(void* dst, const void* src);                 // 0x20f210
void AssignSpecialValueDuration(void* dst, const void* src);              // 0x20f080

class CDAC_ArcWarden_MagneticField {
public:
    void LoadSpecialValues();
};

static KeyValues* GetAbilityKeyValues(CDAC_ArcWarden_MagneticField* self)
{
    using Fn = KeyValues* (*)(CDAC_ArcWarden_MagneticField*);
    void** vtbl = *reinterpret_cast<void***>(self);
    return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self);
}

static void* FieldAt(CDAC_ArcWarden_MagneticField* self, uintptr_t off)
{
    return reinterpret_cast<char*>(self) + off;
}

static const void* LookupSpecial(KeyValues* kv, const char* name)
{
    uint32_t h = MurmurHash2(name, 0x31415926);
    if (g_bStringTokenRegistration)
        RegisterStringToken(h, name, 0, true);

    int idx = -1;
    SpecialValueKey key;
    key.hash = h;
    key.name = name;
    return FindSpecialValue(kv, &key, &idx);
}

void CDAC_ArcWarden_MagneticField::LoadSpecialValues()
{
    HobgenPassive_LoadSpecialValues(this);

    if (KeyValues* kv = GetAbilityKeyValues(this)) {
        if (const void* v = LookupSpecial(kv, "evasion_chance"))
            AssignSpecialValueFloat(FieldAt(this, 0x538), v);
    }
    if (KeyValues* kv = GetAbilityKeyValues(this)) {
        if (const void* v = LookupSpecial(kv, "bonus_attack_speed"))
            AssignSpecialValueFloat(FieldAt(this, 0x550), v);
    }
    if (KeyValues* kv = GetAbilityKeyValues(this)) {
        if (const void* v = LookupSpecial(kv, "duration"))
            AssignSpecialValueDuration(FieldAt(this, 0x568), v);
    }
}
