#pragma once
// src: RTTI .?AVCEconItemDescription@@ (vtable client.dll:0xeba2a0, 27 slots; bases .?AVIEconItemDescription@@ at +0x00 and
//      .?AVIAccountPersonaLocalizer@@ at +0x20). Slots 1, 2 and the Generate_* slots name themselves in their VProf strings;
//      slots 3..6, the members and the parameters have the names of the public TF2 econ_item_description.h.
// Canonical Source 2 CEconItemDescription header.

#include <stddef.h>
#include <stdint.h>

#include "econ_item_def_attributes.h"
#include "interfaces/ilocalize.h"
#include "tier0/bufferstring_growable.h"
#include "tier1/utlconststring.h"
#include "tier1/utlvector.h"

class IEconLootListDefinition; // econ_loot_list_definition.h

// The shipped class has no vtable: every caller reads the interface pointer at +0x00 and calls that. guess: member name
class CLocalizationProvider {
public:
    const char* Find(const char* pszLocalizationKey) const { return m_pLocalize->Find(pszLocalizationKey); }

    void ConstructString(CBufferString* pOut, const char* pszFormat, int nArgs, ...) const; // client.dll:0x8db910 public SDK name
    void FormatDate(CBufferString& strOut, int nFlags, uint64_t nTime, bool bLocalTime) const {
        m_pLocalize->FormatDate(strOut, nFlags, nTime, bLocalTime);
    }

private:
    ILocalize* m_pLocalize; // +0x00
};

template <int N>
void FormatToBuffer(char* pDest, const char* pFormat, ...); // client.dll:0x1ff8f0 (N = 128)

// public TF2 localization_provider.h: one argument of a localised string as text
template <typename T>
class CLocalizedStringArg;

template <>
class CLocalizedStringArg<const char*> {
public:
    CLocalizedStringArg(const char* pValue) : m_pStr(pValue) {}
    const char* GetLocArg() const { return m_pStr; }

private:
    const char* m_pStr;
};

template <>
class CLocalizedStringArg<uint32_t> {
public:
    enum { kBufferSize = 128 };
    CLocalizedStringArg(uint32_t unValue) { FormatToBuffer<kBufferSize>(m_cBuffer, "%u", unValue); }
    const char* GetLocArg() const { return m_cBuffer; }

private:
    char m_cBuffer[kBufferSize];
};

// public TF2 localization_provider.h; formats a Unix timestamp via ILocalize::FormatDate (client.dll:0x8ef357)
struct CLocalizedRTime32 {
    CLocalizedRTime32(uint32_t rtTime, bool bLocalTime, const CLocalizationProvider* pLocalizationProvider)
        : m_rtTime(rtTime), m_bLocalTime(bLocalTime), m_pLocalizationProvider(pLocalizationProvider) {}
    uint32_t m_rtTime;
    bool m_bLocalTime;
    const CLocalizationProvider* m_pLocalizationProvider;
};

template <>
class CLocalizedStringArg<CLocalizedRTime32> {
public:
    CLocalizedStringArg(const CLocalizedRTime32& arg) {
        arg.m_pLocalizationProvider->FormatDate(m_strDate, 13, arg.m_rtTime, arg.m_bLocalTime);
    }
    const char* GetLocArg() const { return m_strDate.Get(); }

private:
    CBufferStringGrowable<50> m_strDate;
};

// public TF2 localization_provider.h; the shipped form keeps the text in a growable buffer (client.dll:0x8ef555)
class CConstructLocalizedString {
public:
    template <typename T>
    CConstructLocalizedString(const CLocalizationProvider* pLocalizationProvider, const char* loc_Format, T arg0) {
        if (loc_Format) {
            pLocalizationProvider->ConstructString(&m_loc_Buffer, loc_Format, 1, CLocalizedStringArg<T>(arg0).GetLocArg());
        }
    }
    operator const char*() const { return m_loc_Buffer.Get(); }

private:
    CBufferStringGrowable<256> m_loc_Buffer;
};

// public TF2 description line flags; the value of each one is read off its use in the Generate_* functions
enum econ_item_description_line_flag_t {
    kDescLineFlag_Name = 0x001,         // Generate_ItemName
    kDescLineFlag_Type = 0x002,         // guess: by position
    kDescLineFlag_Desc = 0x004,         // Generate_ItemDesc
    kDescLineFlag_Attribute = 0x008,    // AddAttributeDescription
    kDescLineFlag_Misc = 0x010,         // Generate_ItemOwnedCount
    kDescLineFlag_Empty = 0x020,        // AddEmptyDescLine
    kDescLineFlag_LimitedUse = 0x080,   // Generate_ItemLimitedUseCount
    kDescLineFlag_Style = 0x200,        // Generate_Styles. guess: name
    kDescLineFlag_UserGenerated = 0x400 // custom name, custom description. guess: name
};

