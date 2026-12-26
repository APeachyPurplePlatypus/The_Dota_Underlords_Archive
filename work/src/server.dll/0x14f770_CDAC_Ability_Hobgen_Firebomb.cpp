// src: RTTI CDAC_Ability_Hobgen_Firebomb
#include <cstdint>
#include <cstddef>

struct SpecialValues;
struct SpecialValueF;   // opaque value holders owned by the ability
struct SpecialValueI;

struct SpecialKey {
    uint32_t    hash;
    const char* name;
};

uint32_t MurmurHash2LowerCase(const char* str, uint32_t seed);
extern bool g_bStringTokensEnabled;

__declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* str, int flags, bool bRegister);

const void* FindSpecialValue(SpecialValues* sv, const SpecialKey* key, const int* def);
void SetValueF(SpecialValueF* dst, const void* src);
void SetValueI(SpecialValueI* dst, const void* src);

struct CDAC_Ability {
    virtual ~CDAC_Ability();
};

void CDAC_Ability_Hobgen_Passive_CacheSpecialValues(CDAC_Ability* self);

struct CDAC_Ability_Hobgen_Firebomb : CDAC_Ability {
    void CacheSpecialValues();
};

static inline SpecialValues* GetSpecialValuesOf(CDAC_Ability* self)
{
    using Fn = SpecialValues* (*)(CDAC_Ability*);
    void** vtbl = *reinterpret_cast<void***>(self);
    return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self);
}

template <typename T>
static inline T* FieldAt(CDAC_Ability* self, size_t off)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(self) + off);
}

static inline const void* LookupSpecial(SpecialValues* sv, const char* name)
{
    uint32_t h = MurmurHash2LowerCase(name, 0x31415926);
    if (g_bStringTokensEnabled)
        RegisterStringToken(h, name, 0, true);
    int def = -1;
    SpecialKey key;
    key.hash = h;
    key.name = name;
    return FindSpecialValue(sv, &key, &def);
}

void CDAC_Ability_Hobgen_Firebomb::CacheSpecialValues()
{
    CDAC_Ability_Hobgen_Passive_CacheSpecialValues(this);

    if (SpecialValues* sv = GetSpecialValuesOf(this)) {
        if (const void* p = LookupSpecial(sv, "radius"))
            SetValueF(FieldAt<SpecialValueF>(this, 0x550), p);
    }
    if (SpecialValues* sv = GetSpecialValuesOf(this)) {
        if (const void* p = LookupSpecial(sv, "damage"))
            SetValueF(FieldAt<SpecialValueF>(this, 0x538), p);
    }
    if (SpecialValues* sv = GetSpecialValuesOf(this)) {
        if (const void* p = LookupSpecial(sv, "fire_duration"))
            SetValueI(FieldAt<SpecialValueI>(this, 0x568), p);
    }
}
