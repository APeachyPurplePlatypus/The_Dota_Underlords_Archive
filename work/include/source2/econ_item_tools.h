#pragma once
// econ_item_tools.h - IEconTool and the CEconTool_* tool classes (shared declaration, i13 2026-11-28).
// src: RTTI .?AVIEconTool@@ (server vtable 0xf98a18, 7 slots; client vtable 0xeaddb8, 11 slots),
//      .?AVCEconTool_SocketHammer@@, .?AVCEconTool_SocketChisel@@, .?AVCEconTool_BackpackExpander@@,
//      .?AVCEconTool_Subscription@@ in server.dll & client.dll;
//      public TF2 econ_item_tools.h (IEconTool member and virtual names, bonus_itemdefs parsing, CreateEconConsumable);
//      layout from the IEconTool constructor (server 0x9c1b40, inlined 20x in the tool factory 0x9adfb0):
//        +0x08/+0x10/+0x18 interned "type" / "use_string" / "restriction", +0x20 capabilities (5th ctor arg),
//        +0x28 CUtlVector<item_definition_index_t> (filled from "usage" -> "bonus_itemdefs" by 0x9c2000),
//        +0x40 bool (false from the five-argument ctor, true for supply_crate tools built without arguments; the
//        base BInitFromKV 0x9c1c60 re-reads the header fields from KeyValues only when it is set). sizeof 0x48
//        (wrapped_gift / default tools are allocated with 0x48 bytes).
// Methods with bodies elsewhere: IEconTool::BInitFromKV / InitBonusItemDefs (work/src/server.dll/0x9c1c60_*.cpp),
// CEconTool_*::BInitFromKV (work/src/server.dll/0x99d010_*.cpp).
#include <stddef.h>
#include <stdint.h>

#include "tier1_containers.h"      // CUtlVector, CUtlString (tier1/utlstring.h), CUtlSymbolLarge
#include "tier1/utlsymbollarge.h"  // CUtlSymbolTableLarge
#include "econ_item_definition_index.h"
#include "econ_item_schema.h"       // CEconItemSchema, econ_tag_handle_t
#include "econ_item_system.h"       // ItemSystem, GetItemSchema
#include "tier1/fmtstr.h"           // CFmtStr (formatted SCHEMA_INIT_CHECK messages)

class KeyValues;
class IEconItemInterface;
class IEconConsumable;
class IChiselTargetItem; // econ_tools_g10.h stand-in, used by the recorded CEconTool_SocketChisel::CanApplyTo

// guess: TF2 econ_item_constants.h has `typedef uint32 item_capabilities_t` with ITEM_CAP_* bit flags;
//        the 29 capability key names are the g_Capabilities table below
typedef uint32_t item_capabilities_t;
enum { ITEM_CAP_NONE = 0, ITEM_CAP_USABLE_GC = 1 << 6 }; // the second one is tested by ShouldDisplayQuantity (client.dll:0x91a686)

// src: server.dll:0x11ea730 / client.dll (29 entries "paintable" .. "recipe"; .data, so a non-const pointer array)
extern const char* g_Capabilities[29];
// guess: name; src: server.dll:0x12bdab8 (the symbol table every econ definition interns its strings into)
extern CUtlSymbolTableLarge* g_pEconSymbolTable;

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast

// src: public TF2 econ_item_schema.cpp StringFieldToInt (inlined into IEconTool::BInitFromKV 0x9c1c60 and the item
//      definition reader); the bDontAssert parameter only feeds an Assert, compiled out here.
inline int StringFieldToInt(const char* szValue, const char** pValueStrings, int iNumStrings) {
    if (!szValue || !szValue[0])
        return -1;
    for (int i = 0; i < iNumStrings; i++) {
        if (!V_stricmp_fast(szValue, pValueStrings[i]))
            return i;
    }
    return -1;
}

