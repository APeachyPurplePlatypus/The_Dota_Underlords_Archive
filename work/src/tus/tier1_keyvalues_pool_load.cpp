// src: server.dll:0xbe33b0, client.dll:0xc00370 (411 B x2 = 822 B)
// Reconstructed Source 2 Translation Unit: tier1/keyvalues.cpp (pool-scoped LoadFromBuffer helper).
// Canonical recipe: tier1, 14.29.30148 valve /Ob3 /fp:fast /Iwork/include.
#include "../../include/source2/tier1/keyvalues.h"

// src: guess - vtable extension for KeyValuesSystem pool methods (slots 15..18 observed in server.dll:0xbe33b0)
class IKeyValuesSystemPool : public IKeyValuesSystem {
public:
    virtual void Slot15() = 0;                          // +0x78
    virtual void* CreateMemoryPool() = 0;               // +0x80
    virtual void DestroyMemoryPool(void* pPool) = 0;    // +0x88
    virtual void* SetCurrentMemoryPool(void* pPool) = 0;// +0x90
};

// src: guess - 16-byte handle pairing a parsed KeyValues tree with its KeyValuesSystem memory pool
struct KeyValuesPoolHandle {
    KeyValues* m_pKV;   // +0x00
    void* m_pPool;      // +0x08

    KeyValuesPoolHandle() : m_pKV(nullptr), m_pPool(nullptr) {}
};

void* KeyValues::operator new(size_t iAllocSize) { // src: server.dll:0xbdfb60
    return KeyValuesSystem()->AllocKeyValuesMemory();
}

void KeyValues::Init() {
    m_iKeyName = 0xFFFFFF;
    m_iDataType = TYPE_NONE;
    m_pSub = nullptr;
    m_bHasEscapeSequences = 0;
    m_bAllocatedExternal = 0;
    m_bKeySymbolCaseSensitive = 0;
    m_bSubKey = 0;
    m_pPeer = nullptr;
}

void KeyValues::SetName(const char* setName) {
    HKeySymbolTier1 hCaseSensitiveKeyName, hCaseInsensitiveKeyName;
    hCaseSensitiveKeyName = KeyValuesSystem()->GetSymbolForStringCaseSensitive(hCaseInsensitiveKeyName, setName, true);
    m_iKeyName = hCaseSensitiveKeyName.m_Value;
    m_bKeySymbolCaseSensitive = (hCaseSensitiveKeyName == hCaseInsensitiveKeyName);
}

KeyValues::KeyValues(const char* setName) { // src: server.dll:0xbdfa00
    Init();
    SetName(setName);
}

void KeyValues::UsesEscapeSequences(bool state) { // src: server.dll:0xbe8330
    m_bHasEscapeSequences = state;
}

// src: guess - loads a KeyValues tree from CUtlBuffer into a newly created KeyValuesSystem memory pool
KeyValuesPoolHandle* KeyValues_LoadFromBufferInPool(
    bool bUsesEscapeSequences,
    const char* resourceName,
    CUtlBuffer& buf,
    IBaseFileSystem* pFileSystem,
    const char* pPathID,
    GetSymbolProc_t pfnEvaluateSymbolProc,
    KeyValues* pParent) {
    KeyValuesPoolHandle* pHandle = new KeyValuesPoolHandle();
    IKeyValuesSystemPool* pSys = static_cast<IKeyValuesSystemPool*>(KeyValuesSystem());
    pHandle->m_pPool = pSys->CreateMemoryPool();
    void* pOldPool = static_cast<IKeyValuesSystemPool*>(KeyValuesSystem())->SetCurrentMemoryPool(pHandle->m_pPool);

    KeyValues* pKV = new KeyValues("");
    pKV->UsesEscapeSequences(bUsesEscapeSequences);
    bool bLoaded = pKV->LoadFromBuffer(resourceName, buf, pFileSystem, pPathID, pfnEvaluateSymbolProc, nullptr, pParent);

    static_cast<IKeyValuesSystemPool*>(KeyValuesSystem())->SetCurrentMemoryPool(pOldPool);
    pHandle->m_pKV = bLoaded ? pKV : nullptr;
    return pHandle;
}
