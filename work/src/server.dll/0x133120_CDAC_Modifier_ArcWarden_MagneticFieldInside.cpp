// src: RTTI CDAC_Modifier_ArcWarden_MagneticFieldInside
// callee 0xBE0A50 is unattributed in server.dll (KV-value lookup helper); placeholder per project rules
int FUN_0xBE0A50(void *pOwner, const char *pName, int nDefault);

class CDAC_Modifier_ArcWarden_MagneticFieldInside
{
public:
    virtual void OnCreated(void *pOwner);

    // modifier body occupies 0x000..0x83F (base-class range, elided);
    // the KV block lives at +0x800..+0x847 per the disassembly
    alignas(2048) int m_unkAnchor0x800;      // +0x800 (unknown base-region field)
    alignas(64) int m_nBonusAttackSpeed;     // +0x840
    int m_nEvasionChance;                    // +0x844
};

void CDAC_Modifier_ArcWarden_MagneticFieldInside::OnCreated(void *pOwner)
{
    m_nBonusAttackSpeed = FUN_0xBE0A50(pOwner, "bonus_attack_speed", 0);
    m_nEvasionChance    = FUN_0xBE0A50(pOwner, "evasion_chance", 0);
}