// src: public TF2 econ_item_schema.h schema init macros (str "Must specify a valid renewal period." etc.).
// Form in this build (i13b), from the shipped expansions:
//  - the message goes through the variadic CUtlString::Format (server.dll:0xbdcec0, client.dll 0xbf6d00; public
//    CS:GO SDK form `msg.Format( __VA_ARGS__ )`): callers pass a literal (CEconTool_Subscription 0x99c9c0) or a
//    CFmtStr temporary whose buffer is passed as the format (dynamic recipe components 0x9c47a0,
//    CEconTool_StyleUnlock 0x99d3a0). It is NOT operator=(const char*) (server.dll 0xbdc7b0), as this header said
//    until rf1 2026-11-29 (ra1 reference-target audit);
//  - every expansion carries its own inlined copy of the null test + CUtlVector<CUtlString>::AddToTail (with Grow).
//    With AddToTail written in the macro only the first expansion of a function inlines; with the add in one small
//    inline helper (the only AddToTail call site of that instantiation) every expansion inlines, as shipped.
//    Proof: server.dll:0x9c47a0 (two expansions) is byte-identical only in the helper form.
// guess: helper name SchemaInitAddError and its (errors, message) signature.
inline void SchemaInitAddError(CUtlVector<CUtlString>* pVecErrors, const CUtlString& msg) {
    if (pVecErrors)
        pVecErrors->AddToTail(msg);
}

#define SCHEMA_INIT_CHECK(expr, ...) \
    if (false == (expr)) { \
        CUtlString msg; \
        msg.Format(__VA_ARGS__); \
        SchemaInitAddError(pVecErrors, msg); \
        return false; \
    }

#define SCHEMA_INIT_SUCCESS() return (nullptr == pVecErrors) || (0 == pVecErrors->Count())

// Virtual order is the server one (slots 0..6). The client build has four more client-only slots (two `void`
// no-ops before CanApplyTo, 0x8df3e0 and a `return false` after CreateEconConsumable) that are not declared here;
// no recorded client source calls an IEconTool virtual.
class IEconTool {
public:
    IEconTool(const char* pszTypeName, const char* pszUseString, const char* pszUsageRestriction,
              item_capabilities_t unCapabilities, KeyValues* pUsageKV) // src: server.dll:0x9c1b40 (out-of-line copy)
        : m_pszTypeName(), m_pszUseString(), m_pszUsageRestriction(), m_unCapabilities(unCapabilities),
          m_bInitFromKV(false) {
        m_pszTypeName = g_pEconSymbolTable->AddString(pszTypeName);
        m_pszUseString = g_pEconSymbolTable->AddString(pszUseString);
        m_pszUsageRestriction = g_pEconSymbolTable->AddString(pszUsageRestriction);
        InitBonusItemDefs(pUsageKV);
    }

    virtual ~IEconTool() {}                                                                    // slot 0 (0x99c420)
    virtual bool BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors);           // slot 1 (0x9c1c60)
#ifdef CLIENT_DLL
    // public TF2 client-only virtuals; both are empty (client.dll:0x74100, vtable 0xeaddb8), so CanApplyTo is slot 4 there
    virtual void OnClientUseConsumable(class C_EconItemView* pItem, void* pParent) const {}                               // guess: signature
    virtual void OnClientApplyTool(class C_EconItemView* pTool, class C_EconItemView* pToolSubject, void* pParent) const {} // guess: signature
#endif
    virtual bool CanApplyTo(const IEconItemInterface* pTool, const IEconItemInterface* pToolSubject) const { return true; } // slot 2
    virtual bool ShouldDisplayQuantity(const IEconItemInterface* pTool) const;                // slot 3 (0x9c2150, str "unlimited quantity")
    virtual bool RequiresToolEscrowPeriod() const { return false; }                            // slot 4
    virtual bool IsValid() const { return true; }                                              // slot 5
    virtual IEconConsumable* CreateEconConsumable() const { return nullptr; }                 // slot 6 (client slot 8)
#ifdef CLIENT_DLL
    virtual const char* GetUseCommandLocalizationToken(const IEconItemInterface* pItem, int i = 0) const { return m_pszUseString.String(); } // client slot 9 (0x8df3e0)
