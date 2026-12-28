#pragma once
#ifndef SOURCE2_TIER1_KEYVALUES_H
#define SOURCE2_TIER1_KEYVALUES_H
// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp
//      imp:tier0.dll!KeyValuesSystem, host.dll:0x29c3f0..0x29efc4 (3-DLL shared across host, server, client)
// Reconstructed Source 2 header: tier1/keyvalues.h (CKeyValuesTier1 & IKeyValuesSystem).

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "../tier0_memalloc.h"
#include "utlvector.h"

class CUtlCharConversion;
class CUtlBuffer;
class CKeyValuesErrorSpew;

struct HKeySymbolTier1 {
    uint32_t m_Value;
    HKeySymbolTier1() : m_Value(0xFFFFFFu) {}
    explicit HKeySymbolTier1(uint32_t v) : m_Value(v) {}
    bool operator==(const HKeySymbolTier1& other) const { return m_Value == other.m_Value; }
};
static_assert(sizeof(HKeySymbolTier1) == 4, "HKeySymbolTier1 size");

struct ColorKV {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};
static_assert(sizeof(ColorKV) == 4, "ColorKV size");

// src: imp:tier0.dll!KeyValuesSystem (vtable offsets verified in host.dll:0x29c3f0..0x29e62c)
class IKeyValuesSystem {
public:
    virtual void* AllocKeyValuesMemory() = 0;                                                                     // +0x00 (slot 0)
    virtual void FreeKeyValuesMemory(void* pMem) = 0;                                                             // +0x08 (slot 1)
    virtual HKeySymbolTier1 GetSymbolForString(const char* name, bool bCreate = true) = 0;                        // +0x10 (slot 2)
    virtual const char* GetStringForSymbol(uint32_t symbol) = 0;                                                  // +0x18 (slot 3)
    virtual void AddKeyValuesToMemoryLeakList(void* pMem, uint32_t name) = 0;                                     // +0x20 (slot 4)
    virtual void RemoveKeyValuesFromMemoryLeakList(void* pMem) = 0;                                               // +0x28 (slot 5)
    virtual void SetKeyValuesExpressionSymbol(const char* name, bool bValue) = 0;                                 // +0x30 (slot 6)
    virtual bool GetKeyValuesExpressionSymbol(const char* name) = 0;                                              // +0x38 (slot 7)
    virtual HKeySymbolTier1 GetSymbolForStringCaseSensitiveLegacy(HKeySymbolTier1& hCaseInsensitive, const char* name, bool bCreate = true) = 0; // +0x40 (slot 8)
    virtual HKeySymbolTier1 GetSymbolForStringCaseSensitive(HKeySymbolTier1& hCaseInsensitive, const char* name, bool bCreate = true) = 0;       // +0x48 (slot 9)
    virtual HKeySymbolTier1 GetCaseInsensitiveSymbol(uint32_t symbol) = 0;                                        // +0x50 (slot 10)
    virtual char* AllocKeyValuesString(const char* pStr) = 0;                                                     // +0x58 (slot 11)
    virtual void FreeKeyValuesString(char* pStr) = 0;                                                             // +0x60 (slot 12)
    virtual wchar_t* AllocKeyValuesWString(const wchar_t* pStr) = 0;                                              // +0x68 (slot 13)
    virtual void FreeKeyValuesWString(wchar_t* pStr) = 0;                                                         // +0x70 (slot 14)
    virtual CUtlCharConversion* GetConversionForKeyValues(bool bUsesEscapeSequences) = 0;                         // +0x78 (slot 15), guess: name; src: server.dll:0xbe5ad5
    virtual void* CreateMemoryPool() = 0;                                                                         // +0x80 (slot 16), guess: name; src: server.dll:0xbe33b0
    virtual void DestroyMemoryPool(void* pPool) = 0;                                                              // +0x88 (slot 17), guess: name; src: server.dll:0xbe33b0
    virtual void* SetCurrentMemoryPool(void* pPool) = 0;                                                          // +0x90 (slot 18), guess: name; src: server.dll:0xbe33b0
};

