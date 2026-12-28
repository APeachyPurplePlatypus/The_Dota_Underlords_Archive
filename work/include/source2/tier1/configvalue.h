#pragma once
// tier1 config values (client.dll): a global that is hooked up to its storage by name at static-init time.
// src: str "C:\buildworker\dac_rel_win64\build\src\tier1\configvalue.cpp" (client.dll:0xcf0478),
//      str "CGlobalConfigValueRegistry::HookUpConfigValue" (client.dll:0xcf0448; client.dll:0xc06030 stores the
//      resolved value pointer through its last argument), registration stub client.dll:0x014000
//      ("dac_ui_input_mode": name token from client.dll:0xbf8b40 stored at global+8, value pointer at global+0).
// guess: type and member names (the layout is the two stores of the registration stub). Owner: p7.
#include <stddef.h>
#include <stdint.h>

uint32_t MurmurHash2LowerCase(const char* pszStr, uint32_t nSeed); // src: client.dll:0xbf8b40; public tier1/generichash.h
extern bool g_bUpdateStringTokenDatabase;                          // src: client.dll:0x112d9a8; public tier1/utlstringtoken.h
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHashCode, const char* pStart, const char* pEnd, bool bExtraAddToDatabase); // src: tier0 export

// Help text, default value and callbacks of a definition; all zero for a mere reference (client.dll:0x209767, 64 bytes). guess: name
struct ConfigValueSetup_t { // members as read from the definitions (client.dll:0x14000, 0x4e660)
    void* m_pfnChanged;          // +0x00
    void* m_pfnSlotChanged;      // +0x08
    const char* m_pszHelpString; // +0x10
    int m_Unknown18[4];
    bool m_bHasDefault;          // +0x28
    int m_DefaultValue[4];       // +0x2c, a value of any type
    int m_nUnknown3c;
};
static_assert(sizeof(ConfigValueSetup_t) == 0x40, "ConfigValueSetup_t size");

void HookUpConfigValue(const char* pszName, int nScope, int nType, const ConfigValueSetup_t* pSetup, void* ppValue); // src: client.dll:0xc06030

template <typename T>
class CConfigValue {
public:
    // Refers to a value that is defined elsewhere. src: client.dll:0x20974f; 2 and 6 are the scope and the type string there
    CConfigValue(const char* pszName, int nScope, int nType) : m_pValue(nullptr) {
        ConfigValueSetup_t setup = {};
        m_nToken = MurmurHash2LowerCase(pszName, 0x31415926);
        if (g_bUpdateStringTokenDatabase)
            RegisterStringToken(m_nToken, pszName, nullptr, true);
        HookUpConfigValue(pszName, nScope, nType, &setup, &m_pValue);
    }

    const T& Get() const { return *m_pValue; }

    T* m_pValue;       // +0x00 filled by CGlobalConfigValueRegistry::HookUpConfigValue
    uint32_t m_nToken; // +0x08 string token of the name
};
static_assert(sizeof(CConfigValue<int>) == 0x10, "CConfigValue size");
