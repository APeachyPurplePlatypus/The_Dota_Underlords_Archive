#pragma once
// src: str "ScriptVmKeyValueFromVariant failed to unpack parameter variant type %d\n" (server.dll .rdata 0xe2e760);
//      KeyValues entry points as declared in work/include/source2/gameeventmanager.h and kv_lookup_p21.h (same addresses).
#include <stddef.h>
#include <stdint.h>

#include "w205_script_variant.h"

typedef struct HSCRIPT__* HSCRIPT;
class IScriptVM;

// src: tier1/keyvalues.h (KeyValues1, 0x14 bytes: `mov ecx, 0x14; call KeyValues::operator new`)
#pragma pack(push, 4)
class KeyValues {
public:
    static void* operator new(size_t nSize);  // src: server.dll:0xbdfb60
    static void operator delete(void* pMem);  // src: tier1/keyvalues.h
    explicit KeyValues(const char* setName);  // src: server.dll:0xbdfa00

    void SetFloat(const char* keyName, float value);       // src: server.dll:0xbe7f40
    void SetInt(const char* keyName, int value);           // src: server.dll:0xbe8010
    void SetPtr(const char* keyName, void* value);         // src: server.dll:0xbe8150
    void SetString(const char* keyName, const char* value); // src: server.dll:0xbe8220
    void SetUint64(const char* keyName, uint64_t value);   // src: server.dll:0xbe8260

private:
    uint32_t m_iKeyName;   // +0x00 src: guess: keyvalues.h
    uint32_t m_iDataType;  // +0x04 src: guess: keyvalues.h
    uint32_t m_nValueLow;  // +0x08 src: guess: keyvalues.h
    uint32_t m_nValueHigh; // +0x0c src: guess: keyvalues.h
    uint32_t m_nFlags;     // +0x10 src: guess: keyvalues.h
};
#pragma pack(pop)
static_assert(sizeof(KeyValues) == 0x14, "KeyValues size 0x14");

// src: public/tier1/fmtstr.h CFmtStrN<256> (text at +9 behind the vtable and quiet-truncation flag)
class CFmtStr {
public:
    CFmtStr(const char* pszFormat, ...); // src: server.dll:0xa2a90
    virtual void InitQuietTruncation() {}
    operator const char*() const { return m_szFormattedText; }

    bool m_bQuietTruncation; // +0x08
    char m_szFormattedText[256]; // +0x09
    int m_nLength;           // +0x10c
};

KeyValues* FUN_3e9590(IScriptVM* pVM, const char* pszName, HSCRIPT hTable); // src: server.dll:0x3e9590 (script table to KeyValues)

// Pointer payloads (HSCRIPT, raw pointer) share the variant's pointer slot.
inline void* Variant_GetPtr(const CEntityInputVariant& var) {
    return const_cast<char*>(var.m_pszValue);
}
