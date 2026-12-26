#pragma once
// The interactions of a hand attachment or a held prop.
// src: schema interactions_data_t (0x70) and prevent_interaction_t (0x10), the same in server.dll and client.dll; data descriptions
//      server.dll:0x818710, 0x06ac00; RTTI CUtlVectorDataOps<CUtlVector<X>>. The constructor values are the ones of the vector growth
//      (server.dll:0x827600, 0x8274a0; client.dll:0x853330, 0x8531d0) and of the schema class ops (client.dll:0x846930).
#include <stddef.h>
#include <stdint.h>

#include "tier1_containers.h"

class CBaseEntity;
class CSchemaClassBinding;
class ISchemaSystemTypeScope;
struct datamap_t;

struct interactions_data_t {
    static datamap_t m_DataMap;
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops (op 0)

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    int32_t m_iInteractionType = -1;                   // +0x08
    CUtlSymbolLarge m_pszSelfClassname;                // +0x10
    CUtlSymbolLarge m_pszOtherClassname;               // +0x18
    CUtlSymbolLarge m_pszSelfAttachmentStart;          // +0x20
    CUtlSymbolLarge m_pszSelfAttachmentStartAlternate; // +0x28
    CUtlSymbolLarge m_pszSelfAttachmentAdvance;        // +0x30
    CUtlSymbolLarge m_pszSelfAttachmentRetreat;        // +0x38
    bool m_bSelfMustBeHeld = false;                    // +0x40
    bool m_bReleaseSelfOnSuccess = false;              // +0x41
    CUtlSymbolLarge m_pszOtherAttachmentStart;         // +0x48
    CUtlSymbolLarge m_pszOtherAttachmentStartAlternate; // +0x50
    CUtlSymbolLarge m_pszOtherAttachmentAdvance;       // +0x58
    CUtlSymbolLarge m_pszOtherAttachmentRetreat;       // +0x60
    bool m_bOtherMustBeHeld = false;                   // +0x68
    bool m_bReleaseOtherOnSuccess = false;             // +0x69
    bool m_bIsInteractionsDisabled = false;            // +0x6a
    bool m_bIsSelfInteractionRequirementMet = false;   // +0x6b
};
static_assert(offsetof(interactions_data_t, m_bSelfMustBeHeld) == 0x40, "interactions_data_t::m_bSelfMustBeHeld");
static_assert(offsetof(interactions_data_t, m_bOtherMustBeHeld) == 0x68, "interactions_data_t::m_bOtherMustBeHeld");
static_assert(sizeof(interactions_data_t) == 0x70, "interactions_data_t size");

struct prevent_interaction_t {
    static datamap_t m_DataMap;

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0

    CHandle<CBaseEntity> m_hEntity; // +0x08 (invalid in a new element)
    float m_flUntilTime;            // +0x0c (not set in a new element)
};
static_assert(offsetof(prevent_interaction_t, m_flUntilTime) == 0x0c, "prevent_interaction_t::m_flUntilTime");
static_assert(sizeof(prevent_interaction_t) == 0x10, "prevent_interaction_t size");
