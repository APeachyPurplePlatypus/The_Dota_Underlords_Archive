#pragma once
// src: host.dll:0x1b4ee0 (DACPuzzle_ParseItems, 460 B);
//      host.dll:0x1b50b0 (DACPuzzle_ParseSingleUnit: str "name", "level", "item", "initial_position", "underlord_build");
//      str "Unknown item '%s' specified when loading puzzle\n" @ host.dll:0x33b5b0.
// Reconstructed Source 2 header: dac_puzzle_setup.h (reads frozen tier1/kv3.h & tier1/utlvector.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "tier1/kv3.h"
#include "tier1/utlvector.h"

extern "C" {
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int nChannelID, LoggingSeverity_t eSeverity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log
}

extern int g_nDACPuzzleLogChannel; // src: host.dll:0x3b5b48

class IDACGameDefsLookup {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void* FindItemByName(const char* pszName); // slot 19 (+0x98)
};
extern IDACGameDefsLookup* g_pDACGameDefsLookup; // src: host.dll:0x3b5908

struct DACPuzzleModifierParam {
    const char* m_pszKey;   // +0x00
    const char* m_pszValue; // +0x08
};
static_assert(sizeof(DACPuzzleModifierParam) == 0x10, "DACPuzzleModifierParam size");

struct DACPuzzleModifierEntry {
    const char* m_pszName;                           // +0x00
    uint64_t m_nFlags;                               // +0x08
    CUtlVector<DACPuzzleModifierParam> m_vecParams;  // +0x10..+0x27
};
static_assert(offsetof(DACPuzzleModifierEntry, m_vecParams) == 0x10, "DACPuzzleModifierEntry::m_vecParams offset");
static_assert(sizeof(DACPuzzleModifierEntry) == 0x28, "DACPuzzleModifierEntry size");

struct DACPuzzleUnitEntry {
    void* m_pUnitDef;         // +0x00 (str "name" @ host.dll:0x1b50d5)
    uint8_t m_nLevel;         // +0x08 (str "level" @ host.dll:0x1b511d)
    void* m_pItemDef;         // +0x10 (str "item" @ host.dll:0x1b5164)
    int32_t m_nInitialX;      // +0x18 (str "initial_position" @ host.dll:0x1b51ce)
    int32_t m_nInitialY;      // +0x1c (str "initial_position" @ host.dll:0x1b52bb)
    int32_t m_nUnderlordBuild; // +0x20 (str "underlord_build" @ host.dll:0x1b533f)
};
static_assert(offsetof(DACPuzzleUnitEntry, m_pItemDef) == 0x10, "DACPuzzleUnitEntry::m_pItemDef offset");
static_assert(offsetof(DACPuzzleUnitEntry, m_nInitialX) == 0x18, "DACPuzzleUnitEntry::m_nInitialX offset");
static_assert(sizeof(DACPuzzleUnitEntry) == 0x28, "DACPuzzleUnitEntry size");

struct DACPuzzleBoardSetup {
    CUtlVector<void*> m_vecItems;                 // +0x00
    CUtlVector<DACPuzzleUnitEntry> m_vecUnits;    // +0x18
    CUtlVector<DACPuzzleModifierEntry> m_vecMods; // +0x30
};
static_assert(sizeof(DACPuzzleBoardSetup) == 0x48, "DACPuzzleBoardSetup size");

DACPuzzleBoardSetup* DACPuzzle_ParseItems(KeyValues3* pKV); // src: host.dll:0x1b4ee0 (460 B)
