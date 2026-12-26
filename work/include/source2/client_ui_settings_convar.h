#pragma once
#include "tier1/convar.h"

// src: RTTI CDAC_iConvarPanoramaSetter, secondary base at +0x38 in SettingsCheckbox.
// src: guess - names inferred from client.dll:0xd49c88, the four secondary vtable entries.
// Checkbox float endpoints start at secondary +0x24, so the binding members
// following this interface are modeled in the controls themselves.
class CDAC_iConvarPanoramaSetter {
public:
    virtual void RefreshFromConVar() = 0;               // 0x1fced0
    virtual ConVarRef* GetConVarRef() = 0;            // 0xbda20
    virtual uint64_t GetSettingHandle() const = 0;    // 0x86d20
    virtual CSplitScreenSlot GetSettingSlot() const = 0; // 0x1fc840
};
static_assert(sizeof(CDAC_iConvarPanoramaSetter) == 8, "settings interface size");