// public TF2 attrib_colors_t values (econ_item_schema.h: attrib_colors_t is an integer); the last one is the size of the
// colour table there and stands for "use the colour of the attribute" (client.dll:0x8f1ad6)
enum {
    ATTRIB_COL_LEVEL = 0,    // Generate_ItemName
    ATTRIB_COL_NEUTRAL = 1,
    ATTRIB_COL_POSITIVE = 2,
    ATTRIB_COL_NEGATIVE = 3,
    NUM_ATTRIB_COLORS = 20
};

// public TF2 attrib_effect_type_t
enum { ATTRIB_EFFECT_POSITIVE = 1, ATTRIB_EFFECT_NEGATIVE = 2 };

// guess: name; expanded in client.dll:0x8f1a80 and in CEconAttributeDescription::InternalConstruct (0x8f0d05)
inline attrib_colors_t GetAttribColorForEffectType(uint32_t iEffectType) {
    if (iEffectType == ATTRIB_EFFECT_POSITIVE) {
        return ATTRIB_COL_POSITIVE;
    }
    return iEffectType == ATTRIB_EFFECT_NEGATIVE ? ATTRIB_COL_NEGATIVE : ATTRIB_COL_NEUTRAL;
}

struct econ_item_description_line_t {
    attrib_colors_t eColor; // +0x00
    uint32_t unMetaType;    // +0x04
    CUtlConstString sText;  // +0x08
    uint32_t unDefIndex = 0; // +0x10 guess: name
};
static_assert(sizeof(econ_item_description_line_t) == 0x18, "econ_item_description_line_t size");

extern uint32_t g_unDefaultDescSortKey; // src: client.dll:0xeade10 (0) guess: name, the default of the last line parameter

class IAccountPersonaLocalizer {
public:
    virtual const char* FindAccountPersonaName(uint32_t unAccountID) const = 0; // slot 0
};

class IEconItemDescription {
public:
    virtual ~IEconItemDescription() {} // slot 0
    virtual void YieldingCacheDescriptionData(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) {} // slot 1: client.dll:0x74100 (empty)
    virtual void GenerateDescriptionLines(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) = 0; // slot 2

protected:
    CUtlVector<econ_item_description_line_t> m_vecDescLines; // +0x08
};
static_assert(sizeof(IEconItemDescription) == 0x20, "IEconItemDescription size");

// src: RTTI client.dll:0xeab198, slot 7 collects integer attributes at 0x8e6bd0.
class CSteamAccountIDAttributeCollector : public IEconItemAttributeIterator {
public:
    bool OnIterateAttributeValue(const CEconItemAttributeDefinition* pAttrDef, unsigned int value) override;

    CUtlVector<uint32_t> m_vecAccountIDs;
};
static_assert(offsetof(CSteamAccountIDAttributeCollector, m_vecAccountIDs) == 0x08, "account IDs");
static_assert(sizeof(CSteamAccountIDAttributeCollector) == 0x20, "account collector size");

class CEconItemDescription : public IEconItemDescription, public IAccountPersonaLocalizer {
public:
    // public TF2 steam_account_persona_name_t
    struct steam_account_persona_name_t {
        uint32_t unAccountID;             // +0x00
        CUtlConstString loc_sPersonaName; // +0x08
    };

    ~CEconItemDescription() override; // slot 0: client.dll:0x930cc0
    void YieldingCacheDescriptionData(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) override; // slot 1: client.dll:0x8e6ea0
    void GenerateDescriptionLines(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem) override; // slot 2: client.dll:0x8e7150

    // pvecDescLines: the list the line is added to, m_vecDescLines when it is NULL
    virtual void AddDescLine(const char* pString, attrib_colors_t eColor, uint32_t unMetaType,
                             CUtlVector<econ_item_description_line_t>* pvecDescLines, uint32_t unDefIndex); // slot 3: client.dll:0x8f1b40
    virtual void AddEmptyDescLine(CUtlVector<econ_item_description_line_t>* pvecDescLines); // slot 4: client.dll:0x8f1ce0
    virtual void LocalizedAddDescLine(const CLocalizationProvider* pLocalizationProvider, const char* pLocalizationToken,
                                      attrib_colors_t eColor, uint32_t unMetaType,
                                      CUtlVector<econ_item_description_line_t>* pvecDescLines, uint32_t unDefIndex); // slot 5: client.dll:0x8f1d20
    virtual void AddAttributeDescription(const CLocalizationProvider* pLocalizationProvider, const CEconItemAttributeDefinition* pAttribDef,
                                         uint32_t value, attrib_colors_t eOverrideDisplayColor); // slot 6: client.dll:0x8f1a80

