// src: RTTI CDAC_Modifier_Razor_StaticLink
// server.dll RVA 0x1716a0 (80 bytes, band 65-128)

// CDAC_Modifier base class: fields in offsets 0x000-0x83F are reconstructed in
// their own units and stay opaque here so derived fields land at real offsets.
struct CDAC_Modifier {
    unsigned char m_BaseFields[0x840];
};

// src: FUN_be0a50 (unattributed callee at 0xbe0a50; rcx=KV object, rdx=key, r8d=default int)
class CDAC_ModifierKV {
public:
    int GetInt(const char* pKey, int nDefault);
};

class CDAC_Modifier_Razor_StaticLink : public CDAC_Modifier {
public:
    int m_nMaxStacks; // +0x840, kv "max_stacks"
    int m_nStolenDmg; // +0x844, kv "stolen_dmg"

    void OnCreated(CDAC_ModifierKV* pKV);
};

void CDAC_Modifier_Razor_StaticLink::OnCreated(CDAC_ModifierKV* pKV)
{
    if (pKV == nullptr)
        return;

    m_nMaxStacks = pKV->GetInt("max_stacks", 0);
    m_nStolenDmg = pKV->GetInt("stolen_dmg", 0);
}
