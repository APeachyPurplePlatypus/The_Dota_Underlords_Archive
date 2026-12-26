// src: RTTI CDAC_Item_ClaymoreOld
// chain: server.dll 0x2367f0, 172 B in 3 CHAININFO chunks; 11 exact twins (other CDAC_Item_* classes)
#include <cstdint>

struct KeyValues;

struct SpecialValueKey {
    uint32_t    hash;
    const char* name;
};

class CDAC_Item_ClaymoreOld;

extern bool g_bStringTokenRegistration;                                   // .data+0x14531c
uint32_t MurmurHash2(const char* s, uint32_t seed);                       // 0xbdf690
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t h, const char* s, int, bool);
const void* FindSpecialValue(KeyValues* kv, const SpecialValueKey* key, int* outIndex); // 0xb5dc60
void ItemBase_LoadSpecialValues(CDAC_Item_ClaymoreOld* self);             // 0x2208a0
void AssignSpecialValueFloat(void* dst, const void* src);                 // 0x20f210

class CDAC_Item_ClaymoreOld {
public:
    void LoadSpecialValues();
};

static KeyValues* GetAbilityKeyValues(CDAC_Item_ClaymoreOld* self)
{
    using Fn = KeyValues* (*)(CDAC_Item_ClaymoreOld*);
    void** vtbl = *reinterpret_cast<void***>(self);
    return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self);
}

static void* FieldAt(CDAC_Item_ClaymoreOld* self, uintptr_t off)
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

void CDAC_Item_ClaymoreOld::LoadSpecialValues()
{
    ItemBase_LoadSpecialValues(this);

    if (KeyValues* kv = GetAbilityKeyValues(this)) {
        if (const void* v = LookupSpecial(kv, "attack_damage"))
            AssignSpecialValueFloat(FieldAt(this, 0x578), v);
    }
}
