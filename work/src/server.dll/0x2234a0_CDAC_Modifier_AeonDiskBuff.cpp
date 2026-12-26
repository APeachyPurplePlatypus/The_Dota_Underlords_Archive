// src: RTTI CDAC_Modifier_AeonDiskBuff
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_AeonDiskBuff : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "support_explosive_radius"
    char unk844[0x4];
    int m_848; // +0x848, str "max_damage"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_AeonDiskBuff, m_848) == 0x848, "layout");

void CDAC_Modifier_AeonDiskBuff::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetInt("support_explosive_radius", 0);
    m_848 = pKV->GetInt("max_damage", 0);
}
