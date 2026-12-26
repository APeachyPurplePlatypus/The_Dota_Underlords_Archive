// src: RTTI CDAC_Ability_Windrunner_Powershot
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

class CDAC_Ability_Windrunner_Powershot : public CDAC_Ability {
public:
    void OnSpawn();
};

void CDAC_Ability_Windrunner_Powershot::OnSpawn()
{
    typedef void* (*GetKVFn)(CDAC_Ability_Windrunner_Powershot*);

    OnSpawnBase();

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "powershot_damage";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x548), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "damage_reduction";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5a8), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "arrow_width";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x560), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "arrow_range";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x578), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "arrow_speed";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x590), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "evasion";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5c0), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "evasion_duration";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5d8), r);
    }
}