#endif

    // guess: name; the TF2 constructor body ("bonus_itemdefs" sub keys, atoi of the key name), out of line here
    void InitBonusItemDefs(KeyValues* pUsageKV); // src: server.dll:0x9c2000, client.dll:0x91a3e0

    CUtlSymbolLarge m_pszTypeName;                          // +0x08 str "type"
    CUtlSymbolLarge m_pszUseString;                         // +0x10 str "use_string"
    CUtlSymbolLarge m_pszUsageRestriction;                  // +0x18 str "restriction"
    item_capabilities_t m_unCapabilities;                   // +0x20
    CUtlVector<item_definition_index_t> m_vecBonusItemDef;  // +0x28 str "bonus_itemdefs"
    bool m_bInitFromKV;                                     // +0x40 guess: name (see header comment)
};
static_assert(offsetof(IEconTool, m_pszTypeName) == 0x08, "IEconTool::m_pszTypeName");
static_assert(offsetof(IEconTool, m_unCapabilities) == 0x20, "IEconTool::m_unCapabilities");
static_assert(offsetof(IEconTool, m_vecBonusItemDef) == 0x28, "IEconTool::m_vecBonusItemDef");
static_assert(offsetof(IEconTool, m_bInitFromKV) == 0x40, "IEconTool::m_bInitFromKV");
static_assert(sizeof(IEconTool) == 0x48, "IEconTool size");

// src: RTTI .?AVCEconTool_SocketHammer@@; str "usage", "safe" (server 0x99d010, client 0x8de8a0)
class CEconTool_SocketHammer : public IEconTool {
public:
    bool BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) override;
    bool m_bSafe; // +0x48 str "safe"
};
static_assert(offsetof(CEconTool_SocketHammer, m_bSafe) == 0x48, "CEconTool_SocketHammer::m_bSafe");

// src: RTTI .?AVCEconTool_SocketChisel@@; str "sockets" (server 0x99d0f0, client 0x8de980); vector purged by the
//      recorded scalar deleting dtor server 0x99d2a0
class CEconTool_SocketChisel : public IEconTool {
public:
    bool BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) override;
    // recorded body work/src/tus/econ_tools_g10.cpp (server 0x9c0360 / client 0x918910); stand-in parameter types
    // kept from econ_tools_g10.h until IEconItemInterface gets its slot 24
    virtual bool CanApplyTo(void* pTool, IChiselTargetItem* pItem);
    CUtlVector<int> m_vecSockets; // +0x48 guess: name; str "sockets"
};
static_assert(offsetof(CEconTool_SocketChisel, m_vecSockets) == 0x48, "CEconTool_SocketChisel::m_vecSockets");

// src: RTTI .?AVCEconTool_BackpackExpander@@; str "usage", "backpack_slots" (server 0x99c830, client 0x8de0c0)
class CEconTool_BackpackExpander : public IEconTool {
public:
    bool BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) override;
    int m_iBackpackSlots; // +0x48 guess: name; str "backpack_slots"
};
static_assert(offsetof(CEconTool_BackpackExpander, m_iBackpackSlots) == 0x48, "CEconTool_BackpackExpander::m_iBackpackSlots");

// src: RTTI .?AVCEconTool_Subscription@@; str "renewal_frequency", "renewal_period" (server 0x99c9c0, client 0x8de250);
//      period names table server 0xf984a0 ({value, name} x9: none second minute hour day week month year forever)
class CEconTool_Subscription : public IEconTool {
public:
    bool BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) override;
    int m_eRenewalPeriod;          // +0x48 guess: name; str "renewal_period" (valid: day..year)
    uint32_t m_unRenewalFrequency; // +0x4c guess: name; str "renewal_frequency" (must be non-zero)
};
static_assert(offsetof(CEconTool_Subscription, m_unRenewalFrequency) == 0x4c, "CEconTool_Subscription::m_unRenewalFrequency");

// src: public TF2 SDK econ_item_constants.h (EEconItemQuality::AE_STRANGE = 9)
enum { AE_STRANGE = 9 };

// src: str "kill eater" .. "kill eater user score type 3" (server.dll:0x089b30, 0x11facf0..0x11fae08, 5 x 0x38 B)
struct kill_eater_attr_pair_t {
    kill_eater_attr_pair_t(const char* pScoreAttrName, const char* pTypeAttrName, bool bIsUserCustomizable)
        : m_attrScore(pScoreAttrName), m_attrType(pTypeAttrName), m_bIsUserCustomizable(bIsUserCustomizable) {}

