// src: RTTI CDAC_Venomancer_PlagueWard
#include <cstdint>

struct CSpecialTable;

struct SpecialKey {
    uint32_t    hash;
    const char* name;
};

extern bool g_bStringTokenRegistration;

uint32_t MurmurHash2Lower(const char* str, uint32_t seed);
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t token, const char* str, int flags, bool lock);
void* FindSpecial(CSpecialTable* table, SpecialKey* key, int* outIndex);
void  AssignSpecial(void* dst, void* src);
void  CDAC_Ability_Precache(void* self, void* ctx);

struct CDAC_Venomancer_PlagueWard {
    void Precache(void* ctx);
};

static __forceinline CSpecialTable* GetSpecialTable(void* self)
{
    typedef CSpecialTable* (*Fn)(void*);
    char* vtbl = *reinterpret_cast<char**>(self);
    return (*reinterpret_cast<Fn*>(vtbl + 0x830))(self);
}

static __forceinline void LoadSpecial(CSpecialTable* table, const char* name, void* dst)
{
    uint32_t h = MurmurHash2Lower(name, 0x31415926);
    if (g_bStringTokenRegistration)
        RegisterStringToken(h, name, 0, true);

    int idx = -1;
    SpecialKey key;
    key.hash = h;
    key.name = name;
    void* e = FindSpecial(table, &key, &idx);
    if (e)
        AssignSpecial(dst, e);
}

void CDAC_Venomancer_PlagueWard::Precache(void* ctx)
{
    char* base = reinterpret_cast<char*>(this);

    if (CSpecialTable* t = GetSpecialTable(this))
        LoadSpecial(t, "summonID", base + 0x538);
    if (CSpecialTable* t = GetSpecialTable(this))
        LoadSpecial(t, "num_wards", base + 0x550);
    if (CSpecialTable* t = GetSpecialTable(this))
        LoadSpecial(t, "ward_magic_resist", base + 0x568);

    CDAC_Ability_Precache(this, ctx);
}
