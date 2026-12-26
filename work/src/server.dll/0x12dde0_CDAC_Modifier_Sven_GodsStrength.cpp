// src: RTTI CDAC_Modifier_Sven_GodsStrength
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

extern float g_f840; // shipped .data constant
extern float g_f844; // shipped .data constant
class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Sven_GodsStrength : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "bonus_damage_from_cast"
    int m_844; // +0x844, str "bonus_damage_from_ace"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Sven_GodsStrength::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("bonus_damage_from_cast", m_840);
    m_844 = pKV->GetInt("bonus_damage_from_ace", m_844);
}
