// src: RTTI CDAC_Modifier_ArcWarden_MagneticFieldAura
// server.dll RVA 0x132d10 (70 bytes, band 65-128, cat=game)
// Fix vs. previous attempt: define the member out-of-class (in-class inline
// virtual definitions get dropped when nothing in the TU references the
// vtable, so the mangled symbol never reached the object file). The vfptr is
// modeled as an explicit data member at 0x000, so the member is declared
// non-virtual to keep the implicit pointer from shifting field offsets; the
// function body codegen is identical either way.

struct CDAC_ValueCollector; // first argument of FUN_be8010, passed through untouched

// src: FUN_0xbe8010 (unattributed)
// Appends one (attribute name, int value) pair to the collector.
void FUN_be8010(CDAC_ValueCollector* pCollector, const char* pName, int nValue);

class CDAC_Modifier_ArcWarden_MagneticFieldAura
{
public:
    void* m_pVFTable;              // 0x000
    int   m_nAttributeValues[526]; // 0x008 .. 0x83F (modifier attribute table)
    int   m_nBonusAttackSpeed;     // 0x840
    int   m_nEvasionChance;        // 0x844

    void GetAuraValues(CDAC_ValueCollector* pCollector);
};

void CDAC_Modifier_ArcWarden_MagneticFieldAura::GetAuraValues(CDAC_ValueCollector* pCollector)
{
    FUN_be8010(pCollector, "bonus_attack_speed", m_nBonusAttackSpeed);
    FUN_be8010(pCollector, "evasion_chance", m_nEvasionChance);
}
