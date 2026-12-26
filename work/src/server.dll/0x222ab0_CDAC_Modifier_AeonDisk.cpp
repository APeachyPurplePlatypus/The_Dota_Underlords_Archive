// src: RTTI CDAC_Modifier_AeonDisk
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_AeonDisk : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "health_bonus"
    float m_844; // +0x844, str "invuln_duration"
    int m_848; // +0x848, str "health_trigger_percentage"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_AeonDisk::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("health_bonus", 0);
    m_844 = pKV->GetFloat("invuln_duration", 0.0f);
    m_848 = pKV->GetInt("health_trigger_percentage", 0);
}
