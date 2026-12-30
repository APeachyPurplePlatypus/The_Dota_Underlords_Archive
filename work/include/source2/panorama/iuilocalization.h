#pragma once
// panorama::IUILocalization (returned by IUIEngine slot 20 UILocalize()).
// src: RTTI .?AVCLocalization@panorama@@ / .?AVIUILocalization@panorama@@ in the UI library next to the game DLLs
//      (bin/win64/panorama_nov8.dll, vtable rva 0x4030c0: 24 slots, read statically; slot evidence in
//      work/cal/p4/cloc_slots.txt). Names: slots 9 / 12 from the research map (work/notes/panorama-vtable-map.md,
//      "CPanel2D::SetDialogVariable" strings); the others are guesses from the slot bodies unless marked.
#include <stddef.h>
#include <stdint.h>
#include "panorama_types.h"

namespace panorama {

class ILabelTextBuffer; // panorama_panel2d.h (the localized string object)

class IUILocalization {
public:
    virtual bool SetLanguage(const char* pchLanguage) = 0;   // slot 0 (+0x00) guess: str "-immediate_language_change", "panorama/localization/panorama_%language%.txt"
    // slot 1 (+0x08) client.dll:0xe5bab: a function that makes the text of "{s:<name>...}", and one that parses the options
    // behind the name. guess: names and parameter types
    virtual void RegisterDialogVariableHandler(const char* pchName, void* pfnFormat, void* pfnParseOptions, void* pUserData) = 0;
    virtual void Unk_02() = 0;                               // slot 2 (+0x10) (placeholder)
    // slot 3 (+0x18) client.dll:0xb0b8f5. guess: names and parameter types (the first two integers are a limit and its mode).
    virtual ILabelTextBuffer* FindString(const IUIPanel* pPanel, const char* pchText, int nMaxLength, int eLimitMode, int eTextType, bool bUnk6,
                                         bool bAllowUnlocalized) = 0;
    // slot 4 (+0x20) client.dll:0xb1323a: the same parameters as slot 3, for a text that is no token. guess: name
    virtual ILabelTextBuffer* MakeString(const IUIPanel* pPanel, const char* pchText, int nMaxLength, int eLimitMode, int eTextType, bool bUnk6,
                                         bool bUnk7) = 0;
    virtual void Unk_05() = 0;                               // slot 5 (+0x28) (placeholder)
    // slot 6 (+0x30) client.dll:0xb09fbd, 0xb0ce44 (makes a string of its own out of a shared one). guess: names
    virtual ILabelTextBuffer* CloneString(const IUIPanel* pPanel, ILabelTextBuffer* pString, bool bRawText, bool bUnk4) = 0;
    virtual const char* FindToken(const char* pchToken) = 0; // slot 7 (+0x38) guess: name; "#" token lookup, result null-tested by 9 client call sites
    virtual void Unk_08() = 0;                               // slot 8 (+0x40) (placeholder; dialog-variable setter, type 5)
    virtual void SetDialogVariable(const IUIPanel* pPanel, const char* pchKey, int nValue) = 0;           // slot 9 (+0x48) [H] client.dll:0xafe4b0
    virtual void Unk_10() = 0;                               // slot 10 (+0x50) (placeholder; dialog-variable setter)
    virtual void Unk_11() = 0;                               // slot 11 (+0x58) (placeholder; dialog-variable setter, type 2)
    virtual void SetDialogVariable(const IUIPanel* pPanel, const char* pchKey, const char* pchValue) = 0; // slot 12 (+0x60) [H] client.dll:0xafe340
    virtual void Unk_13() = 0;                               // slot 13 (+0x68) (placeholder; dialog-variable setter, type 4)
    virtual void Unk_14() = 0;                               // slot 14 (+0x70) (placeholder; same body as slot 8)
    virtual void Unk_15() = 0;                               // slot 15 (+0x78) (placeholder; dialog-variable setter, float)
    virtual void Unk_16() = 0;                               // slot 16 (+0x80) (placeholder)
    // slot 17 (+0x88) client.dll:0x239e11: the panel and the name of the dialog variable whose text is to be made again. guess: name
    virtual void OnDialogVariableChanged(const IUIPanel* pPanel, const char* pchName) = 0;
    virtual void Unk_18() = 0;                               // slot 18 (+0x90) (placeholder)
    virtual void Unk_19() = 0;                               // slot 19 (+0x98) (placeholder)
    virtual void Unk_20() = 0;                               // slot 20 (+0xa0) (placeholder)
    virtual const char* GetLanguage() = 0;                   // slot 21 (+0xa8) guess: name; forwards to slot 52 of the localize system global; client.dll:0x17eb90 formats it into "?l=%s"
    virtual void Unk_22() = 0;                               // slot 22 (+0xb0) (placeholder; forwards to slot 57 of the same global)
    virtual void Unk_23() = 0;                               // slot 23 (+0xb8) (placeholder)
};

} // namespace panorama
