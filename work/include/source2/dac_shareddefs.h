#pragma once
// src: schema source path "game/shared/dac/dac_shareddefs.h"; schema classes DACUnderdlordLoadout (binding server.dll
//      0x113db30), CDACUnderlordPickerOfferingState (0x113d610), DACItemSlot (0x113dbe0); schema atomics
//      "UnderlordID_t", "DACAbilityID_t", "ConstDACItemDefPtrAlias" (class ops server.dll:0x0b8550, 0x0ba1e0, 0x0b82e0).
// Small shared DAC value types. Defaults are the stores of the inline constructors in the class ops (ops 2 / 4).

#include <stddef.h>
#include <stdint.h>

class ISchemaSystemTypeScope; // schemasystem/schemasystem.h
struct DACItemDef;            // dac_definitions.h; RTTI .?AUDACItemDef@@ (host.dll); the schema atomic is "ConstDACItemDefPtrAlias"

// src: schema atomic name (size 8, align 8): the declared type of DACItemSlot::m_pItemDef
typedef const DACItemDef* ConstDACItemDefPtrAlias;

#ifndef DAC_ID_TYPES_DEFINED
#define DAC_ID_TYPES_DEFINED
// Strong integer ids (schema atomics registered by host.dll:0x1ee450.. / server.dll:0x431630..; RTTI of the panorama
// event templates spells them as classes: .?AV?$CUIEvent2@VUnderlordID_t@@V1@@panorama@@). One byte / four bytes,
// zero-initialised by the default constructor.
class UnderlordID_t {
public:
    UnderlordID_t() : m_Value(0) {}
    uint8_t m_Value;
};
static_assert(sizeof(UnderlordID_t) == 1, "UnderlordID_t size");

class DACAbilityID_t {
public:
    DACAbilityID_t() : m_Value(0) {}
    uint32_t m_Value;
};
static_assert(sizeof(DACAbilityID_t) == 4, "DACAbilityID_t size");
#endif

class CKV3TransferLoadContext;
class CKV3TransferSaveContext;

// guess: the misspelling is the shipped schema name
struct DACUnderdlordLoadout {
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // inlined in server.dll:0xc5680. guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // guess: name
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops 0x0b8550 (op 0)

    UnderlordID_t m_Underlord;   // +0x00
    int32_t m_nBuildIndex = -1;  // +0x04
};
static_assert(sizeof(DACUnderdlordLoadout) == 0x08, "DACUnderdlordLoadout size");

struct CDACUnderlordPickerOfferingState {
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // inlined in server.dll:0xc66c0. guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // guess: name
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops 0x0ba1e0 (op 0)

    UnderlordID_t m_unUnderlordID; // +0x00
    uint32_t m_unBuildID = 0;      // +0x04
};
static_assert(sizeof(CDACUnderlordPickerOfferingState) == 0x08, "CDACUnderlordPickerOfferingState size");

struct DACItemSlot {
    void KV3TransferSave(CKV3TransferSaveContext* pContext) const; // inlined in server.dll:0xc6290. guess: name
    void KV3TransferLoad(CKV3TransferLoadContext* pContext); // server.dll:0xb83e0. guess: name
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops 0x0b82e0 (op 0)

    ConstDACItemDefPtrAlias m_pItemDef = nullptr; // +0x00
    int32_t m_nAssignedUnitEntIndex = 0;          // +0x08
};
static_assert(sizeof(DACItemSlot) == 0x10, "DACItemSlot size");
