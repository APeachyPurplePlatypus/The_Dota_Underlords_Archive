// src: RTTI CDAC_Item_ShivasGuard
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

class CDAC_Item_ShivasGuard : public CDAC_Ability {
public:
    void OnSpawn();
};

void CDAC_Item_ShivasGuard::OnSpawn()
{
    typedef void* (*GetKVFn)(CDAC_Item_ShivasGuard*);

    OnSpawnBase();

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "cooldown";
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
        const char* name = "bonus_armor";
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
        const char* name = "blast_speed";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x590), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_radius";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5a8), r);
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
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5c0), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_debuff_move_speed";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5d8), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_debuff_attack_speed";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x5f0), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "blast_debuff_duration";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x608), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "offensive_bonus_damage";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x620), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "defensive_debuff_duration";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x638), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "support_armor_buff";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueB(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x650), r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "support_buff_duration";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValueA(reinterpret_cast<CSpecialValue*>(reinterpret_cast<char*>(this) + 0x668), r);
    }
}
