#pragma once
// guess: names; a font set reloads its glyphs when the screen size changes. src: str "ReloadFontGlyphs(): Start [%s]" (client.dll:0x76b10)
#include <stddef.h>
#include <stdint.h>

#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

class KeyValues;

class CClientFontSet {
public:
    void ReloadFontGlyphs(); // src: client.dll:0x76b10

    CUtlString m_strName;      // +0x00 the name in the text above
    CUtlString m_strFontFile;  // +0x08 goes to slot 17 of the font manager (client.dll:0x81b777)
    KeyValues* m_pKeyValues;   // +0x10
    uint8_t m_Opaque18[0x20];  // +0x18..+0x38 // RULE-EXCEPTION: filler-member, the glyph ranges and sizes, not used here
};
static_assert(sizeof(CClientFontSet) == 0x38, "CClientFontSet size (client.dll:0x81b7bb)");

extern CUtlVector<CClientFontSet*> g_ClientFontSets; // src: client.dll:0x10a8238 guess: name
