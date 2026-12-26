// src: RTTI CDAC_Ability_Lifestealer_Rage
#include <cstdint>

struct KVToken {
    uint32_t    hash;
    const char* name;
};

extern bool g_bStringTokensEnabled;

uint32_t HashString(const char* str, uint32_t seed);
__declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* str, int flags, bool bRegister);

void* FindKeyValue(void* kv, KVToken* token, int* pDefault);
void  AbilityBaseInit(void* self);
void  SetSpecialValueA(void* dst, void* src);
void  SetSpecialValueB(void* dst, void* src);

struct CDAC_Ability_Lifestealer_Rage {
    void OnInit();
};

static inline void* GetAbilityKV(void* self)
{
    typedef void* (*Fn)(void*);
    Fn* vtbl = *reinterpret_cast<Fn**>(self);
    return vtbl[0x830 / sizeof(void*)](self);
}

static inline void* LookupSpecial(void* kv, const char* name)
{
    uint32_t h = HashString(name, 0x31415926u);
    if (g_bStringTokensEnabled)
        RegisterStringToken(h, name, 0, true);

    int def = -1;
    KVToken tok;
    tok.hash = h;
    tok.name = name;
    return FindKeyValue(kv, &tok, &def);
}

void CDAC_Ability_Lifestealer_Rage::OnInit()
{
    char* base = reinterpret_cast<char*>(this);

    AbilityBaseInit(this);

    if (void* kv = GetAbilityKV(this)) {
        if (void* v = LookupSpecial(kv, "bonus_movement_speed_pct"))
            SetSpecialValueA(base + 0x538, v);
    }
    if (void* kv = GetAbilityKV(this)) {
        if (void* v = LookupSpecial(kv, "bonus_attack_speed"))
            SetSpecialValueA(base + 0x550, v);
    }
    if (void* kv = GetAbilityKV(this)) {
        if (void* v = LookupSpecial(kv, "duration"))
            SetSpecialValueB(base + 0x568, v);
    }
}
