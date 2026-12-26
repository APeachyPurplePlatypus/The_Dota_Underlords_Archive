// src: RTTI CDAC_Modifier_Nyx_Assassin_SpikedCarapace
// server.dll RVA 0x1431d0 (77 bytes) — reads the modifier's tunables from ability keyvalues.

class CDAC_KeyValues {
public:
    float GetFloat(const char* pName, float flDefault);
    int   GetInt(const char* pName, int nDefault);
};

class CDAC_Modifier {
public:
    char m_inherited[0x840]; // inherited CDAC_Modifier state (vtable + fields), reconstructed elsewhere
};

class CDAC_Modifier_Nyx_Assassin_SpikedCarapace : public CDAC_Modifier {
public:
    void OnCreated(CDAC_KeyValues* pkv);

    float m_flStunDuration;     // +0x840 (movss store)
    int   m_nReflectPercentage; // +0x844 (dword store)
};

void CDAC_Modifier_Nyx_Assassin_SpikedCarapace::OnCreated(CDAC_KeyValues* pkv)
{
    m_flStunDuration = pkv->GetFloat("stun_duration", 0.0f);
    m_nReflectPercentage = pkv->GetInt("damage_taken_reflect_percentage", 0);
}