extern "C" {
__declspec(dllimport) IKeyValuesSystem* KeyValuesSystem(); // src: imp:tier0.dll!KeyValuesSystem
}

#define KV_CLEAR_VALUE_BODY(obj) \
    switch ((obj)->m_iDataType) { \
    case CKeyValuesTier1::TYPE_STRING: \
        if ((obj)->m_sValue) { \
            if ((obj)->m_bAllocatedExternal) { \
                KeyValuesSystem()->FreeKeyValuesString((obj)->m_sValue); \
            } \
            (obj)->m_sValue = nullptr; \
        } \
        break; \
    case CKeyValuesTier1::TYPE_WSTRING: \
        if ((obj)->m_wsValue) { \
            if ((obj)->m_bAllocatedExternal) { \
                KeyValuesSystem()->FreeKeyValuesWString((obj)->m_wsValue); \
            } \
            (obj)->m_wsValue = nullptr; \
        } \
        break; \
    case CKeyValuesTier1::TYPE_UINT64: \
        if ((obj)->m_bAllocatedExternal) { \
            delete (obj)->m_pu64Value; \
        } \
        break; \
    default: \
        break; \
    } \
    (obj)->m_iDataType = CKeyValuesTier1::TYPE_NONE; \
    (obj)->m_bAllocatedExternal = 0; \
    (obj)->m_bSubKey = 0

#define KV_CLEAR_VALUE_NOZERO_BODY(obj) \
    switch ((obj)->m_iDataType) { \
    case CKeyValuesTier1::TYPE_STRING: \
        if ((obj)->m_sValue && (obj)->m_bAllocatedExternal) { \
            KeyValuesSystem()->FreeKeyValuesString((obj)->m_sValue); \
        } \
        break; \
    case CKeyValuesTier1::TYPE_WSTRING: \
        if ((obj)->m_wsValue && (obj)->m_bAllocatedExternal) { \
            KeyValuesSystem()->FreeKeyValuesWString((obj)->m_wsValue); \
        } \
        break; \
    case CKeyValuesTier1::TYPE_UINT64: \
        if ((obj)->m_bAllocatedExternal) { \
            delete (obj)->m_pu64Value; \
        } \
        break; \
    default: \
        break; \
    }

// Distinct type name avoids ODR clash with read-only gameeventmanager.h KeyValues.
#pragma pack(push, 4)
class CKeyValuesTier1 {
public:
    enum types_t {
        TYPE_NONE = 0,
        TYPE_STRING = 1,
        TYPE_INT = 2,
        TYPE_FLOAT = 3,
        TYPE_PTR = 4,
        TYPE_WSTRING = 5,
        TYPE_COLOR = 6,
        TYPE_UINT64 = 7,
    };

    union {
        int m_iValue;
        float m_flValue;
        void* m_pValue;
        char* m_sValue;
        wchar_t* m_wsValue;
        uint64_t* m_pu64Value;
        uint64_t m_u64Value;
        CKeyValuesTier1* m_pSub;
        unsigned char m_Color[4];
        char m_szInline[8];
        wchar_t m_wszInline[4];
    }; // +0x00

    uint32_t m_iKeyName : 24;               // +0x08 bits 0..23
    uint32_t m_iDataType : 3;               // +0x08 bits 24..26
    uint32_t m_bHasEscapeSequences : 1;     // +0x08 bit 27
    uint32_t m_bAllocatedExternal : 1;      // +0x08 bit 28
    uint32_t m_bKeySymbolCaseSensitive : 1; // +0x08 bit 29
    uint32_t m_bSubKey : 1;                 // +0x08 bit 30
    uint32_t m_bUnused : 1;                 // +0x08 bit 31

    CKeyValuesTier1* m_pPeer;               // +0x0c

    static void* operator new(size_t nAllocSize) {
        (void)nAllocSize;
        return KeyValuesSystem()->AllocKeyValuesMemory();
    }
    static void operator delete(void* pMem) {
        KeyValuesSystem()->FreeKeyValuesMemory(pMem);
    }

