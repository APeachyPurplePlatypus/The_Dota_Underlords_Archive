// src: RTTI CDAC_Modifier_Shadow_Fiend_3star
// server.dll RVA 0x17bba0, 75 bytes — reads two ints from the modifier's
// custom KV block into fixed fields (Requiem radius / armor reduction).

// Unattributed callee at server.dll+0xbe0a50; called as
// rcx=kv, rdx=name, r8d=default, returns int in eax.
class CDAC_KV {
public:
    int GetInt(const char *pName, int nDefault);
};

class CDAC_Modifier {
public:
    virtual ~CDAC_Modifier() {}   // vfptr @ 0x000
    void *m_pOwner;               // 0x008
    void *m_pCaster;              // 0x010
    int m_iStackCount;            // 0x018
    float m_flCachedStats[521];   // 0x01C .. 0x840 (cached per-attribute block)
};

class CDAC_Modifier_Shadow_Fiend_3star : public CDAC_Modifier {
public:
    int m_iArmorReduction;        // 0x840
    int m_iRadius;                // 0x844

    void InitFromKV(CDAC_KV *pKV);
};

void CDAC_Modifier_Shadow_Fiend_3star::InitFromKV(CDAC_KV *pKV)
{
    m_iArmorReduction = pKV->GetInt("armor_reduction", 0);
    m_iRadius = pKV->GetInt("radius", 0);
}
