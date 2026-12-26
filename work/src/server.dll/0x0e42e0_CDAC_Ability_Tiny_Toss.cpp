// src: RTTI CDAC_Ability_Tiny_Toss
#include <cstdint>

struct KV;

struct CUtlStringToken {
    uint32_t m_nHashCode;
    const char* m_pDebugName;
};

uint32_t MurmurHash2LowerCase(const char* s, uint32_t seed);
__declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* str, uint32_t a, bool b);
extern bool g_bStringTokenDebug;

KV* KV_FindKey(KV* kv, const CUtlStringToken* tok, int* pDefault);

struct CValueInt {
    void Set(KV* kv);
};

struct CValueFloat {
    void Set(KV* kv);
};

struct CDAC_Ability {
    void BaseInit();
};

struct CDAC_Ability_VTable {
    void* slots[0x830 / 8];
    KV* (*GetSpecialsKV)(void*);
};

struct CDAC_Ability_Tiny_Toss : CDAC_Ability {
    void LoadSpecials();
};

static __forceinline KV* FindByName(KV* kv, const char* name)
{
    CUtlStringToken tok;
    uint32_t h = MurmurHash2LowerCase(name, 0x31415926);
    if (g_bStringTokenDebug)
        RegisterStringToken(h, name, 0, true);
    int def = -1;
    tok.m_nHashCode = h;
    tok.m_pDebugName = name;
    return KV_FindKey(kv, &tok, &def);
}

void CDAC_Ability_Tiny_Toss::LoadSpecials()
{
    BaseInit();

    char* self = reinterpret_cast<char*>(this);
    CDAC_Ability_VTable* vt = *reinterpret_cast<CDAC_Ability_VTable**>(this);

    KV* kv = (*reinterpret_cast<CDAC_Ability_VTable**>(this))->GetSpecialsKV(this);
    if (kv) {
        KV* v = FindByName(kv, "damage");
        if (v)
            reinterpret_cast<CValueInt*>(self + 0x538)->Set(v);
    }

    kv = (*reinterpret_cast<CDAC_Ability_VTable**>(this))->GetSpecialsKV(this);
    if (kv) {
        KV* v = FindByName(kv, "damage_radius");
        if (v)
            reinterpret_cast<CValueInt*>(self + 0x550)->Set(v);
    }

    kv = (*reinterpret_cast<CDAC_Ability_VTable**>(this))->GetSpecialsKV(this);
    if (kv) {
        KV* v = FindByName(kv, "stun_duration");
        if (v)
            reinterpret_cast<CValueFloat*>(self + 0x568)->Set(v);
    }
    (void)vt;
}
