#include <stddef.h>
// src: RTTI CDAC_Ability_Jull_BarrelsOfFun (special-value setup after OnSpawnBase; idiom as 0x100160_CDAC_Ability_WitchDoctor_ParalyzingCask)
#include <cstdint>

struct SpecialKey {
    uint32_t    hash;
    const char* name;
};

struct CSpecialValue {
    unsigned long long unk0;
    unsigned long long unk8;
    unsigned long long unk10;
};

uint32_t MurmurHash2(const char* str, uint32_t seed);
void*    LookupSpecialKey(void* kv, SpecialKey* key, int* outIndex);
void     ReadSpecialValue_20f080(CSpecialValue* dst, void* src);  // rva 0x20f080
void     ReadSpecialValue_20f210(CSpecialValue* dst, void* src);  // rva 0x20f210

extern bool g_bStringTokenRegistration;
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* str, int flags, bool bCaseSensitive);

class CSpecialBase {
public:
    void OnSpawnBase(); // FUN_c9570
};

class CDAC_Ability_Jull_BarrelsOfFun : public CSpecialBase {
public:
    unsigned long long unk0;  // vtable pointer slot; read as (*(void***)this)
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned long long unkc8;
    unsigned long long unkd0;
    unsigned long long unkd8;
    unsigned long long unke0;
    unsigned long long unke8;
    unsigned long long unkf0;
    unsigned long long unkf8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    unsigned long long unk128;
    unsigned long long unk130;
    unsigned long long unk138;
    unsigned long long unk140;
    unsigned long long unk148;
    unsigned long long unk150;
    unsigned long long unk158;
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned long long unk170;
    unsigned long long unk178;
    unsigned long long unk180;
    unsigned long long unk188;
    unsigned long long unk190;
    unsigned long long unk198;
    unsigned long long unk1a0;
    unsigned long long unk1a8;
    unsigned long long unk1b0;
    unsigned long long unk1b8;
    unsigned long long unk1c0;
    unsigned long long unk1c8;
    unsigned long long unk1d0;
    unsigned long long unk1d8;
    unsigned long long unk1e0;
    unsigned long long unk1e8;
    unsigned long long unk1f0;
    unsigned long long unk1f8;
    unsigned long long unk200;
    unsigned long long unk208;
    unsigned long long unk210;
    unsigned long long unk218;
    unsigned long long unk220;
    unsigned long long unk228;
    unsigned long long unk230;
    unsigned long long unk238;
    unsigned long long unk240;
    unsigned long long unk248;
    unsigned long long unk250;
    unsigned long long unk258;
    unsigned long long unk260;
    unsigned long long unk268;
    unsigned long long unk270;
    unsigned long long unk278;
    unsigned long long unk280;
    unsigned long long unk288;
    unsigned long long unk290;
    unsigned long long unk298;
    unsigned long long unk2a0;
    unsigned long long unk2a8;
    unsigned long long unk2b0;
    unsigned long long unk2b8;
    unsigned long long unk2c0;
    unsigned long long unk2c8;
    unsigned long long unk2d0;
    unsigned long long unk2d8;
    unsigned long long unk2e0;
    unsigned long long unk2e8;
    unsigned long long unk2f0;
    unsigned long long unk2f8;
    unsigned long long unk300;
    unsigned long long unk308;
    unsigned long long unk310;
    unsigned long long unk318;
    unsigned long long unk320;
    unsigned long long unk328;
    unsigned long long unk330;
    unsigned long long unk338;
    unsigned long long unk340;
    unsigned long long unk348;
    unsigned long long unk350;
    unsigned long long unk358;
    unsigned long long unk360;
    unsigned long long unk368;
    unsigned long long unk370;
    unsigned long long unk378;
    unsigned long long unk380;
    unsigned long long unk388;
    unsigned long long unk390;
    unsigned long long unk398;
    unsigned long long unk3a0;
    unsigned long long unk3a8;
    unsigned long long unk3b0;
    unsigned long long unk3b8;
    unsigned long long unk3c0;
    unsigned long long unk3c8;
    unsigned long long unk3d0;
    unsigned long long unk3d8;
    unsigned long long unk3e0;
    unsigned long long unk3e8;
    unsigned long long unk3f0;
    unsigned long long unk3f8;
    unsigned long long unk400;
    unsigned long long unk408;
    unsigned long long unk410;
    unsigned long long unk418;
    unsigned long long unk420;
    unsigned long long unk428;
    unsigned long long unk430;
    unsigned long long unk438;
    unsigned long long unk440;
    unsigned long long unk448;
    unsigned long long unk450;
    unsigned long long unk458;
    unsigned long long unk460;
    unsigned long long unk468;
    unsigned long long unk470;
    unsigned long long unk478;
    unsigned long long unk480;
    unsigned long long unk488;
    unsigned long long unk490;
    unsigned long long unk498;
    unsigned long long unk4a0;
    unsigned long long unk4a8;
    unsigned long long unk4b0;
    unsigned long long unk4b8;
    unsigned long long unk4c0;
    unsigned long long unk4c8;
    unsigned long long unk4d0;
    unsigned long long unk4d8;
    unsigned long long unk4e0;
    unsigned long long unk4e8;
    unsigned long long unk4f0;
    unsigned long long unk4f8;
    unsigned long long unk500;
    unsigned long long unk508;
    unsigned long long unk510;
    unsigned long long unk518;
    unsigned long long unk520;
    unsigned long long unk528;
    unsigned long long unk530;
    CSpecialValue m_Special_barrel_count; // src: str "barrel_count"
    CSpecialValue m_Special_barrel_speed; // src: str "barrel_speed"
    CSpecialValue m_Special_attack_speed_buff_pct; // src: str "attack_speed_buff_pct"
    CSpecialValue m_Special_damage_taken_debuff_pct; // src: str "damage_taken_debuff_pct"
    CSpecialValue m_Special_buff_duration; // src: str "buff_duration"
    CSpecialValue m_Special_barrel_dmg; // src: str "barrel_dmg"
    void OnSpawn();
};
static_assert(offsetof(CDAC_Ability_Jull_BarrelsOfFun, m_Special_barrel_count) == 0x538, "CDAC_Ability_Jull_BarrelsOfFun::m_Special_barrel_count offset");
static_assert(offsetof(CDAC_Ability_Jull_BarrelsOfFun, m_Special_barrel_speed) == 0x550, "CDAC_Ability_Jull_BarrelsOfFun::m_Special_barrel_speed offset");
static_assert(offsetof(CDAC_Ability_Jull_BarrelsOfFun, m_Special_attack_speed_buff_pct) == 0x568, "CDAC_Ability_Jull_BarrelsOfFun::m_Special_attack_speed_buff_pct offset");
static_assert(offsetof(CDAC_Ability_Jull_BarrelsOfFun, m_Special_damage_taken_debuff_pct) == 0x580, "CDAC_Ability_Jull_BarrelsOfFun::m_Special_damage_taken_debuff_pct offset");
static_assert(offsetof(CDAC_Ability_Jull_BarrelsOfFun, m_Special_buff_duration) == 0x598, "CDAC_Ability_Jull_BarrelsOfFun::m_Special_buff_duration offset");
static_assert(offsetof(CDAC_Ability_Jull_BarrelsOfFun, m_Special_barrel_dmg) == 0x5b0, "CDAC_Ability_Jull_BarrelsOfFun::m_Special_barrel_dmg offset");

