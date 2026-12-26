// src: RTTI CDAC_NaturesProphet_Summon
#include <cstdint>

struct KVObj;

struct KVKey {
    uint32_t    hash;
    const char* name;
};

extern bool g_bStringTokenRegister;

uint32_t MurmurHash2(const char* s, uint32_t seed);
__declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* name, int a, bool b);
void* KVFindMember(KVObj* kv, KVKey* key, int* def);
void  KVAssign(void* dst, void* src);

class CDAC_Ability {
public:
    void OnPrecache(void* ctx);
};

class CDAC_NaturesProphet_Summon : public CDAC_Ability {
public:
    void OnPrecache(void* ctx);
};

typedef KVObj* (*GetKVFn)(void*);

static inline KVObj* CallGetKeyValues(void* self)
{
    return (*reinterpret_cast<GetKVFn**>(self))[0x830 / sizeof(void*)](self);
}

void CDAC_NaturesProphet_Summon::OnPrecache(void* ctx)
{
    if (KVObj* kv = CallGetKeyValues(this)) {
        const char* name = "summonID";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegister)
            RegisterStringToken(h, name, 0, true);
        int def = -1;
        KVKey key;
        key.hash = h;
        key.name = name;
        if (void* v = KVFindMember(kv, &key, &def))
            KVAssign(reinterpret_cast<char*>(this) + 0x538, v);
    }
    if (KVObj* kv = CallGetKeyValues(this)) {
        const char* name = "summon_in_backline";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenRegister)
            RegisterStringToken(h, name, 0, true);
        int def = -1;
        KVKey key;
        key.hash = h;
        key.name = name;
        if (void* v = KVFindMember(kv, &key, &def))
            KVAssign(reinterpret_cast<char*>(this) + 0x550, v);
    }
    CDAC_Ability::OnPrecache(ctx);
}
