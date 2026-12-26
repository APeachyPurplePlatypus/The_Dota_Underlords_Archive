#pragma once
// tier1 config values (client.dll): a global that is hooked up to its storage by name at static-init time.
// src: str "C:\buildworker\dac_rel_win64\build\src\tier1\configvalue.cpp" (client.dll:0xcf0478),
//      str "CGlobalConfigValueRegistry::HookUpConfigValue" (client.dll:0xcf0448; client.dll:0xc06030 stores the
//      resolved value pointer through its last argument), registration stub client.dll:0x014000
//      ("dac_ui_input_mode": name token from client.dll:0xbf8b40 stored at global+8, value pointer at global+0).
// guess: type and member names (the layout is the two stores of the registration stub). Owner: p7.
#include <stddef.h>
#include <stdint.h>

template <typename T>
class CConfigValue {
public:
    const T& Get() const { return *m_pValue; }

    T* m_pValue;       // +0x00 filled by CGlobalConfigValueRegistry::HookUpConfigValue
    uint32_t m_nToken; // +0x08 string token of the name
};
static_assert(sizeof(CConfigValue<int>) == 0x10, "CConfigValue size");
