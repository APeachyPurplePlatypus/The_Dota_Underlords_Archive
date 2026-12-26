// src: RTTI CDAC_Ability_Anessix_SummonGolem
// chain server.dll 0x360720 504 B; template gen_special_values.py + vtbl tail (0x728 float, 0x820 bool, 0x708)
#include <cstdint>
struct KeyValues;
struct SpecialValueKey { uint32_t hash; const char* name; };
class CDAC_Ability_Anessix_SummonGolem;
extern bool g_bStringTokenRegistration;
uint32_t MurmurHash2(const char* s, uint32_t seed);
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t h, const char* s, int, bool);
const void* FindSpecialValue(KeyValues* kv, const SpecialValueKey* key, int* outIndex);
void BaseLoadSpecialValues_bdf690(CDAC_Ability_Anessix_SummonGolem* self, void* arg);
void AssignSpecialValue_20f080(void* dst, const void* src);
void AssignSpecialValue_20f210(void* dst, const void* src);
class CDAC_Ability_Anessix_SummonGolem { public: void LoadSpecialValues(void* arg); };
static void** VT(CDAC_Ability_Anessix_SummonGolem* p) { return *reinterpret_cast<void***>(p); }

static KeyValues* GetAbilityKeyValues(CDAC_Ability_Anessix_SummonGolem* self) { using Fn = KeyValues* (*)(CDAC_Ability_Anessix_SummonGolem*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Ability_Anessix_SummonGolem* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
static const void* LookupSpecial(KeyValues* kv, const char* name) {
    uint32_t h = MurmurHash2(name, 0x31415926);
    if (g_bStringTokenRegistration) RegisterStringToken(h, name, 0, true);
    int idx = -1; SpecialValueKey key; key.hash = h; key.name = name;
    return FindSpecialValue(kv, &key, &idx);
}
void CDAC_Ability_Anessix_SummonGolem::LoadSpecialValues(void* arg) {
    if (KeyValues* kv = GetAbilityKeyValues(this)) {
        if (const void* v = LookupSpecial(kv, "stun_duration"))
            AssignSpecialValue_20f080(FieldAt(this, 0x550), v);
    }
    if (KeyValues* kv = GetAbilityKeyValues(this)) {
        if (const void* v = LookupSpecial(kv, "range"))
            AssignSpecialValue_20f210(FieldAt(this, 0x568), v);
    }
    if (KeyValues* kv = GetAbilityKeyValues(this)) {
        if (const void* v = LookupSpecial(kv, "summonID"))
            AssignSpecialValue_20f210(FieldAt(this, 0x538), v);
    }
    BaseLoadSpecialValues_bdf690(this, arg);
    float f = reinterpret_cast<float (*)(CDAC_Ability_Anessix_SummonGolem*, int)>(VT(this)[0x728 / 8])(this, -1);
    if (!reinterpret_cast<bool (*)(CDAC_Ability_Anessix_SummonGolem*)>(VT(this)[0x820 / 8])(this))
        f *= 0.5f;
    reinterpret_cast<void (*)(CDAC_Ability_Anessix_SummonGolem*, float)>(VT(this)[0x708 / 8])(this, f);
}
