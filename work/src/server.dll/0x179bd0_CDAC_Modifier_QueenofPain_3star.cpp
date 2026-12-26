// src: RTTI CDAC_Modifier_QueenofPain_3star + schema CDAC_Modifier (0x840)
// server.dll RVA 0x179bd0 (80 bytes, band 65-128)

#include "../../include/source2/dac_modifier.h"

class KeyValues
{
public:
    // src: FUN_be0a50 — non-virtual lookup, returns int in eax, default in r8d
    int GetInt(const char* pszKey, int nDefault);
};

class CDAC_Modifier_QueenofPain_3star : public CDAC_Modifier
{
public:
    void ParseKeyValues(KeyValues* kv);

    int m_nEvasion; // +0x840
    int m_nRadius;  // +0x844
};
static_assert(offsetof(CDAC_Modifier_QueenofPain_3star, m_nEvasion) == 0x840, "m_nEvasion offset");
static_assert(offsetof(CDAC_Modifier_QueenofPain_3star, m_nRadius) == 0x844, "m_nRadius offset");

void CDAC_Modifier_QueenofPain_3star::ParseKeyValues(KeyValues* kv)
{
    if (kv == nullptr)
        return;

    m_nEvasion = kv->GetInt("evasion", 0);
    m_nRadius = kv->GetInt("radius", 0);
}
