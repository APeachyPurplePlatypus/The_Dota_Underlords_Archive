// src: RTTI CDAC_Ability_DeathProphet_Exorcism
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

class CDAC_Ability_DeathProphet_Exorcism : public CDAC_Ability {
public:
    void OnSpawn();
};

void CDAC_Ability_DeathProphet_Exorcism::OnSpawn()
{
    typedef void* (*GetKVFn)(CDAC_Ability_DeathProphet_Exorcism*);

    OnSpawnBase();

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "damage";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x598), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "heal_percent";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5b0), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "max_radius";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x550), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "radius";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x538), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "number";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x568), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "speed";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x640), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "duration";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5e0), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "spirit_duration";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5f8), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "spawn_rate";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x610), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "pull_amount";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x628), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "hit_target_radius";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x658), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "spirit_unit_id";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5c8), r);
    }
}
