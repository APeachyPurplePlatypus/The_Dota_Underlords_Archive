// src: RTTI CDAC_Ability_Abaddon_AphoticShield
#include <cstdint>
#include <cstddef>

struct SpecialValues;

struct StringToken {
    uint32_t    hash;
    const char* name;
};

uint32_t MurmurHash2(const char* s, uint32_t seed);
__declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* name, int flags, bool registerIt);
void* FindSpecial(SpecialValues* sv, StringToken* tok, int* def);
void  SetFloatField(void* field, void* src);
void  SetFloatField2(void* field, void* src);
extern bool g_bTokenRegistrationEnabled;

struct CDAC_Ability {
    virtual ~CDAC_Ability();
    void BaseInit();
};

struct CDAC_Ability_Abaddon_AphoticShield : CDAC_Ability {
    void InitSpecials();
};

static inline SpecialValues* GetSpecialValuesOf(CDAC_Ability* self)
{
    typedef SpecialValues* (*Fn)(CDAC_Ability*);
    void** vtbl = *reinterpret_cast<void***>(self);
    return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self);
}

static inline void* FieldAt(CDAC_Ability* self, size_t off)
{
    return reinterpret_cast<char*>(self) + off;
}

static inline void* LookupSpecial(SpecialValues* sv, const char* name)
{
    uint32_t h = MurmurHash2(name, 0x31415926);
    if (g_bTokenRegistrationEnabled)
        RegisterStringToken(h, name, 0, true);
    int def = -1;
    StringToken tok;
    tok.hash = h;
    tok.name = name;
    return FindSpecial(sv, &tok, &def);
}

void CDAC_Ability_Abaddon_AphoticShield::InitSpecials()
{
    BaseInit();

    if (SpecialValues* sv = GetSpecialValuesOf(this)) {
        if (void* r = LookupSpecial(sv, "duration"))
            SetFloatField(FieldAt(this, 0x538), r);
    }
    if (SpecialValues* sv = GetSpecialValuesOf(this)) {
        if (void* r = LookupSpecial(sv, "damage_absorb"))
            SetFloatField(FieldAt(this, 0x550), r);
    }
    if (SpecialValues* sv = GetSpecialValuesOf(this)) {
        if (void* r = LookupSpecial(sv, "radius"))
            SetFloatField2(FieldAt(this, 0x568), r);
    }
}