void CDAC_Ability_Jull_BarrelsOfFun::OnSpawn()
{
    typedef void* (*GetKVFn)(CDAC_Ability_Jull_BarrelsOfFun*);
    typedef float (*GetFloatFn)(CDAC_Ability_Jull_BarrelsOfFun*, int);
    typedef bool  (*GetBoolFn)(CDAC_Ability_Jull_BarrelsOfFun*);
    typedef void  (*SetFloatFn)(CDAC_Ability_Jull_BarrelsOfFun*, float);

    OnSpawnBase();
    float fScale = reinterpret_cast<GetFloatFn>((*reinterpret_cast<void***>(this))[0x728 / sizeof(void*)])(this, -1);
    if (!reinterpret_cast<GetBoolFn>((*reinterpret_cast<void***>(this))[0x820 / sizeof(void*)])(this))
        fScale *= 0.5f;
    reinterpret_cast<SetFloatFn>((*reinterpret_cast<void***>(this))[0x708 / sizeof(void*)])(this, fScale);


    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "barrel_dmg";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_Special_barrel_dmg, r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "barrel_count";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_Special_barrel_count, r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "barrel_speed";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_Special_barrel_speed, r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "attack_speed_buff_pct";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_Special_attack_speed_buff_pct, r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "damage_taken_debuff_pct";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f210(&m_Special_damage_taken_debuff_pct, r);
    }

    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this)) {
        const char* name = "buff_duration";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegistration)
            RegisterStringToken(h, name, 0, true);

        SpecialKey key;
        int idx = -1;
        key.hash = h;
        key.name = name;
        if (void* r = LookupSpecialKey(kv, &key, &idx))
            ReadSpecialValue_20f080(&m_Special_buff_duration, r);
    }
}
