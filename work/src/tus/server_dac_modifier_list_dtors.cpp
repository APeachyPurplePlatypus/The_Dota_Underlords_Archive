// src: RTTI of each class (vtable slot 1 = the address given); size of the object from the sized delete, offset of the list from the code.
//      18 modifiers without a destructor of their own: one list to free, then ~CDAC_Modifier (server.dll:0x2a2b70).
//      The compiler emits the destructor with the vtable, which CreateNewModifier of the class's factory refers to. The factories are functions of
//      the module (addresses at the end), but not recorded from here: CDAC_Modifier() is only declared, so they have other code.
// Unproven references: 1 of 4 in each, ~CDAC_Modifier (0x2a2b70): it matches, but the record of that name is only masked.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the module calls the sized operator delete 0xb7f090
#include "source2/modifier_factory_isinstance.h"
#include "source2/tier0_memalloc.h"

// ??_G server.dll:0x1f7e70
class CDAC_Modifier_Granny_Lizard_Bazooka : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x20]; // +0x840
    CUtlVector<int32_t> m_vecUnknown860; // +0x860 guess: element type (without destructor)
    uint8_t m_unknown878[0x28]; // +0x878
};
static_assert(sizeof(CDAC_Modifier_Granny_Lizard_Bazooka) == 0x8a0, "CDAC_Modifier_Granny_Lizard_Bazooka size");

// ??_G server.dll:0x1f7ff0 (5 vtables: also CDAC_Modifier_Luna_Eclipse, CDAC_Modifier_NaturesProphet_WrathOfNature, CDAC_Modifier_Skadi and others)
class CDAC_Modifier_Gyrocopter_Call_Down : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x30]; // +0x840
    CUtlVector<int32_t> m_vecUnknown870; // +0x870 guess: element type (without destructor)
};
static_assert(sizeof(CDAC_Modifier_Gyrocopter_Call_Down) == 0x888, "CDAC_Modifier_Gyrocopter_Call_Down size");

// ??_G server.dll:0x1f8260
class CDAC_Modifier_Wisp_Tether : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x10]; // +0x840
    CUtlVector<int32_t> m_vecUnknown850; // +0x850 guess: element type (without destructor)
    uint8_t m_unknown868[0x30]; // +0x868
};
static_assert(sizeof(CDAC_Modifier_Wisp_Tether) == 0x898, "CDAC_Modifier_Wisp_Tether size");

// ??_G server.dll:0x1f8550 (9 vtables: also CDAC_Modifier_Nyx_Assassin_SpikedCarapace, CDAC_Modifier_Bloodthorn_Debuff, CDAC_Modifier_BloodthornOld_Debuff and others)
class CDAC_Modifier_SandKing_CausticFinale_Self : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x8]; // +0x840
    CUtlVector<int32_t> m_vecUnknown848; // +0x848 guess: element type (without destructor)
};
static_assert(sizeof(CDAC_Modifier_SandKing_CausticFinale_Self) == 0x860, "CDAC_Modifier_SandKing_CausticFinale_Self size");

// ??_G server.dll:0x1f8610 (3 vtables: also DAC_Modifier_MaelstromChainOld, CDAC_Modifier_SkadiOLD)
class CDAC_Modifier_FacelessVoid_Chronocube : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x18]; // +0x840
    CUtlVector<int32_t> m_vecUnknown858; // +0x858 guess: element type (without destructor)
};
static_assert(sizeof(CDAC_Modifier_FacelessVoid_Chronocube) == 0x870, "CDAC_Modifier_FacelessVoid_Chronocube size");

// ??_G server.dll:0x1f86d0
class CDAC_Modifier_FacelessVoid_TimeWalk_Tracker : public CDAC_Modifier {
public:
    CUtlVector<int32_t> m_vecUnknown840; // +0x840 guess: element type (without destructor)
};
static_assert(sizeof(CDAC_Modifier_FacelessVoid_TimeWalk_Tracker) == 0x858, "CDAC_Modifier_FacelessVoid_TimeWalk_Tracker size");

