// src: RTTI CDAC_Modifier_Bloodthorn_Debuff
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    char m_pBaseState[0x840 - 0];
};


class CDAC_Modifier_Bloodthorn_Debuff : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "target_crit_multiplier"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Bloodthorn_Debuff::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = (float)pKV->GetInt("target_crit_multiplier", 0);
}
