// src: RTTI CDAC_Axe_BerserkersCall
#include <cstdint>

struct SpecialValueKey {
    uint32_t    hash;
    const char* name;
};

struct SpecialValueSlot {
    void* a;
    void* b;
    void* c;
};

unsigned MurmurHash2LowerCase(const char* s, unsigned seed);
extern bool g_bStringTokenRegistration;
__declspec(dllimport) void RegisterStringToken(unsigned hash, const char* str, int a, bool b);

void* FindSpecialValue(void* kv, SpecialValueKey* key, int* defaultIdx);
void  AssignFloatSpecial(SpecialValueSlot* dst, void* src);
void  AssignIntSpecial(SpecialValueSlot* dst, void* src);

class CDAC_Ability {
public:
    void BaseInit();
};

class CDAC_Axe_BerserkersCall : public CDAC_Ability {
public:
    void LoadSpecialValues();
};

static inline unsigned Tok(const char* s)
{
    unsigned h = MurmurHash2LowerCase(s, 0x31415926);
    if (g_bStringTokenRegistration)
        RegisterStringToken(h, s, 0, true);
    return h;
}

void CDAC_Axe_BerserkersCall::LoadSpecialValues()
{
    typedef void* (*GetSpecialFn)(CDAC_Axe_BerserkersCall*);
    char* self = reinterpret_cast<char*>(this);

    BaseInit();

    if (void* kv = (*reinterpret_cast<GetSpecialFn*>(*reinterpret_cast<char**>(this) + 0x830))(this)) {
        const char* n = "bonus_armor";
        unsigned h = Tok(n);
        int def = -1;
        SpecialValueKey k = { h, n };
        if (void* r = FindSpecialValue(kv, &k, &def))
            AssignFloatSpecial(reinterpret_cast<SpecialValueSlot*>(self + 0x538), r);
    }
    if (void* kv = (*reinterpret_cast<GetSpecialFn*>(*reinterpret_cast<char**>(this) + 0x830))(this)) {
        const char* n = "duration";
        unsigned h = Tok(n);
        int def = -1;
        SpecialValueKey k = { h, n };
        if (void* r = FindSpecialValue(kv, &k, &def))
            AssignIntSpecial(reinterpret_cast<SpecialValueSlot*>(self + 0x550), r);
    }
    if (void* kv = (*reinterpret_cast<GetSpecialFn*>(*reinterpret_cast<char**>(this) + 0x830))(this)) {
        const char* n = "radius";
        unsigned h = Tok(n);
        int def = -1;
        SpecialValueKey k = { h, n };
        if (void* r = FindSpecialValue(kv, &k, &def))
            AssignFloatSpecial(reinterpret_cast<SpecialValueSlot*>(self + 0x568), r);
    }
}
