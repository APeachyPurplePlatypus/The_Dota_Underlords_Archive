// Linked group (unity-form /GL source): the four CDAC_Modifier keyword-change handlers that append their
// "add_synergy_on_equip" / "keyword_to_add" keyword to CModifierParams::vecKeywords.
// Every member is a reconstruction of a shipped server.dll function; each calls the out-of-line
// CUtlVector<EUnitKeyword>::AddToTail (server.dll:0x09bbd0) because the link holds more than one call site of it.
// Grouping these sources asserts nothing about the original translation units (work/notes/unity-tu-map.md).
// Manifest: dac_keyword_change_handlers.group.json. Members in address order.
#include "../server.dll/0x22a3b0_CDAC_Modifier_BigTimeContract_KeywordChange.cpp"
#include "../server.dll/0x2345f0_CDAC_Modifier_BruteHat_KeywordChange.cpp"
#include "../server.dll/0x25d230_CDAC_Modifier_DwarfHat_KeywordChange.cpp"
#include "../server.dll/0x34e030_CDAC_Modifier_AnessixsGift_KeywordChange.cpp"
