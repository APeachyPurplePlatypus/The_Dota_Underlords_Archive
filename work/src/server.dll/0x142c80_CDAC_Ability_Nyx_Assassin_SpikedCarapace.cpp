// src: RTTI CDAC_Ability_Nyx_Assassin_SpikedCarapace
#include <cstdint>

struct CSpecialValues;

struct CUtlStringToken {
    uint32_t    m_nHashCode;
    const char* m_pDebugName;
};

extern bool g_bTokenRegistrationEnabled;

uint32_t MakeStringToken(const char* pszName, uint32_t nSeed);
__declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszName, int nFlags, bool bRegister);

void* CSpecialValues_Find(CSpecialValues* pValues, const CUtlStringToken* pToken, const int* pDefault);
void  SpecialValue_ReadDuration(void* pDest, void* pEntry);
void  SpecialValue_ReadPercent(void* pDest, void* pEntry);

class CDAC_Ability {
public:
    void OnSpellsLoadedBase();
};

class CDAC_Ability_Nyx_Assassin_SpikedCarapace : public CDAC_Ability {
public:
    void OnSpellsLoaded();
};

typedef CSpecialValues* (*GetSpecialValuesFn)(CDAC_Ability_Nyx_Assassin_SpikedCarapace*);

void CDAC_Ability_Nyx_Assassin_SpikedCarapace::OnSpellsLoaded()
{
    OnSpellsLoadedBase();

    char* self = reinterpret_cast<char*>(this);

    if (CSpecialValues* sv = (*reinterpret_cast<GetSpecialValuesFn*>(*reinterpret_cast<char**>(this) + 0x830))(this)) {
        const char* name = "reflect_duration";
        uint32_t h = MakeStringToken(name, 0x31415926);
        if (g_bTokenRegistrationEnabled)
            RegisterStringToken(h, name, 0, true);
        int def = -1;
        CUtlStringToken tok;
        tok.m_nHashCode = h;
        tok.m_pDebugName = name;
        if (void* r = CSpecialValues_Find(sv, &tok, &def))
            SpecialValue_ReadDuration(self + 0x538, r);
    }

    if (CSpecialValues* sv = (*reinterpret_cast<GetSpecialValuesFn*>(*reinterpret_cast<char**>(this) + 0x830))(this)) {
        const char* name = "stun_duration";
        uint32_t h = MakeStringToken(name, 0x31415926);
        if (g_bTokenRegistrationEnabled)
            RegisterStringToken(h, name, 0, true);
        int def = -1;
        CUtlStringToken tok;
        tok.m_nHashCode = h;
        tok.m_pDebugName = name;
        if (void* r = CSpecialValues_Find(sv, &tok, &def))
            SpecialValue_ReadDuration(self + 0x550, r);
    }

    if (CSpecialValues* sv = (*reinterpret_cast<GetSpecialValuesFn*>(*reinterpret_cast<char**>(this) + 0x830))(this)) {
        const char* name = "damage_taken_reflect_percentage";
        uint32_t h = MakeStringToken(name, 0x31415926);
        if (g_bTokenRegistrationEnabled)
            RegisterStringToken(h, name, 0, true);
        int def = -1;
        CUtlStringToken tok;
        tok.m_nHashCode = h;
        tok.m_pDebugName = name;
        if (void* r = CSpecialValues_Find(sv, &tok, &def))
            SpecialValue_ReadPercent(self + 0x568, r);
    }
}