    virtual void Generate_ItemName(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);       // slot 7: client.dll:0x8e9010
    virtual void Generate_ItemLevelDesc(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);  // slot 8: client.dll:0x8e91b0
    virtual void Generate_CraftTag(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);       // slot 9: client.dll:0x8e9770
    virtual void Generate_Styles(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);         // slot 10: client.dll:0x8e9990
    virtual void Generate_QualityDesc(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);    // slot 11: client.dll:0x8e9da0
    virtual void Generate_ItemDesc(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);       // slot 12: client.dll:0x8ea180
    virtual void Generate_GiftedBy(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);       // slot 13: client.dll:0x8ea5f0
    virtual void Generate_DynamicRecipe(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);  // slot 14: client.dll:0x8eb080
    virtual void Generate_StrangifyTarget(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem); // slot 15: client.dll:0x8ed220
    // no VProf scope and no caller; adds "Econ_Paint_Effect_*" for the attribute "Paint Effect"
    virtual void Generate_Painted(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);        // slot 16: client.dll:0x8ed560 guess: name
    virtual void Generate_LootListDesc(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);   // slot 17: client.dll:0x8ed9b0
    // called by slot 17 (client.dll:0x8ee0c2) with 16; more items than that are drawn at random
    virtual void AddLootListItems(const CLocalizationProvider* pLocalizationProvider, const IEconLootListDefinition* pLootList,
                                  uint32_t unMaxItems);                                                                            // slot 18: client.dll:0x8ee7b0 guess: name
    virtual void Generate_ItemSetDesc(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);    // slot 19: client.dll:0x8eeb10
    virtual void Generate_ItemOwnedCount(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem); // slot 20: client.dll:0x8ea2f0
    virtual void Generate_ItemUsedBy(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem);     // slot 21: client.dll:0x8ea580
    virtual void Generate_ExpirationDesc(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem); // slot 22: client.dll:0x8ef050
    virtual void Generate_FlagsAttributes(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem); // slot 23: client.dll:0x8ef650
    virtual void Generate_UsageLevelRequirement(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem); // slot 24: client.dll:0x8ed780
    virtual void Generate_ItemLimitedUseCount(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem); // slot 25: client.dll:0x8ef480
    virtual void Generate_VisibleAttributes(const CLocalizationProvider* pLocalizationProvider, const IEconItemInterface* pEconItem); // slot 26: client.dll:0x8f0aa0

private:
    void CachePersonaName(const CLocalizationProvider* pLocalizationProvider, uint32_t unAccountID); // src: guess - client.dll:0x8e6cc0 appends a persona name for this account
    const char* FindAccountPersonaName(uint32_t unAccountID) const override; // IAccountPersonaLocalizer slot 0: client.dll:0x8e6e50

    CUtlVector<steam_account_persona_name_t> m_vecPersonaNames; // +0x28
    CUtlVector<uint32_t> m_vecAccountIDs;                       // +0x40 guess: name and element type
    uint32_t m_unLineCount;                                     // +0x58 lines with one of the flags Name, Type, Desc. guess: name
};
static_assert(sizeof(CEconItemDescription) == 0x60, "CEconItemDescription size");

// public TF2 CEconAttributeDescription: the text and the colour of one attribute
class CEconAttributeDescription {
public:
    CEconAttributeDescription(const CLocalizationProvider* pLocalizationProvider, const CEconItemAttributeDefinition* pAttribDef,
                              uint32_t value, const IAccountPersonaLocalizer* pOptionalAccountPersonaLocalizer = nullptr) {
        InternalConstruct(pLocalizationProvider, pAttribDef, value, pOptionalAccountPersonaLocalizer);
    }

    const CUtlConstString& GetDescription() const { return m_loc_sValue; }
    attrib_colors_t GetDefaultColor() const { return m_eDefaultColor; }
    bool IsUserGenerated() const { return m_bIsUserGenerated; }

private:
    void InternalConstruct(const CLocalizationProvider* pLocalizationProvider, const CEconItemAttributeDefinition* pAttribDef,
                           uint32_t value, const IAccountPersonaLocalizer* pOptionalAccountPersonaLocalizer); // client.dll:0x8f0ce0 public TF2 name

    CUtlConstString m_loc_sValue;    // +0x00
    attrib_colors_t m_eDefaultColor; // +0x08
    bool m_bIsUserGenerated;         // +0x0c guess: name (the caller turns it into kDescLineFlag_UserGenerated)
};
static_assert(sizeof(CEconAttributeDescription) == 0x10, "CEconAttributeDescription size");
