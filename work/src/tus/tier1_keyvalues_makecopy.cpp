// tier1/keyvalues.cpp - KeyValues::MakeCopy (3-DLL twin: host.dll:0x29e470, client.dll:0xc00690, server.dll:0xbe36d0).
// src: public/tier1/keyvalues.h + tier1/keyvalues.cpp (SDK 2013 method set)
// Recipe: tier1 area, toolset 14.29.30148 valve /Ob3 /fp:fast
#include "../../include/source2/tier1/keyvalues.h"

// src: guess - out-of-line value copier called at host.dll:0x29e528 (target 0x29cc60)
extern void KeyValues_CopyValue(KeyValues* pDst, const KeyValues* pSrc);

void* KeyValues::operator new(size_t iAllocSize) { // src: server.dll:0xbdfb60
    (void)iAllocSize;
    return KeyValuesSystem()->AllocKeyValuesMemory();
}

void KeyValues::operator delete(void* pMem) { // src: server.dll:0xbdfb80
    KeyValuesSystem()->FreeKeyValuesMemory(pMem);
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

void KeyValues::FreeAllocatedValue() { // src: server.dll:0xbe0f20
    switch (m_iDataType) {
    case TYPE_STRING:
        if (m_sValue) {
            if (m_bAllocatedExternal)
                KeyValuesSystem()->FreeKeyValuesString(m_sValue);
            m_sValue = nullptr;
        }
        break;
    case TYPE_WSTRING:
        if (m_wsValue) {
            if (m_bAllocatedExternal)
                KeyValuesSystem()->FreeKeyValuesWString(m_wsValue);
            m_wsValue = nullptr;
        }
        break;
    case TYPE_UINT64:
        if (m_bAllocatedExternal)
            delete m_pu64Value;
        break;
    default:
        break;
    }
    m_iDataType = TYPE_NONE;
    m_bAllocatedExternal = 0;
    m_bSubKey = 0;
}

void KeyValues::SetFirstSubKey(KeyValues* pSubKey) { // src: server.dll:0xbe1b50
    if (!pSubKey) {
        m_bSubKey = 0;
        return;
    }
    if (m_iDataType != TYPE_NONE)
        FreeAllocatedValue();
    m_pSub = pSubKey;
    m_bSubKey = 1;
}

inline KeyValues* KeyValues::GetFirstSubKey() const {
    if (m_iDataType != TYPE_NONE || !m_bSubKey)
        return nullptr;
    return m_pSub;
}

void KeyValues::CopySubkeys(KeyValues* pParent) const { // src: server.dll:0xbe0120
    KeyValues* pPrev = nullptr;
    for (KeyValues* sub = GetFirstSubKey(); sub != nullptr; sub = sub->m_pPeer) {
        KeyValues* dat = sub->MakeCopy();
        if (pPrev) {
            pPrev->m_pPeer = dat;
        } else {
            pParent->SetFirstSubKey(dat);
        }
        dat->m_pPeer = nullptr;
        pPrev = dat;
    }
}

KeyValues* KeyValues::MakeCopy() const { // src: server.dll:0xbe36d0
    KeyValues* newKeyValue = new KeyValues(nullptr);
    newKeyValue->m_iKeyName = m_iKeyName;
    newKeyValue->m_bKeySymbolCaseSensitive = m_bKeySymbolCaseSensitive;
    KeyValues_CopyValue(newKeyValue, this);

    KeyValues* pPrev = nullptr;
    for (KeyValues* sub = GetFirstSubKey(); sub != nullptr; sub = sub->m_pPeer) {
        KeyValues* dat = sub->MakeCopy();
        if (pPrev) {
            pPrev->m_pPeer = dat;
        } else {
            newKeyValue->SetFirstSubKey(dat);
        }
        dat->m_pPeer = nullptr;
        pPrev = dat;
    }

    return newKeyValue;
}
