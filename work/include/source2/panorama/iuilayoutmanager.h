#pragma once
// panorama::IUILayoutManager (returned by IUIEngine slot 23 UILayoutManager()).
// src: RTTI .?AVCLayoutManager@panorama@@ / .?AVIUILayoutManager@panorama@@ in the UI library next to the game DLLs
//      (bin/win64/panorama_nov8.dll, vtable rva 0x400c70: 8 slots, read statically; slot evidence in
//      work/cal/p4/clayout_slots.txt).
#include <stddef.h>
#include <stdint.h>
#include "panorama_types.h"

namespace panorama {

// src: RTTI .?AVIUILayoutFile@panorama@@ (secondary base of CLayoutFile at +0x10; UI library vtable rva 0x400bf8, 7 slots).
class IUILayoutFile {
public:
    // Replaces the names of @define values in a text by their values. client.dll:0xb98c20 passes the buffer, its size and the
    // member +0x2c of the style block, str "Could not replace defines". guess: name
    virtual bool BReplaceDefines(char* pchText, int nTextSize, int nUnk) = 0; // slot 0 (+0x00)
    virtual void Unk_01() = 0;                                // slot 1 (+0x08) (placeholder)
    virtual void Unk_02() = 0;                                // slot 2 (+0x10) (placeholder)
    virtual CPanoramaSymbol GetPath() = 0;                    // slot 3 (+0x18) guess: name; returns the 16-bit symbol stored at +0x0a
    virtual void Unk_04() = 0;                                // slot 4 (+0x20) (placeholder)
    virtual const char* GetDefine(const char* pchName) = 0;   // slot 5 (+0x28) guess: name; string lookup by name, client.dll:0xaf9080 feeds the result to V_atof ("ContextMenuFadoutTime")
    virtual void Unk_06() = 0;                                // slot 6 (+0x30) (placeholder)
};

// src: guess - client.dll:0xb98f80 passes 0 for a single style rule, 0xb99020 passes 1 in EDX.
enum class StyleRuleKind {
    Rule,
    Keyframes
};

class IUILayoutManager {
public:
    virtual IUILayoutFile* GetLayoutFile(const CPanoramaSymbol& symPath) = 0; // slot 0 (+0x00) guess: name; looks the symbol up in the layout-file map (client.dll:0xaf9080 passes IUIPanel::GetLayoutFile())
    virtual void Unk_01() = 0;                    // slot 1 (+0x08) (placeholder)
    virtual void Unk_02() = 0;                    // slot 2 (+0x10) (placeholder)
    virtual void Unk_03() = 0;                    // slot 3 (+0x18) (placeholder)
    virtual bool BHasChangedLayoutFiles() = 0;    // slot 4 (+0x20) guess: name; body `return m_n144 > 0`; the debugger (client.dll:0xb053c0) enables two of its buttons with the result
    virtual void Unk_05() = 0;                    // slot 5 (+0x28) (placeholder)
    // src: guess - debugger writes a style rule at client.dll:0xb98f80 or keyframes at 0xb99020.
    virtual void SaveLayoutFile(StyleRuleKind kind, CPanoramaSymbol file, int32_t line, const char* text) = 0; // slot 6 (+0x30)
    virtual void Unk_07() = 0;                    // slot 7 (+0x38) (placeholder; builds "%s://%s.valvesoftware.com%s" URLs)
};

} // namespace panorama
