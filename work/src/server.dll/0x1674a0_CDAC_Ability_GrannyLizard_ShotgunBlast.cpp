// src: RTTI CDAC_Ability_GrannyLizard_ShotgunBlast
#include <cstdint>

struct SpecialKey {
    uint32_t    hash;
    const char* name;
};

struct CSpecialValue;

uint32_t MurmurHash2(const char* str, uint32_t seed);
void*    LookupSpecialKey(void* kv, SpecialKey* key, int* outIndex);
void     ReadSpecialValueA(CSpecialValue* dst, void* src);  // rva 0x20f080
void     ReadSpecialValueB(CSpecialValue* dst, void* src);  // rva 0x20f210

extern bool g_bStringTokenRegistration;
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* str, int flags, bool bCaseSensitive);

class CDAC_Ability {
public:
    void OnSpawnBase();
};

class CDAC_Ability_GrannyLizard_ShotgunBlast : public CDAC_Ability {
public:
    void OnSpawn();
};

void CDAC_Ability_GrannyLizard_ShotgunBlast::OnSpawn()
{
    typedef void* (*GetKVFn)(CDAC_Ability_GrannyLizard_ShotgunBlast*);

    OnSpawnBase();

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "debuff_duration";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x540), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "cast_range";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x558), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_speed";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5a0), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_range";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x570), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_damage";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x588), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_width_initial";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5b8), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_width_end";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5d0), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_bonus_attack_speed";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5e8), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "shotgun_frequency";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x600), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_armor_loss";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x618), r);
    }
}
