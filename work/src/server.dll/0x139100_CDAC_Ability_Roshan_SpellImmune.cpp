// src: RTTI CDAC_Ability_Roshan_SpellImmune
#include <cstdint>

struct CUtlStringToken
{
    uint32_t    m_nHashCode;
    const char* m_pDebugName;
};

__declspec(dllimport) void RegisterStringToken(uint32_t hash, const char* name, int flags, bool bRegister);

uint32_t MurmurHash2(const char* str, uint32_t seed);
void*    KV_FindKey(void* kv, CUtlStringToken* token, int* pFoundIndex);
void     KV_Assign(void* dest, void* src);
void     CDAC_Ability_BaseInit(void* self);

extern bool g_bStringTokenDebug;

class CDAC_Ability_Roshan_SpellImmune
{
public:
    void LoadSpecialValues();
};

void CDAC_Ability_Roshan_SpellImmune::LoadSpecialValues()
{
    typedef void* (*GetKVFn)(void*);
    char* self = reinterpret_cast<char*>(this);

    CDAC_Ability_BaseInit(this);

    // m_Cooldown @ +0x550
    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this))
    {
        const char* name = "cooldown";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenDebug)
            RegisterStringToken(h, name, 0, true);

        int found = -1;
        CUtlStringToken tok;
        tok.m_nHashCode = h;
        tok.m_pDebugName = name;
        if (void* r = KV_FindKey(kv, &tok, &found))
            KV_Assign(self + 0x550, r);
    }

    // m_MagicImmuneDuration @ +0x538
    if (void* kv = reinterpret_cast<GetKVFn>((*reinterpret_cast<void***>(this))[0x830 / sizeof(void*)])(this))
    {
        const char* name = "magic_immune_duration";
        uint32_t h = MurmurHash2(name, 0x31415926);
        if (g_bStringTokenDebug)
            RegisterStringToken(h, name, 0, true);

        int found = -1;
        CUtlStringToken tok;
        tok.m_nHashCode = h;
        tok.m_pDebugName = name;
        if (void* r = KV_FindKey(kv, &tok, &found))
            KV_Assign(self + 0x538, r);
    }
}
