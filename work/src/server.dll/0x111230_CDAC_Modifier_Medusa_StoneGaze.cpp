// src: RTTI CDAC_Modifier_Medusa_StoneGaze
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Medusa_StoneGaze : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "radius"
    float m_844; // +0x844, str "vision_cone"
    float m_848; // +0x848, str "duration"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Medusa_StoneGaze::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_848 = pKV->GetFloat("duration", 0.0f);
    m_844 = pKV->GetFloat("vision_cone", 0.0f);
    m_840 = pKV->GetInt("radius", 0);
}
