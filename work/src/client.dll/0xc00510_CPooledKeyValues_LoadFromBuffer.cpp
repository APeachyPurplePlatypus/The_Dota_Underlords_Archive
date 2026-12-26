// src: tier1/keyvalues.h (CPooledKeyValues::LoadFromBuffer, client.dll:0xc00510, 384 B; twin of server.dll:0xbe33b0)
//      imp:tier0.dll!KeyValuesSystem.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast /Iwork/include.

#include <stddef.h>
#include <stdint.h>

class CUtlBuffer;
class IBaseFileSystem;
typedef bool (*GetSymbolProc_t)(const char* pKey);

struct HKeySymbolLocal {
    uint32_t m_Value;
    HKeySymbolLocal() : m_Value(0xFFFFFFu) {}
    explicit HKeySymbolLocal(uint32_t v) : m_Value(v) {}
    bool operator==(const HKeySymbolLocal& other) const { return m_Value == other.m_Value; }
};

class IKeyValuesSystemLocal {
public:
    virtual void* AllocKeyValuesMemory() = 0;                                                                   // +0x00
    virtual void FreeKeyValuesMemory(void* pMem) = 0;                                                           // +0x08
    virtual HKeySymbolLocal GetSymbolForString(const char* name, bool bCreate = true) = 0;                      // +0x10
    virtual const char* GetStringForSymbol(uint32_t symbol) = 0;                                                // +0x18
    virtual void AddKeyValuesToMemoryLeakList(void* pMem, uint32_t name) = 0;                                   // +0x20
    virtual void RemoveKeyValuesFromMemoryLeakList(void* pMem) = 0;                                             // +0x28
    virtual void SetKeyValuesExpressionSymbol(const char* name, bool bValue) = 0;                               // +0x30
    virtual bool GetKeyValuesExpressionSymbol(const char* name) = 0;                                            // +0x38
    virtual HKeySymbolLocal GetSymbolForStringCaseSensitiveLegacy(HKeySymbolLocal& hCI, const char* name, bool bCreate = true) = 0; // +0x40
    virtual HKeySymbolLocal GetSymbolForStringCaseSensitive(HKeySymbolLocal& hCI, const char* name, bool bCreate = true) = 0;       // +0x48
    virtual HKeySymbolLocal GetCaseInsensitiveSymbol(uint32_t symbol) = 0;                                      // +0x50
    virtual char* AllocKeyValuesString(const char* pStr) = 0;                                                   // +0x58
    virtual void FreeKeyValuesString(char* pStr) = 0;                                                           // +0x60
    virtual wchar_t* AllocKeyValuesWString(const wchar_t* pStr) = 0;                                            // +0x68
    virtual void FreeKeyValuesWString(wchar_t* pStr) = 0;                                                       // +0x70
    virtual void v15() = 0;                                                                                     // +0x78
    virtual void* CreateKeyValuesPool() = 0;                                                                    // +0x80
    virtual void DestroyKeyValuesPool(void* pPool) = 0;                                                         // +0x88
    virtual void* SetCurrentKeyValuesPool(void* pPool) = 0;                                                     // +0x90
};

extern "C" {
__declspec(dllimport) IKeyValuesSystemLocal* KeyValuesSystem(); // src: imp:tier0.dll!KeyValuesSystem
}

#pragma pack(push, 4)
class KeyValues {
public:
    static void* operator new(size_t) {
        return KeyValuesSystem()->AllocKeyValuesMemory();
    }

    explicit KeyValues(const char* setName) {
        m_pSub = nullptr;
        m_pPeer = nullptr;
        m_iKeyName = 0xFFFFFFu;
        m_iDataType = 0;
        m_bHasEscapeSequences = 0;
        m_bAllocatedExternal = 0;
        m_bKeySymbolCaseSensitive = 0;
        m_bSubKey = 0;
        HKeySymbolLocal hCS, hCI;
        hCS = KeyValuesSystem()->GetSymbolForStringCaseSensitive(hCI, setName, true);
        m_iKeyName = hCS.m_Value;
        m_bKeySymbolCaseSensitive = (hCS == hCI);
    }

    bool LoadFromBuffer(const char* resourceName, CUtlBuffer& buf, IBaseFileSystem* pFileSystem,
                        const char* pPathID, GetSymbolProc_t pfnEvaluateSymbolProc); // src: client.dll:0xc001d0

    union {
        KeyValues* m_pSub;
        uint64_t m_u64Value;
    }; // +0x00
    uint32_t m_iKeyName : 24;               // +0x08
    uint32_t m_iDataType : 3;
    uint32_t m_bHasEscapeSequences : 1;
    uint32_t m_bAllocatedExternal : 1;
    uint32_t m_bKeySymbolCaseSensitive : 1;
    uint32_t m_bSubKey : 1;
    uint32_t m_bUnused : 1;
    KeyValues* m_pPeer;                     // +0x0c
};
#pragma pack(pop)
static_assert(sizeof(KeyValues) == 0x14, "KeyValues size");

class CPooledKeyValues {
public:
    CPooledKeyValues() : m_pKeyValues(nullptr), m_pPool(nullptr) {}

    static CPooledKeyValues* LoadFromBuffer(bool bUsesEscapeSequences, const char* resourceName, CUtlBuffer& buf,
                                            IBaseFileSystem* pFileSystem, const char* pPathID,
                                            GetSymbolProc_t pfnEvaluateSymbolProc);

    KeyValues* m_pKeyValues; // +0x00
    void* m_pPool;           // +0x08
};
static_assert(sizeof(CPooledKeyValues) == 0x10, "CPooledKeyValues size");

// client.dll:0xc00510 (384 B)
CPooledKeyValues* CPooledKeyValues::LoadFromBuffer(bool bUsesEscapeSequences, const char* resourceName, CUtlBuffer& buf,
                                                   IBaseFileSystem* pFileSystem, const char* pPathID,
                                                   GetSymbolProc_t pfnEvaluateSymbolProc) {
    CPooledKeyValues* pResult = new CPooledKeyValues();
    pResult->m_pPool = KeyValuesSystem()->CreateKeyValuesPool();
    void* pPrevPool = KeyValuesSystem()->SetCurrentKeyValuesPool(pResult->m_pPool);
    KeyValues* pKV = new KeyValues("");
    pKV->m_bHasEscapeSequences = bUsesEscapeSequences ? 1u : 0u;
    bool bOK = pKV->LoadFromBuffer(resourceName, buf, pFileSystem, pPathID, pfnEvaluateSymbolProc);
    KeyValuesSystem()->SetCurrentKeyValuesPool(pPrevPool);
    pResult->m_pKeyValues = bOK ? pKV : nullptr;
    return pResult;
}