    ~CKeyValuesTier1();                            // src: host.dll:0x29c480 (154B x3)

    void RemoveEverything();                       // src: host.dll:0x29fce0
    void Clear();                                  // src: host.dll:0x29c600 (357B x3)
    void FreeAllocatedValue();                     // src: host.dll:0x29cbc0 (149B x3)

    static const char* GetName(const CKeyValuesTier1* pKV); // src: host.dll:0x29c9c0 (57B x3)

    void SetColorValue(ColorKV value);             // src: host.dll:0x29cd70 (186B x3)
    void SetFloatValue(float value);               // src: host.dll:0x29ce30 (162B x3)
    void SetIntValue(int value);                   // src: host.dll:0x29cee0 (158B x3)
    void SetPtrValue(void* value);                 // src: host.dll:0x29cf80 (153B x3)
    void SetStringValue(const char* value);        // src: host.dll:0x29d020 (366B x3)
    void SetFirstSubKey(CKeyValuesTier1* pSub);    // src: host.dll:0x29d190 (184B x3)
    void SetUint64Value(uint64_t value);           // src: host.dll:0x29d250 (153B x3)
    void SetWStringValue(const wchar_t* value);    // src: host.dll:0x29d2f0 (374B x3)
};
#pragma pack(pop)
static_assert(sizeof(CKeyValuesTier1) == 0x14, "CKeyValuesTier1 size mismatch");

// ---------------------------------------------------------------------------------------------------------------
// KeyValues - canonical shared declaration (i8, 2026-11-28). One class with the real Source 2 KeyValues1 layout
// (0x14 bytes, pack 4: value union, packed key-name/type/flag word, peer). src: public/tier1/keyvalues.h (SDK 2013 /
// Source 2 method set), layout from host.dll 0x29c480.. (~KeyValues, Clear, Set*Value) and gameeventmanager.cpp
// `mov ecx, 0x14; call KeyValues::operator new`. Out-of-line members live in tier1/keyvalues.cpp (client.dll
// 0xbfc660-0xc06000, server.dll 0xbdf8e0-0xbe8a60, host.dll 0x29c480-0x2a0290). Constness of the accessors follows
// the recorded gameeventmanager.h users (GetName/GetFirstSubKey/GetNextKey/MakeCopy const, Get* by key non-const).
// Legacy stand-ins with the same layout still used by recorded rows: CKeyValuesTier1 (above), CKeyValuesOps
// (tier1_keyvalues_ops.h); see work/notes/legacy-header-users.md.
// ---------------------------------------------------------------------------------------------------------------
class Color;
class CUtlBuffer;
class IBaseFileSystem;
typedef void* FileHandle_t; // public filesystem.h
class IKeyValuesErrorSpew;
class KeyValues;
// src: public/tier1/keyvalues.h (SDK 2013); slot order from KeyValues::Dump (server.dll:0xbe0250: +0x00 before the
// values, +0x08 per value, +0x10 after the subkeys)
class IKeyValuesDumpContext {
public:
    virtual bool KvBeginKey(KeyValues* pKey, int nIndentLevel) = 0;
    virtual bool KvWriteValue(KeyValues* pValue, int nIndentLevel) = 0;
    virtual bool KvEndKey(KeyValues* pKey, int nIndentLevel) = 0;
};
typedef bool (*GetSymbolProc_t)(const char* pKey);

// Cached key-name symbol (callers keep one function-local static per literal key). Moved here from kv_lookup_p21.h.
// src: server.dll:0xbdf8e0 / client.dll:0xbfc660 (ctor, 67 B x2, exact-refs)
struct CKeyValuesSymbol {
    uint32_t m_Value; // +0x00

    explicit CKeyValuesSymbol(const char* pszName);
};
static_assert(sizeof(CKeyValuesSymbol) == 4, "CKeyValuesSymbol size");

