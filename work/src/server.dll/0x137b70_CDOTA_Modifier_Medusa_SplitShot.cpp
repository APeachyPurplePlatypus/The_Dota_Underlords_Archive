// src: RTTI CDOTA_Modifier_Medusa_SplitShot
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDOTA_Modifier_Medusa_SplitShot : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "damage_modifier"
    int m_844; // +0x844, str "range"
    int m_848; // +0x848, str "extra_shots"

    void OnCreated(KeyValues* pKV);
};

void CDOTA_Modifier_Medusa_SplitShot::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("damage_modifier", 0);
    m_844 = pKV->GetInt("range", 0);
    m_848 = pKV->GetInt("extra_shots", 0);
}
