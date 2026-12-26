#pragma once
// src: RTTI .?AVCDAC_Modifier_Synergy@@ (intermediate base of the CDAC_Modifier_Synergy_* classes; base CDAC_Modifier).
// Every synergy OnCreated (e.g. server.dll 0x340cb0 CDAC_Modifier_Synergy_Brutal) reads "synergy_keyword" with the
// KeyValues int getter (0xbe0a50) into +0x848, passes it to g_pDACGameConfigGM vtable slot 29 and stores the result at
// +0x840; derived members start at +0x850 (w215/w216 drafts of Brutal, Elf_Buff, Knight_Buff, SpiritBrother,
// DemonHunter agree). Owner: worker i2 (append only; re-verify includers before changing a declaration).
#include <stdint.h>
#include "../../../include/source2/dac_modifier.h"

struct DAC_SynergyData_t; // RTTI .?AUDAC_SynergyData_t@@ (host.dll); layout in work/include/source2/dac_definitions.h

class CDAC_Modifier_Synergy : public CDAC_Modifier {
public:
    const DAC_SynergyData_t* m_pSynergyData; // +0x840 guess: name. Synergy definition returned by g_pDACGameConfigGM slot 29
                               //        (FindSynergyDefinition) for the keyword; its +0x30 KeyValues3 holds the per-level values
    int32_t m_nSynergyKeyword; // +0x848 str "synergy_keyword"
};
static_assert(offsetof(CDAC_Modifier_Synergy, m_pSynergyData) == 0x840, "CDAC_Modifier_Synergy::m_pSynergyData");
static_assert(offsetof(CDAC_Modifier_Synergy, m_nSynergyKeyword) == 0x848, "CDAC_Modifier_Synergy::m_nSynergyKeyword");
static_assert(sizeof(CDAC_Modifier_Synergy) == 0x850, "CDAC_Modifier_Synergy size");