#pragma pack(push, 4)
class KeyValues {
public:
    enum types_t {
        TYPE_NONE = 0,
        TYPE_STRING,
        TYPE_INT,
        TYPE_FLOAT,
        TYPE_PTR,
        TYPE_WSTRING,
        TYPE_COLOR,
        TYPE_UINT64,
        TYPE_NUMTYPES,
    };

    static void* operator new(size_t nSize);                                            // src: server.dll:0xbdfb60
    static void operator delete(void* pMem);

    explicit KeyValues(const char* setName);                                            // src: server.dll:0xbdfa00
    KeyValues(const char* setName, const char* firstKey, const char* firstValue);       // src: server.dll:0xbdf930
    ~KeyValues();                                                                       // src: host.dll:0x29c480 (154 B x3)
    void deleteThis();                                                                  // src: server.dll:0xbe89b0

    // guess: names. Values of up to 8 bytes live inside the node, longer ones behind the pointer (bit 28): every reader
    // picks the storage with `bt [this+8],28` (server.dll:0xbe0a50 GetInt, 0xbe0910 GetFloat, 0xbe06b0 GetColor).
    const char* GetStringValue() const { return m_bAllocatedExternal ? m_sValue : m_szInline; }
    const wchar_t* GetWStringValue() const { return m_bAllocatedExternal ? m_wsValue : m_wszInline; }
    uint64_t GetUint64Value() const { return m_bAllocatedExternal ? *m_pu64Value : m_u64Value; }

    // guess: names. Init = the member reset the constructor inlines (server.dll:0xbdfa00); FreeAllocatedValue releases an
    // externally allocated string / wide string / uint64 and resets the type (server.dll:0xbe0f20, inlined into every
    // Set*); FindKeyInternal is the worker behind FindKey(const char*, bool) (server.dll:0xbe0480; second argument is an
    // out pointer the wrapper ignores).
    void Init();
    void FreeAllocatedValue();
    // The second argument receives the key the last path component was looked up in (an 8-byte store of `this`,
    // server.dll:0xbe0697; cleared on entry), not a symbol.
    KeyValues* FindKeyInternal(const char* keyName, KeyValues** ppParent, bool bCreate);
    // guess: name. Case-insensitive symbol of this key's name: the stored symbol when it is its own
    // case-insensitive form (bit 29), otherwise asked from the key-values system (inlined in server.dll:0xbe03f0).
    HKeySymbolTier1 GetNameSymbolCaseInsensitive() const {
        if (m_bKeySymbolCaseSensitive)
            return HKeySymbolTier1(m_iKeyName);
        return KeyValuesSystem()->GetCaseInsensitiveSymbol(m_iKeyName);
    }

    // Append a new named subkey without searching for an existing one, and the typed setters built on it
    // (callers pass string literals: server.dll 0x2895f0 "bonus_armor", 0x1c13e0 "keyword_to_add" ...).
    // guess: names AddFloat / AddInt / AddString (no SDK 2013 equivalent); the worker 0xbdfd10 has the semantics of the
    // SDK's CreateKey(const char*) declared below (new KeyValues(keyName) appended after the last subkey).
    void AddFloat(const char* keyName, float value);                                    // src: server.dll:0xbdfbb0
    void AddInt(const char* keyName, int value);                                        // src: server.dll:0xbdfc60, client.dll:0xbfc930
    void AddString(const char* keyName, const char* value);                             // src: server.dll:0xbdfe90

    const char* GetName() const;                                                        // src: server.dll:0xbe0b20
    void SetName(const char* setName);