// ??_G server.dll:0x1f8790
class CDOTA_Modifier_Medusa_SplitShot : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x10]; // +0x840
    CUtlVector<int32_t> m_vecUnknown850; // +0x850 guess: element type (without destructor)
    uint8_t m_unknown868[0x20]; // +0x868
};
static_assert(sizeof(CDOTA_Modifier_Medusa_SplitShot) == 0x888, "CDOTA_Modifier_Medusa_SplitShot size");

// ??_G server.dll:0x1f8c30
class CDAC_Modifier_Tusk_WalrusPunch : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x20]; // +0x840
    CUtlVector<int32_t> m_vecUnknown860; // +0x860 guess: element type (without destructor)
    uint8_t m_unknown878[0x8]; // +0x878
};
static_assert(sizeof(CDAC_Modifier_Tusk_WalrusPunch) == 0x880, "CDAC_Modifier_Tusk_WalrusPunch size");

// ??_G server.dll:0x1f8cf0 (5 vtables: also CDAC_Modifier_Medusa_StoneGaze, CDAC_Modifier_CraniumBasher, CDAC_Modifier_Synergy_Vigilant and others)
class CDAC_Modifier_Tidehunter_RavageThinker : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x20]; // +0x840
    CUtlVector<int32_t> m_vecUnknown860; // +0x860 guess: element type (without destructor)
};
static_assert(sizeof(CDAC_Modifier_Tidehunter_RavageThinker) == 0x878, "CDAC_Modifier_Tidehunter_RavageThinker size");

// ??_G server.dll:0x1f8db0
class CDAC_Modifier_Razor_PlasmaField : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x18]; // +0x840
    CUtlVector<int32_t> m_vecUnknown858; // +0x858 guess: element type (without destructor)
    uint8_t m_unknown870[0x10]; // +0x870
};
static_assert(sizeof(CDAC_Modifier_Razor_PlasmaField) == 0x880, "CDAC_Modifier_Razor_PlasmaField size");

// ??_G server.dll:0x26ab20
class CDAC_Modifier_ForceStaff_Push : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x40]; // +0x840
    CUtlVector<int32_t> m_vecUnknown880; // +0x880 guess: element type (without destructor)
    uint8_t m_unknown898[0x18]; // +0x898
};
static_assert(sizeof(CDAC_Modifier_ForceStaff_Push) == 0x8b0, "CDAC_Modifier_ForceStaff_Push size");

// ??_G server.dll:0x26abe0 (2 vtables: also CDAC_Modifier_ShivasGuard_Blast)
class CDAC_Modifier_Shivas_Guard_Old_Blast : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x8]; // +0x840
    CUtlVector<int32_t> m_vecUnknown848; // +0x848 guess: element type (without destructor)
    uint8_t m_unknown860[0x18]; // +0x860
};
static_assert(sizeof(CDAC_Modifier_Shivas_Guard_Old_Blast) == 0x878, "CDAC_Modifier_Shivas_Guard_Old_Blast size");

// ??_G server.dll:0x26aca0
class CDAC_Modifier_Shaman_Conversion : public CDAC_Modifier {
public:
    CUtlVector<int32_t> m_vecUnknown840; // +0x840 guess: element type (without destructor)
    uint8_t m_unknown858[0x8]; // +0x858
};
static_assert(sizeof(CDAC_Modifier_Shaman_Conversion) == 0x860, "CDAC_Modifier_Shaman_Conversion size");

// ??_G server.dll:0x3771e0
class CDAC_Modifier_Synergy_Swordsman : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x10]; // +0x840
    CUtlVector<int32_t> m_vecUnknown850; // +0x850 guess: element type (without destructor)
    uint8_t m_unknown868[0x8]; // +0x868
};
static_assert(sizeof(CDAC_Modifier_Synergy_Swordsman) == 0x870, "CDAC_Modifier_Synergy_Swordsman size");