    CSchemaAttributeDefHandle m_attrScore; // +0x00
    CSchemaAttributeDefHandle m_attrType;  // +0x18
    bool m_bIsUserCustomizable;            // +0x30
};
static_assert(sizeof(kill_eater_attr_pair_t) == 0x38, "kill_eater_attr_pair_t size");

extern kill_eater_attr_pair_t g_KillEaterAttr[5];

// src: RTTI .?AVCEconTool_StrangePart@@; str "required_tags", "required_hero", "required_slot" (server 0x99c4c0,
//      client 0x8ddd50); sizeof 0x68 (recorded scalar deleting dtor server 0x99c730 purges the vector at +0x50)
class CEconTool_StrangePart : public IEconTool {
public:
    bool BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) override;
    bool CanApplyTo(const IEconItemInterface* pTool, const IEconItemInterface* pToolSubject) const override; // server.dll:0x9c2330 / client.dll:0x91a710
    int m_nRequiredHero;                             // +0x48 guess: name; str "required_hero"
    int m_nRequiredSlot;                             // +0x4c guess: name; str "required_slot"
    CUtlVector<econ_tag_handle_t> m_vecRequiredTags; // +0x50 guess: name; str "required_tags"
};
static_assert(offsetof(CEconTool_StrangePart, m_nRequiredSlot) == 0x4c, "CEconTool_StrangePart::m_nRequiredSlot");
static_assert(offsetof(CEconTool_StrangePart, m_vecRequiredTags) == 0x50, "CEconTool_StrangePart::m_vecRequiredTags");
static_assert(sizeof(CEconTool_StrangePart) == 0x68, "CEconTool_StrangePart size");

// guess: name; src: server.dll:0x99a480 (walks the schema's quality table comparing names, "unknown" for unnamed
//        entries; called with the "unlock_override_quality" string)
int GetQualityByName(const char* pszQualityName);

// src: RTTI .?AVCEconTool_StyleUnlock@@; str "unlock_override_quality", "unlocks", "item_def", "style",
//      "unlocks has duplicate item_def index: %u", "usage has duplicate item_def index: %u" (server 0x99d3a0)
class CEconTool_StyleUnlock : public IEconTool {
public:
    // guess: type and member names; 8-byte elements default-constructed as {0, 0xff} by the inlined AddToTail()
    struct UnlockInfo_t {
        UnlockInfo_t() : m_unItemDef(0), m_unStyle(0xff) {}
        uint32_t m_unItemDef; // +0x00 str "item_def"
        uint8_t m_unStyle;    // +0x04 str "style"
    };

    bool BInitFromKV(KeyValues* pKVDef, CUtlVector<CUtlString>* pVecErrors) override;

    // guess: name; the duplicate test inlined before both adds
    bool BHasUnlock(uint32_t unItemDef) const {
        for (int i = 0; i < m_vecUnlocks.Count(); i++) {
            if (m_vecUnlocks[i].m_unItemDef == unItemDef)
                return true;
        }
        return false;
    }

    int m_nUnlockOverrideQuality;         // +0x48 guess: name; str "unlock_override_quality"
    CUtlVector<UnlockInfo_t> m_vecUnlocks; // +0x50 guess: name; str "unlocks"
};
static_assert(sizeof(CEconTool_StyleUnlock::UnlockInfo_t) == 8, "CEconTool_StyleUnlock::UnlockInfo_t size");
static_assert(offsetof(CEconTool_StyleUnlock, m_vecUnlocks) == 0x50, "CEconTool_StyleUnlock::m_vecUnlocks");

// src: RTTI .?AVCEconTool_Autograph@@ (vtable server.dll:0xf98718)
class CEconTool_Autograph : public IEconTool {
public:
    bool CanApplyTo(const IEconItemInterface* pTool, const IEconItemInterface* pToolSubject) const override; // server.dll:0x9c2690
};

// src: RTTI .?AVCEconTool_WrappedGift@@; str "gifter account id", "#DeliverGift", "#UnwrapGift" (client.dll:0x8df3f0)
class CEconTool_WrappedGift : public IEconTool {
public:
#ifdef CLIENT_DLL
    const char* GetUseCommandLocalizationToken(const IEconItemInterface* pItem, int i = 0) const override; // client.dll:0x8df3f0 (345 B)
#endif
};