    bool LoadFromFile(IBaseFileSystem* filesystem, const char* resourceName, const char* pathID = nullptr,
                      GetSymbolProc_t pfnEvaluateSymbolProc = nullptr, IKeyValuesErrorSpew* pErrorSpew = nullptr); // src: server.dll:0xbe3210
    bool LoadFromBuffer(char const* resourceName, const char* pBuffer, IBaseFileSystem* pFileSystem = nullptr,
                        const char* pPathID = nullptr, GetSymbolProc_t pfnEvaluateSymbolProc = nullptr,
                        IKeyValuesErrorSpew* pErrorSpew = nullptr, KeyValues* pParent = nullptr);      // src: server.dll:0xbe23b0
    bool LoadFromBuffer(char const* resourceName, CUtlBuffer& buf, IBaseFileSystem* pFileSystem = nullptr,
                        const char* pPathID = nullptr, GetSymbolProc_t pfnEvaluateSymbolProc = nullptr,
                        IKeyValuesErrorSpew* pErrorSpew = nullptr, KeyValues* pParent = nullptr);      // src: server.dll:0xbe2540
    bool SaveToFile(IBaseFileSystem* filesystem, const char* resourceName, const char* pathID = nullptr,
                    bool bAllowEmptyString = false);                                    // src: client.dll:0xc04f30
    bool ReadAsBinary(CUtlBuffer& buffer);                                              // src: server.dll:0xbe4b90 (callers pass the buffer only: server.dll:0x3d6f59, 0x1a5e5d)
    // guess: overload name and parameter names; the recursive reader takes a string scratch area and its size
    //        (64-bit: `mov rbx,r9`) from the entry above (server.dll:0xbe4d10, 2,980 B)
    bool ReadAsBinary(CUtlBuffer& buffer, char* pchStringBuffer, size_t nStringBufferSize);
    bool WriteAsBinary(CUtlBuffer& buffer) const;
    // Writes to the file, to the buffer or to both. guess: name bWriteKey (false: only the subkeys are written, no own name
    // and braces, client.dll:0xc03c07); bAllowEmptyString as in the public SDK (0xc03ffa, 0xc04033 skip empty values without it).
    void RecursiveSaveToFile(IBaseFileSystem* filesystem, FileHandle_t f, CUtlBuffer* pBuf, int indentLevel,
                             bool bAllowEmptyString, bool bWriteKey);                   // src: client.dll:0xc03bf0, server.dll:0xbe6b40
    void RecursiveSaveToFile(CUtlBuffer& buf, int indentLevel, bool bWriteKey = true, bool bAllowEmptyString = false); // src: client.dll:0xc04a40, server.dll:0xbe7990
    bool Dump(IKeyValuesDumpContext* pDump, int nIndentLevel = 0);                      // src: server.dll:0xbe0250 (two arguments in this build)

    KeyValues* FindKey(const char* keyName, bool bCreate = false);
    KeyValues* FindKey(CKeyValuesSymbol keySymbol) const;                               // src: server.dll:0xbe03f0, client.dll:0xbfd270
    KeyValues* CreateNewKey();
    KeyValues* CreateKey(const char* keyName);
    void AddSubKey(KeyValues* pSubkey);
    // Every caller passes a third argument (r9d = 0, 15 sites in client.dll and 4 in server.dll); the body does not read it.
    void RemoveSubKey(KeyValues* subKey, bool bDelete = false, bool bUnused = false); // guess: name of the third parameter
    void InsertSubKey(int nIndex, KeyValues* pSubKey);
    bool ContainsSubKey(KeyValues* pSubKey);
    void SwapSubKey(KeyValues* pExistingSubKey, KeyValues* pNewSubKey);

    KeyValues* GetFirstSubKey() const;                                                  // src: server.dll:0xbe0870
    KeyValues* Internal_GetSubKey() const;                                              // guess: name; src: server.dll:0xbe13a0 (no null-this check)
    KeyValues* GetNextKey() const;                                                      // src: server.dll:0xbe0b60
    KeyValues* GetFirstTrueSubKey();
    KeyValues* GetNextTrueSubKey();
    KeyValues* GetFirstValue();
    KeyValues* GetNextValue();
    void SetNextKey(KeyValues* pDat);

