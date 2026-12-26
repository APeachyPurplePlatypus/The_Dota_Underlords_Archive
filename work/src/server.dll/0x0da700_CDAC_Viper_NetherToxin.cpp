// src: RTTI CDAC_Viper_NetherToxin
#include <cstdint>

struct CStringToken {
    uint32_t    m_nHashCode;
    const char* m_pDebugName;
};

struct KVEntry;

extern bool g_bStringTokenRegistration;

uint32_t MurmurHash2(const char* pszKey, uint32_t nSeed);
__declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszName, int nFlags, bool bRegister);
KVEntry* FindKV(void* pKV, CStringToken* pToken, int* pOutIdx);
void ReadSpecialA(void* pDst, KVEntry* pEntry);   // used for "radius"
void ReadSpecialB(void* pDst, KVEntry* pEntry);   // used for "damage" / "duration"

struct CDAC_Ability {
    virtual ~CDAC_Ability();
    void InitBase();
};

struct CDAC_Viper_NetherToxin : CDAC_Ability {
    void LoadSpecialValues();
};

__forceinline KVEntry* LookupSpecial(void* pKV, const char* pszName)
{
    uint32_t h = MurmurHash2(pszName, 0x31415926);
    if (g_bStringTokenRegistration)
        RegisterStringToken(h, pszName, 0, true);

    int idx = -1;
    CStringToken tok;
    tok.m_nHashCode  = h;
    tok.m_pDebugName = pszName;
    return FindKV(pKV, &tok, &idx);
}

__forceinline void* GetSpecialsKV(CDAC_Viper_NetherToxin* self)
{
    typedef void* (*Fn)(void*);
    return (*reinterpret_cast<Fn**>(self))[0x830 / sizeof(void*)](self);
}

void CDAC_Viper_NetherToxin::LoadSpecialValues()
{
    char* base = reinterpret_cast<char*>(this);

    InitBase();

    if (void* kv = GetSpecialsKV(this)) {
        if (KVEntry* e = LookupSpecial(kv, "radius"))
            ReadSpecialA(base + 0x568, e);
    }
    if (void* kv = GetSpecialsKV(this)) {
        if (KVEntry* e = LookupSpecial(kv, "damage"))
            ReadSpecialB(base + 0x550, e);
    }
    if (void* kv = GetSpecialsKV(this)) {
        if (KVEntry* e = LookupSpecial(kv, "duration"))
            ReadSpecialB(base + 0x538, e);
    }
}
