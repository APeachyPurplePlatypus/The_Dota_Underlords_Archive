#pragma once
// src: schema (work/schemas/client.dll.json: C_BaseToggle sizeof 0x6e8 [0 fields],
//      C_BaseTrigger sizeof 0x6f0 [2 fields])
//      RTTI (.?AVC_BaseToggle@@, .?AVC_BaseTrigger@@ in client.dll)
// Shared standalone base header for Wave 19 C_BaseToggle / C_BaseTrigger subclasses
// (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class C_BaseToggle : public C_BaseModelEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};
static_assert(sizeof(C_BaseToggle) == 0x6e8, "C_BaseToggle size");

struct datamap_t;
class C_BaseTrigger : public C_BaseToggle {
public:
    static datamap_t m_DataMap; // src: client.dll:0x1092460 (the map the recorded data description of C_BaseTrigger fills; named by its entity class info)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    // default initialisers: inline constructor in the schema class ops client.dll:0x308fa0 (word store of 0 at +0x6e8)
    bool m_bDisabled = false;            // +0x06e8
    bool m_bClientSidePredicted = false; // +0x06e9
    uint8_t m_nTriggerAlign[6];  // +0x06ea..+0x06f0
};
static_assert(offsetof(C_BaseTrigger, m_bDisabled) == 0x6e8, "C_BaseTrigger::m_bDisabled");
static_assert(offsetof(C_BaseTrigger, m_bClientSidePredicted) == 0x6e9, "C_BaseTrigger::m_bClientSidePredicted");
static_assert(sizeof(C_BaseTrigger) == 0x6f0, "C_BaseTrigger size");

// src: RTTI .?AVC_TriggerLerpObject@@; schema C_TriggerLerpObject (sizeof 0x6f0, no fields); class ops client.dll:0x309220
class C_TriggerLerpObject : public C_BaseTrigger {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};
static_assert(sizeof(C_TriggerLerpObject) == 0x6f0, "C_TriggerLerpObject size");

// src: RTTI .?AVC_BaseDoor@@; schema C_BaseDoor (sizeof 0x6f0, m_bIsUsable); class ops client.dll:0x2fd960
class C_BaseDoor : public C_BaseToggle {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    bool m_bIsUsable = false; // +0x06e8 (schema; byte store of 0 in the inline constructor)
};
static_assert(offsetof(C_BaseDoor, m_bIsUsable) == 0x6e8, "C_BaseDoor::m_bIsUsable");
static_assert(sizeof(C_BaseDoor) == 0x6f0, "C_BaseDoor size");

// src: RTTI .?AVC_BaseButton@@; schema C_BaseButton (sizeof 0x6f8); class ops client.dll:0x2ff180
class C_BaseButton : public C_BaseToggle {
public:
    static datamap_t m_DataMap; // src: client.dll:0x1090600 (the map the recorded data description of C_BaseButton fills; named by its entity class info)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CHandle<C_BaseModelEntity> m_glowEntity; // +0x06e8 (schema CHandle; -1 in the inline constructor)
    bool m_usable = false;                   // +0x06ec
    CUtlSymbolLarge m_szDisplayText = { nullptr };    // +0x06f0 (schema string_t)
};
static_assert(offsetof(C_BaseButton, m_glowEntity) == 0x6e8, "C_BaseButton::m_glowEntity");
static_assert(offsetof(C_BaseButton, m_szDisplayText) == 0x6f0, "C_BaseButton::m_szDisplayText");
static_assert(sizeof(C_BaseButton) == 0x6f8, "C_BaseButton size");

// src: RTTI .?AVC_ButtonTimed@@; schema C_ButtonTimed (sizeof 0x708, 2 fields); class ops client.dll:0x2ff260
class C_ButtonTimed : public C_BaseButton {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CUtlSymbolLarge m_sUseString = { nullptr };    // +0x06f8
    CUtlSymbolLarge m_sUseSubString = { nullptr }; // +0x0700
};
static_assert(offsetof(C_ButtonTimed, m_sUseString) == 0x6f8, "C_ButtonTimed::m_sUseString");
static_assert(sizeof(C_ButtonTimed) == 0x708, "C_ButtonTimed size");