    types_t GetDataType(const char* keyName = nullptr);                                 // src: client.dll:0xbfd6b0
    int GetInt(const char* keyName = nullptr, int defaultValue = 0);                    // src: server.dll:0xbe0a50
    uint64_t GetUint64(const char* keyName = nullptr, uint64_t defaultValue = 0);       // src: client.dll:0xbfdd10
    float GetFloat(const char* keyName = nullptr, float defaultValue = 0.0f);           // src: client.dll:0xbfd790
    const char* GetString(const char* keyName = nullptr, const char* defaultValue = "", char* pBuf = nullptr, size_t nBufLen = 0); // src: server.dll:0xbe0c60
    const char* GetString(CKeyValuesSymbol keySymbol, const char* defaultValue = "") {
        KeyValues* pKey = FindKey(keySymbol);
        return pKey ? pKey->Internal_GetString(defaultValue, nullptr, 0) : defaultValue;
    }
    // guess: name; this key's own value as a string (server.dll:0xbe1200, client.dll:0xbfe100)
    const char* Internal_GetString(const char* szDefault, char* szBuf, size_t maxlen);
    // guess: name; this key's own value as a float (server.dll:0xbe10b0; same conversions as GetFloat)
    float Internal_GetFloat();
    const wchar_t* GetWString(const char* keyName = nullptr, const wchar_t* defaultValue = L"");
    void* GetPtr(const char* keyName = nullptr, void* defaultValue = nullptr);
    // no out-of-line GetBool in this build: callers call GetInt (server 0xbe0a50) with r8d = 0, then test/setne
    bool GetBool(const char* keyName = nullptr, bool defaultValue = false) { return GetInt(keyName, defaultValue ? 1 : 0) ? true : false; }
    Color GetColor(const char* keyName, const Color& defaultColor);                    // src: client.dll:0xbfd530
    bool IsEmpty(const char* keyName = nullptr);
    bool IsEqual(KeyValues* pRHS);                                                      // src: server.dll:0xbe1e80 (recursive compare of two trees)
    bool IsEqualValue(KeyValues* pRHS);                                                 // guess: name; src: server.dll:0xbe15e0 (leaf: one node's name / type / value)

    void SetWString(const char* keyName, const wchar_t* value);
    void SetString(const char* keyName, const char* value);
    void SetInt(const char* keyName, int value);                                        // src: server.dll:0xbe8010
    void SetUint64(const char* keyName, uint64_t value);
    void SetFloat(const char* keyName, float value);
    void SetPtr(const char* keyName, void* value);
    void SetColor(const char* keyName, Color value);
    void SetBool(const char* keyName, bool value);

    void SetStringValue(const char* strValue);
    void SetIntValue(int nValue);
    void SetFloatValue(float flValue);
    void SetPtrValue(void* pValue);
    void SetUint64Value(uint64_t nValue);
    void SetWStringValue(const wchar_t* pValue);
    void SetColorValue(Color value);                                                    // src: server.dll:0xbe1730
    // guess: name. Makes pSubKey the first subkey (frees a scalar value first); a null argument only clears the
    // subkey flag. CreateKey / AddSubKey inline it.
    void SetFirstSubKey(KeyValues* pSubKey);                                            // src: server.dll:0xbe1b50

    KeyValues* MakeCopy() const;                                                        // src: server.dll:0xbe36d0
    // Merge operations describing how two keyvalues can be combined. src: public SDK tier1/KeyValues.h
    enum MergeKeyValuesOp_t {
        MERGE_KV_ALL,
        MERGE_KV_UPDATE, // update values are copied into storage, adding new keys to storage or updating existing ones
        MERGE_KV_DELETE, // update values specify keys that get deleted from storage
        MERGE_KV_BORROW, // update values only update existing keys in storage, keys in update that do not exist in storage are discarded
        MERGE_KV_OP_4,   // guess: no SDK name; server.dll:0x34d240 passes 4
    };
    void MergeFrom(KeyValues* kvMerge, MergeKeyValuesOp_t eOp = MERGE_KV_ALL);          // src: server.dll:0xbe3ab0
    void MergeBaseKeys(CUtlVector<KeyValues*>& baseKeys);                               // src: public/tier1/keyvalues.h, server.dll:0xbe3890, client.dll:0xc00850
    void RecursiveMergeKeyValues(KeyValues* baseKV);                                    // src: public/tier1/keyvalues.h, server.dll:0xbe6970, client.dll:0xc03a20
    void CopySubkeys(KeyValues* pParent) const;
    void Clear();
    void RemoveEverything();
    void UsesEscapeSequences(bool state);                                               // src: server.dll:0xbe8330 (bit 27 of the word at +8)