// ??_G server.dll:0x377a60
class CDAC_Modifier_DeathProphet_Exorcism : public CDAC_Modifier {
public:
    CUtlVector<int32_t> m_vecUnknown840; // +0x840 guess: element type (without destructor)
    uint8_t m_unknown858[0x40]; // +0x858
};
static_assert(sizeof(CDAC_Modifier_DeathProphet_Exorcism) == 0x898, "CDAC_Modifier_DeathProphet_Exorcism size");

// ??_G server.dll:0x377b20 (17 vtables: also CDAC_Modifier_Synergy_Savage, CDAC_Modifier_Synergy_MegaDemon, CDAC_Modifier_Synergy_Naga and others)
class CDAC_Modifier_Synergy_Beast : public CDAC_Modifier {
public:
    uint8_t m_unknown840[0x10]; // +0x840
    CUtlVector<int32_t> m_vecUnknown850; // +0x850 guess: element type (without destructor)
};
static_assert(sizeof(CDAC_Modifier_Synergy_Beast) == 0x868, "CDAC_Modifier_Synergy_Beast size");

// ??_G server.dll:0x3a3050
class CDAC_Modifier_Jull_HappyHour : public CDAC_Modifier {
public:
    CUtlVector<int32_t> m_vecUnknown840; // +0x840 guess: element type (without destructor)
    uint8_t m_unknown858[0x18]; // +0x858
};
static_assert(sizeof(CDAC_Modifier_Jull_HappyHour) == 0x870, "CDAC_Modifier_Jull_HappyHour size");

// ??_G server.dll:0x3a3110
class CDAC_Modifier_Enno_EscapeArtist : public CDAC_Modifier {
public:
    CUtlVector<int32_t> m_vecUnknown840; // +0x840 guess: element type (without destructor)
    uint8_t m_unknown858[0x10]; // +0x858
};
static_assert(sizeof(CDAC_Modifier_Enno_EscapeArtist) == 0x868, "CDAC_Modifier_Enno_EscapeArtist size");

template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Granny_Lizard_Bazooka>::CreateNewModifier(); // CreateNewModifier server.dll:0x1e1310
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Gyrocopter_Call_Down>::CreateNewModifier(); // CreateNewModifier server.dll:0x1eee50
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Wisp_Tether>::CreateNewModifier(); // CreateNewModifier server.dll:0x1e30c0
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_SandKing_CausticFinale_Self>::CreateNewModifier(); // CreateNewModifier server.dll:0x1e7280
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_FacelessVoid_Chronocube>::CreateNewModifier(); // CreateNewModifier server.dll:0x1e68d0
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_FacelessVoid_TimeWalk_Tracker>::CreateNewModifier(); // CreateNewModifier server.dll:0x1e6b80
template CDAC_Modifier* CModifierFactory<CDOTA_Modifier_Medusa_SplitShot>::CreateNewModifier(); // CreateNewModifier server.dll:0x1e6f60
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Tusk_WalrusPunch>::CreateNewModifier(); // CreateNewModifier server.dll:0x1e9d80
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Tidehunter_RavageThinker>::CreateNewModifier(); // CreateNewModifier server.dll:0x1ecab0
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Razor_PlasmaField>::CreateNewModifier(); // CreateNewModifier server.dll:0x1ec810
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_ForceStaff_Push>::CreateNewModifier(); // CreateNewModifier server.dll:0x261860
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Shivas_Guard_Old_Blast>::CreateNewModifier(); // CreateNewModifier server.dll:0x264990
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Shaman_Conversion>::CreateNewModifier(); // CreateNewModifier server.dll:0x2671e0
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Synergy_Swordsman>::CreateNewModifier(); // CreateNewModifier server.dll:0x3679b0
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_DeathProphet_Exorcism>::CreateNewModifier(); // CreateNewModifier server.dll:0x371ae0
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Synergy_Beast>::CreateNewModifier(); // CreateNewModifier server.dll:0x36b7d0
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Jull_HappyHour>::CreateNewModifier(); // CreateNewModifier server.dll:0x39f890
template CDAC_Modifier* CModifierFactory<CDAC_Modifier_Enno_EscapeArtist>::CreateNewModifier(); // CreateNewModifier server.dll:0x3a2990
