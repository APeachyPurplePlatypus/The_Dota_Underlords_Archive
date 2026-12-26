// src: RTTI CFuncElectrifiedVolume (vtable slots 215/216 override CFuncBrush::TurnOff/TurnOn, server.dll:0xf51ac8,
//      CFuncBrush vtable server.dll:0xf52258); schema CFuncBrush (sizeof 0x658, base CBaseModelEntity),
//      CFuncElectrifiedVolume (base CFuncBrush)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// m_fFlags is a CBaseEntity network variable changed through the inline AddFlag/RemoveFlag
// (include/w166_base_entity_netvars.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w166_base_entity_netvars.h"

class CFuncBrush : public CBaseModelEntity {
public:
    typedef CFuncBrush ThisClass;

    void TurnOff(); // vtable slot 215 (server.dll:0x893870)
    void TurnOn();  // vtable slot 216 (server.dll:0x8939a0)

    int32_t m_iSolidity;               // src: schema +0x638 (BrushSolidities_e)
    int32_t m_iDisabled;               // src: schema +0x63c
    bool m_bSolidBsp;                  // src: schema +0x640
    CUtlSymbolLarge m_iszExcludedClass; // src: schema +0x648
    bool m_bInvertExclusion;           // src: schema +0x650
    bool m_bScriptedMovement;          // src: schema +0x651
};
static_assert(offsetof(CFuncBrush, m_iDisabled) == 0x63c, "CFuncBrush::m_iDisabled");
static_assert(offsetof(CFuncBrush, m_iszExcludedClass) == 0x648, "CFuncBrush::m_iszExcludedClass");
static_assert(sizeof(CFuncBrush) == 0x658, "CFuncBrush size");



class CFuncElectrifiedVolume : public CFuncBrush {
public:
    typedef CFuncElectrifiedVolume ThisClass;

    void TurnOff();      // vtable slot 215
    void TurnOn();       // vtable slot 216
    void FUN_008944c0(); // src: server.dll:0x8944c0 (called last by TurnOff; name unknown)

    CUtlSymbolLarge m_EffectName; // src: schema +0x658
};
static_assert(offsetof(CFuncElectrifiedVolume, m_EffectName) == 0x658, "CFuncElectrifiedVolume::m_EffectName");

// server.dll:0x895510 (116 B)
void CFuncElectrifiedVolume::TurnOn() {
    CFuncBrush::TurnOn();
    RemoveFlag(1u << 22); // m_fFlags bit 22 (flag name unknown)
    m_iDisabled = 0;
}

// server.dll:0x895590 (123 B)
void CFuncElectrifiedVolume::TurnOff() {
    CFuncBrush::TurnOff();
    AddFlag(1u << 22);
    m_iDisabled = 1;
    FUN_008944c0();
}