    union {
        int m_iValue;
        float m_flValue;
        void* m_pValue;
        char* m_sValue;
        wchar_t* m_wsValue;
        uint64_t* m_pu64Value;
        KeyValues* m_pSub;
        unsigned char m_Color[4];
        // This build keeps short values inside the node (m_bAllocatedExternal clear): strings up to 8 bytes with the
        // terminator, wide strings up to 4 characters, and the 64-bit integer itself
        // (host.dll 0x29d020 SetStringValue / 0x29d2f0 SetWStringValue / 0x29d250 SetUint64Value).
        uint64_t m_u64Value;     // guess: name
        char m_szInline[8];      // guess: name
        wchar_t m_wszInline[4];  // guess: name
    }; // +0x00

    uint32_t m_iKeyName : 24;               // +0x08 bits 0..23
    uint32_t m_iDataType : 3;               // +0x08 bits 24..26
    uint32_t m_bHasEscapeSequences : 1;     // +0x08 bit 27
    uint32_t m_bAllocatedExternal : 1;      // +0x08 bit 28
    uint32_t m_bKeySymbolCaseSensitive : 1; // +0x08 bit 29
    uint32_t m_bSubKey : 1;                 // +0x08 bit 30
    uint32_t m_bUnused : 1;                 // +0x08 bit 31

    KeyValues* m_pPeer;                     // +0x0c
};
#pragma pack(pop)
static_assert(sizeof(KeyValues) == 0x14, "KeyValues size 0x14");
static_assert(offsetof(KeyValues, m_pPeer) == 0x0c, "KeyValues::m_pPeer");

#define FOR_EACH_SUBKEY(kvRoot, kvSubKey) \
    for (KeyValues* kvSubKey = (kvRoot)->GetFirstSubKey(); kvSubKey != nullptr; kvSubKey = kvSubKey->GetNextKey())
#define FOR_EACH_TRUE_SUBKEY(kvRoot, kvSubKey) \
    for (KeyValues* kvSubKey = (kvRoot)->GetFirstTrueSubKey(); kvSubKey != nullptr; kvSubKey = kvSubKey->GetNextTrueSubKey())
#define FOR_EACH_VALUE(kvRoot, kvValue) \
    for (KeyValues* kvValue = (kvRoot)->GetFirstValue(); kvValue != nullptr; kvValue = kvValue->GetNextValue())

// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp (server.dll:0xbe5a00, client.dll:0xc02ab0)
class CKeyValuesTokenReader {
public:
    enum { KEYVALUES_TOKEN_SIZE = 32768 };

    const char* ReadToken(bool& wasQuoted, bool& wasConditional); // src: server.dll:0xbe5a00, client.dll:0xc02ab0

    CKeyValuesErrorSpew* m_pErrorSpew;   // +0x0000
    KeyValues* m_pKeyValues;             // +0x0008
    CUtlBuffer* m_pBuf;                  // +0x0010
    char m_cBuf[KEYVALUES_TOKEN_SIZE];   // +0x0018
    int m_nTokensRead;                   // +0x8018
    bool m_bHasValidToken;               // +0x801c
    bool m_bWasQuoted;                   // +0x801d
    bool m_bWasConditional;              // +0x801e
};
static_assert(offsetof(CKeyValuesTokenReader, m_cBuf) == 0x18, "CKeyValuesTokenReader::m_cBuf");
static_assert(offsetof(CKeyValuesTokenReader, m_nTokensRead) == 0x8018, "CKeyValuesTokenReader::m_nTokensRead");
static_assert(offsetof(CKeyValuesTokenReader, m_bHasValidToken) == 0x801c, "CKeyValuesTokenReader::m_bHasValidToken");

#endif // SOURCE2_TIER1_KEYVALUES_H
