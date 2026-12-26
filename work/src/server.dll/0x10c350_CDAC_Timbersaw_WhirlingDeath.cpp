// src: RTTI CDAC_Timbersaw_WhirlingDeath
#include <cstdint>

struct KeyValuesNode;

struct SpecialKey {
    uint32_t    hash;
    const char* name;
};

struct SpecialValue;   // 0x18-byte value holder, opaque here

extern bool g_bStringTokenRegistration;

uint32_t MurmurHash2(const char* str, uint32_t seed);
__declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* str, int flags, bool bAdd);
const SpecialValue* FindSpecial(KeyValuesNode* kv, const SpecialKey* key, int* pIndex);
void AssignSpecial(SpecialValue* dst, const SpecialValue* src);

struct CDAC_Ability {
    void InitBase();   // base-class init (shared with other CDAC abilities)
};

struct CDAC_Timbersaw_WhirlingDeath : CDAC_Ability {
    void LoadSpecials();
};

static KeyValuesNode* GetSpecialsKV(CDAC_Timbersaw_WhirlingDeath* self)
{
    // virtual slot at vtable+0x830
    using Fn = KeyValuesNode* (*)(CDAC_Timbersaw_WhirlingDeath*);
    return (*reinterpret_cast<Fn*>(*reinterpret_cast<char**>(self) + 0x830))(self);
}

static const SpecialValue* LookupByName(KeyValuesNode* kv, const char* name)
{
    uint32_t h = MurmurHash2(name, 0x31415926);
    if (g_bStringTokenRegistration)
        RegisterStringToken(h, name, 0, true);

    SpecialKey key;
    int index = -1;
    key.hash = h;
    key.name = name;
    return FindSpecial(kv, &key, &index);
}

void CDAC_Timbersaw_WhirlingDeath::LoadSpecials()
{
    InitBase();

    if (KeyValuesNode* kv = GetSpecialsKV(this)) {
        if (const SpecialValue* v = LookupByName(kv, "damage"))
            AssignSpecial(reinterpret_cast<SpecialValue*>(reinterpret_cast<char*>(this) + 0x538), v);
    }

    if (KeyValuesNode* kv = GetSpecialsKV(this)) {
        if (const SpecialValue* v = LookupByName(kv, "radius"))
            AssignSpecial(reinterpret_cast<SpecialValue*>(reinterpret_cast<char*>(this) + 0x550), v);
    }
}
