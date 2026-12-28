// tier1/keyvalues.cpp - KeyValues members on the canonical shared class (first part: construction, FindKey wrapper,
// typed setters). src: public/tier1/keyvalues.h + tier1/keyvalues.cpp (SDK 2013 method set) adjusted to this build:
// values up to 8 bytes live inside the node, key names are 24-bit symbols from tier0's KeyValuesSystem().
// Library range: server.dll 0xbdf8e0-0xbe8a60, client.dll 0xbfc660-0xc06000, host.dll 0x29c480-0x2a0290.
// Recipe: tier1 area, toolset 14.29.30148 valve /Ob3 /fp:fast (rows recorded before 2026-11-28 night: 14.29, same code).
#include "../../include/source2/tier1/keyvalues.h"
#include "../../include/source2/color.h"
#include "../../include/source2/tier1/utlbuffer.h"

extern "C" {
__declspec(dllimport) int V_atoi(const char* pStr);                                        // src: imp:tier0.dll!V_atoi
__declspec(dllimport) double V_atof(const char* pStr);                                     // src: imp:tier0.dll!V_atof
__declspec(dllimport) int64_t V_wcstoi64(const wchar_t* pStr, wchar_t** ppEnd, int nBase); // src: imp:tier0.dll!V_wcstoi64
__declspec(dllimport) double V_wcstod(const wchar_t* pStr, wchar_t** ppEnd);               // src: imp:tier0.dll!V_wcstod
__declspec(dllimport) int V_sscanf(const char* pBuffer, const char* pFormat, ...);         // src: imp:tier0.dll!V_sscanf
__declspec(dllimport) int V_swscanf(const wchar_t* pBuffer, const wchar_t* pFormat, ...);  // src: imp:tier0.dll!V_swscanf
}

void* KeyValues::operator new(size_t iAllocSize) { // src: server.dll:0xbdfb60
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

KeyValues::~KeyValues() { // src: server.dll:0xbdfac0, host.dll:0x29c480
    RemoveEverything();
    FreeAllocatedValue();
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

KeyValues* KeyValues::FindKey(const char* keyName, bool bCreate) { // src: server.dll:0xbe03b0
    // return the current key if a NULL subkey is asked for
    if (!this)
        return nullptr;
    if (!keyName || !keyName[0])
        return this;

    KeyValues* pParent;
    return FindKeyInternal(keyName, &pParent, bCreate);
}

KeyValues::types_t KeyValues::GetDataType(const char* keyName) { // src: server.dll:0xbe0830
    KeyValues* dat = FindKey(keyName, false);
    if (dat)
        return (types_t)dat->m_iDataType;

    return TYPE_NONE;
}

bool KeyValues::IsEmpty(const char* keyName) { // src: server.dll:0xbe1e30
    KeyValues* dat = FindKey(keyName, false);
    if (!dat)
        return true;

    if (dat->m_iDataType == TYPE_NONE)
        return !(dat->m_bSubKey && dat->m_pSub != nullptr);

    return false;
}

void KeyValues::SetString(const char* keyName, const char* value) { // src: server.dll:0xbe8220
    KeyValues* dat = FindKey(keyName, true);
    if (dat)
        dat->SetStringValue(value);
}

void KeyValues::SetInt(const char* keyName, int value) { // src: server.dll:0xbe8010
    KeyValues* dat = FindKey(keyName, true);
    if (dat) {
        dat->FreeAllocatedValue();
        dat->m_iValue = value;
        dat->m_iDataType = TYPE_INT;
    }
}

void KeyValues::SetUint64(const char* keyName, uint64_t value) { // src: server.dll:0xbe8260
    KeyValues* dat = FindKey(keyName, true);
    if (dat) {
        dat->FreeAllocatedValue();
        dat->m_u64Value = value;
        dat->m_iDataType = TYPE_UINT64;
    }
}

void KeyValues::SetFloat(const char* keyName, float value) { // src: server.dll:0xbe7f40
    KeyValues* dat = FindKey(keyName, true);
    if (dat) {
        dat->FreeAllocatedValue();
        dat->m_flValue = value;
        dat->m_iDataType = TYPE_FLOAT;
    }
}

void KeyValues::SetPtr(const char* keyName, void* value) { // src: server.dll:0xbe8150
    KeyValues* dat = FindKey(keyName, true);
    if (dat) {
        dat->FreeAllocatedValue();
        dat->m_pValue = value;
        dat->m_iDataType = TYPE_PTR;
    }
}

KeyValues* KeyValues::GetFirstSubKey() const { // src: server.dll:0xbe0870
    return (m_iDataType == TYPE_NONE && m_bSubKey) ? m_pSub : nullptr;
}

// Creates a new named subkey at the end of the subkey list; never looks for an existing key of that name.
KeyValues* KeyValues::CreateKey(const char* keyName) { // src: server.dll:0xbdfd10
    KeyValues* pLastChild = nullptr;
    for (KeyValues* pKey = GetFirstSubKey(); pKey; pKey = pKey->m_pPeer)
        pLastChild = pKey;

    KeyValues* dat = new KeyValues(keyName);

    // add into subkey list
    if (pLastChild) {
        pLastChild->m_pPeer = dat;
    } else {
        FreeAllocatedValue();
        if (dat) {
            m_pSub = dat;
            m_bSubKey = 1;
        } else {
            m_bSubKey = 0;
        }
    }
    dat->m_pPeer = nullptr;
    return dat;
}

void KeyValues::AddFloat(const char* keyName, float value) { // src: server.dll:0xbdfbb0
    KeyValues* dat = CreateKey(keyName);
    if (dat) {
        dat->FreeAllocatedValue();
        dat->m_flValue = value;
        dat->m_iDataType = TYPE_FLOAT;
    }
}

void KeyValues::AddInt(const char* keyName, int value) { // src: server.dll:0xbdfc60
    KeyValues* dat = CreateKey(keyName);
    if (dat) {
        dat->FreeAllocatedValue();
        dat->m_iValue = value;
        dat->m_iDataType = TYPE_INT;
    }
}

void KeyValues::AddString(const char* keyName, const char* value) { // src: server.dll:0xbdfe90
    KeyValues* dat = CreateKey(keyName);
    dat->SetStringValue(value);
}

void KeyValues::Clear() { // src: server.dll:0xbdffb0, host.dll:0x29c600
    KeyValues* pSub = GetFirstSubKey();
    if (pSub) {
        delete pSub;
        m_bSubKey = 0;
    }
    FreeAllocatedValue();
}

const char* KeyValues::GetName() const { // src: server.dll:0xbe0b20, host.dll:0x29c9c0
    if (this)
        return KeyValuesSystem()->GetStringForSymbol(m_iKeyName);
    return "";
}

void KeyValues::SetColorValue(Color value) { // src: server.dll:0xbe1730
    FreeAllocatedValue();
    m_iDataType = TYPE_COLOR;
    m_Color[0] = value.r();
    m_Color[1] = value.g();
    m_Color[2] = value.b();
    m_Color[3] = value.a();
}

void KeyValues::SetFloatValue(float flValue) { // src: server.dll:0xbe17f0
    FreeAllocatedValue();
    m_iDataType = TYPE_FLOAT;
    m_flValue = flValue;
}

void KeyValues::SetIntValue(int nValue) { // src: server.dll:0xbe18a0
    FreeAllocatedValue();
    m_iDataType = TYPE_INT;
    m_iValue = nValue;
}

void KeyValues::SetPtrValue(void* pValue) { // src: server.dll:0xbe1940
    FreeAllocatedValue();
    m_iDataType = TYPE_PTR;
    m_pValue = pValue;
}

void KeyValues::SetStringValue(const char* strValue) { // src: server.dll:0xbe19e0
    // make sure we're not storing the WSTRING - as we're converting over to STRING
    if (!strValue) {
        // ensure a valid value
        strValue = "";
    }

    // the new value may point into the value being replaced: keep a copy until it is stored
    int len = (int)strlen(strValue) + 1;
    char* pTemp = nullptr;
    if (m_sValue && m_sValue == strValue) {
        pTemp = (char*)g_pMemAlloc->Alloc(len);
        memcpy(pTemp, strValue, len);
        strValue = pTemp;
    }

    FreeAllocatedValue();

    if ((size_t)len <= sizeof(m_szInline)) {
        memcpy(m_szInline, strValue, (size_t)len);
        m_bAllocatedExternal = 0;
    } else {
        m_sValue = KeyValuesSystem()->AllocKeyValuesString(strValue);
        m_bAllocatedExternal = 1;
    }
    m_iDataType = TYPE_STRING;

    if (pTemp) {
        g_pMemAlloc->Free(pTemp);
    }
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

void KeyValues::SetUint64Value(uint64_t nValue) { // src: server.dll:0xbe1c10
    FreeAllocatedValue();
    m_iDataType = TYPE_UINT64;
    m_u64Value = nValue;
}

void KeyValues::SetWStringValue(const wchar_t* pValue) { // src: server.dll:0xbe1cb0
    if (!pValue) {
        // ensure a valid value
        pValue = L"";
    }

    int len = (int)wcslen(pValue) + 1;
    wchar_t* pTemp = nullptr;
    if (m_wsValue && m_wsValue == pValue) {
        pTemp = (wchar_t*)g_pMemAlloc->Alloc((size_t)len * sizeof(wchar_t));
        memcpy(pTemp, pValue, (size_t)len * sizeof(wchar_t));
        pValue = pTemp;
    }

    FreeAllocatedValue();

    size_t nBytes = (size_t)len * sizeof(wchar_t);
    if (nBytes <= sizeof(m_wszInline)) {
        memcpy(m_wszInline, pValue, nBytes);
        m_bAllocatedExternal = 0;
    } else {
        m_wsValue = KeyValuesSystem()->AllocKeyValuesWString(pValue);
        m_bAllocatedExternal = 1;
    }
    m_iDataType = TYPE_WSTRING;

    if (pTemp) {
        g_pMemAlloc->Free(pTemp);
    }
}

KeyValues::KeyValues(const char* setName, const char* firstKey, const char* firstValue) { // src: server.dll:0xbdf930
    Init();
    SetName(setName);
    SetString(firstKey, firstValue);
}

KeyValues* KeyValues::GetNextKey() const { // src: server.dll:0xbe0b60
    return this ? m_pPeer : nullptr;
}

void KeyValues::SetNextKey(KeyValues* pDat) {
    m_pPeer = pDat;
}

KeyValues* KeyValues::GetFirstTrueSubKey() {
    KeyValues* pRet = this ? GetFirstSubKey() : nullptr;
    while (pRet && pRet->m_iDataType != TYPE_NONE)
        pRet = pRet->m_pPeer;

    return pRet;
}

KeyValues* KeyValues::GetNextTrueSubKey() {
    KeyValues* pRet = this ? m_pPeer : nullptr;
    while (pRet && pRet->m_iDataType != TYPE_NONE)
        pRet = pRet->m_pPeer;

    return pRet;
}

KeyValues* KeyValues::GetFirstValue() {
    KeyValues* pRet = this ? GetFirstSubKey() : nullptr;
    while (pRet && pRet->m_iDataType == TYPE_NONE)
        pRet = pRet->m_pPeer;

    return pRet;
}

KeyValues* KeyValues::GetNextValue() {
    KeyValues* pRet = this ? m_pPeer : nullptr;
    while (pRet && pRet->m_iDataType == TYPE_NONE)
        pRet = pRet->m_pPeer;

    return pRet;
}

// Adds a subkey. Make sure the subkey isn't a child of some other keyvalues
void KeyValues::AddSubKey(KeyValues* pSubkey) { // src: server.dll:0xbdfeb0
    // add into subkey list
    if (GetFirstSubKey() == nullptr) {
        SetFirstSubKey(pSubkey);
    } else {
        KeyValues* pTempDat = GetFirstSubKey();
        while (pTempDat->GetNextKey() != nullptr) {
            pTempDat = pTempDat->GetNextKey();
        }

        pTempDat->SetNextKey(pSubkey);
    }
}

void KeyValues::CopySubkeys(KeyValues* pParent) const { // src: server.dll:0xbe0120
    // recursively copy subkeys
    // Also maintain ordering....
    KeyValues* pPrev = nullptr;
    for (KeyValues* sub = GetFirstSubKey(); sub != nullptr; sub = sub->m_pPeer) {
        // take a copy of the subkey
        KeyValues* dat = sub->MakeCopy();

        // add into subkey list
        if (pPrev) {
            pPrev->m_pPeer = dat;
        } else {
            pParent->SetFirstSubKey(dat);
        }
        dat->m_pPeer = nullptr;
        pPrev = dat;
    }
}


// Get the integer value of a keyName. Default value is returned if the keyName can't be found.
int KeyValues::GetInt(const char* keyName, int defaultValue) { // src: server.dll:0xbe0a50
    KeyValues* dat = FindKey(keyName, false);
    if (dat) {
        switch (dat->m_iDataType) {
        case TYPE_STRING:
            return V_atoi(dat->GetStringValue());
        case TYPE_WSTRING:
            return (int)V_wcstoi64(dat->GetWStringValue(), nullptr, 10);
        case TYPE_FLOAT:
            return (int)dat->m_flValue;
        case TYPE_UINT64:
            // can't convert, since it would lose data
            return 0;
        case TYPE_NONE:
        case TYPE_INT:
        case TYPE_PTR:
        default:
            return dat->m_iValue;
        };
    }
    return defaultValue;
}

// Get the 64-bit unsigned integer value of a keyName. Default value is returned if the keyName can't be found.
uint64_t KeyValues::GetUint64(const char* keyName, uint64_t defaultValue) { // src: client.dll:0xbfdd10, server.dll:0xbe0e10
    KeyValues* dat = FindKey(keyName, false);
    if (dat) {
        switch (dat->m_iDataType) {
        case TYPE_STRING:
            uint64_t iRet;
            iRet = 0;
            V_sscanf(dat->GetStringValue(), "%lld", &iRet);
            return iRet;
        case TYPE_WSTRING:
            uint64_t iRet2;
            iRet2 = 0;
            V_swscanf(dat->GetWStringValue(), L"%lld", &iRet2);
            return iRet2;
        case TYPE_FLOAT:
            return (int)dat->m_flValue;
        case TYPE_PTR:
            return (uint64_t)dat->m_pValue;
        case TYPE_UINT64:
            return dat->GetUint64Value();
        case TYPE_NONE:
        case TYPE_INT:
        default:
            return dat->m_iValue;
        };
    }
    return defaultValue;
}

// Get the float value of a keyName. Default value is returned if the keyName can't be found.
float KeyValues::GetFloat(const char* keyName, float defaultValue) { // src: server.dll:0xbe0910
    KeyValues* dat = FindKey(keyName, false);
    if (dat) {
        switch (dat->m_iDataType) {
        case TYPE_STRING:
            return (float)V_atof(dat->GetStringValue());
        case TYPE_WSTRING:
            return (float)V_wcstod(dat->GetWStringValue(), nullptr);
        case TYPE_FLOAT:
            return dat->m_flValue;
        case TYPE_INT:
            return (float)dat->m_iValue;
        case TYPE_UINT64:
            return (float)dat->GetUint64Value();
        case TYPE_NONE:
        case TYPE_PTR:
        default:
            return 0.0f;
        };
    }
    return defaultValue;
}

// Get the color value of a keyName. Default value is returned if the keyName can't be found.
Color KeyValues::GetColor(const char* keyName, const Color& defaultColor) { // src: server.dll:0xbe06b0
    KeyValues* dat = FindKey(keyName, false);
    if (!dat)
        return defaultColor;

    Color color = defaultColor;
    if (dat->m_iDataType == TYPE_COLOR) {
        return Color(dat->m_Color[0], dat->m_Color[1], dat->m_Color[2], dat->m_Color[3]);
    } else if (dat->m_iDataType == TYPE_FLOAT) {
        color[0] = (unsigned char)dat->m_flValue;
    } else if (dat->m_iDataType == TYPE_INT) {
        color[0] = (unsigned char)dat->m_iValue;
    } else if (dat->m_iDataType == TYPE_STRING) {
        // parse the colors out of the string
        float a = 0.0f, b = 0.0f, c = 0.0f, d = 0.0f;
        V_sscanf(dat->GetStringValue(), "%f %f %f %f", &a, &b, &c, &d);
        color[0] = (unsigned char)a;
        color[1] = (unsigned char)b;
        color[2] = (unsigned char)c;
        color[3] = (unsigned char)d;
    }
    return color;
}

float KeyValues::Internal_GetFloat() { // src: server.dll:0xbe10b0
    switch (m_iDataType) {
    case TYPE_STRING:
        return (float)V_atof(GetStringValue());
    case TYPE_WSTRING:
        return (float)V_wcstod(GetWStringValue(), nullptr);
    case TYPE_FLOAT:
        return m_flValue;
    case TYPE_INT:
        return (float)m_iValue;
    case TYPE_UINT64:
        return (float)GetUint64Value();
    case TYPE_NONE:
    case TYPE_PTR:
    default:
        return 0.0f;
    };
}

// ---- tear-down (RemoveEverything and its users) and the binary read entry ----
// RemoveEverything has five call sites in the shipped file: ~KeyValues, Clear and deleteThis (through their inlined
// destructor), LoadFromBuffer and ReadAsBinary. With fewer than two in this file the compiler expands its body in
// the destructor (276 B instead of 154 B), so ReadAsBinary is what lets all of them come out as shipped
// (work/notes/link-count-holders-lt3.md section 3).

typedef unsigned int CRC32_t;                                            // src: public SDK tier1/checksum_crc.h
void CRC32_Init(CRC32_t* pulCRC);                                        // src: server.dll:0xbfc790
void CRC32_ProcessBuffer(CRC32_t* pulCRC, const void* p, int len);       // src: server.dll:0xbfc7a0
void CRC32_Final(CRC32_t* pulCRC);                                       // src: server.dll:0xbfc780

// src: public SDK tier1/checksum_crc.h
inline CRC32_t CRC32_ProcessSingleBuffer(const void* p, int len) {
    CRC32_t crc;

    CRC32_Init(&crc);
    CRC32_ProcessBuffer(&crc, p, len);
    CRC32_Final(&crc);

    return crc;
}

// guess: constant names. A checksummed binary block starts with the tag "VBKV" and the CRC32 of everything after
// the 8-byte header; a bare block ends with the end-of-keys type byte (11).
static const unsigned int KV_BINARY_POOLED_FORMAT = 0x564b4256; // "VBKV"
static const char KV_BINARY_END_MARKER = 11;

void KeyValues::RemoveEverything() { // src: server.dll:0xbe79c0, client.dll:0xc04a70, host.dll:0x29fce0
    KeyValues* dat;
    KeyValues* datNext = nullptr;
    for (dat = GetFirstSubKey(); dat != nullptr; dat = datNext) {
        datNext = dat->m_pPeer;
        dat->m_pPeer = nullptr;
        delete dat;
    }
    m_bSubKey = 0;

    for (dat = m_pPeer; dat && dat != this; dat = datNext) {
        datNext = dat->m_pPeer;
        dat->m_pPeer = nullptr;
        delete dat;
    }

    FreeAllocatedValue();
}

void KeyValues::deleteThis() { // src: server.dll:0xbe89b0
    delete this;
}

void KeyValues::RemoveSubKey(KeyValues* subKey, bool bDelete, bool) { // src: server.dll:0xbe7ae0, client.dll:0xc04b90, host.dll:0x29fe00
    if (!subKey)
        return;

    // check the list pointer
    if (GetFirstSubKey() == subKey) {
        SetFirstSubKey(subKey->m_pPeer);
    } else {
        // look through the list
        KeyValues* kv = GetFirstSubKey();
        while (kv && kv->m_pPeer) {
            if (kv->m_pPeer == subKey) {
                kv->m_pPeer = subKey->m_pPeer;
                break;
            }
            kv = kv->m_pPeer;
        }
    }

    subKey->m_pPeer = nullptr;

    if (bDelete)
        delete subKey;
}

// The buffer checks of ReadAsBinary. Binary buffers only; a block that starts with the "VBKV" tag carries the CRC32
// of everything after its 8-byte header (the header is consumed here), a bare block must end with the end marker.
// guess: function name, and that the checks are a function of their own: there is no out-of-line copy, but only
//        with the checks behind an inline call does the compiler expand FreeAllocatedValue in the caller as shipped
//        does (written straight into ReadAsBinary the caller keeps a call of it: 265 B instead of 369 B).
static inline bool KeyValues_IsReadableBinaryBuffer(CUtlBuffer& buffer) {
    if (buffer.IsText()) // must be a binary buffer
        return false;

    if (!buffer.IsValid()) // must be valid, no overflows etc
        return false;

    const char* pData = (const char*)buffer.PeekGet();
    if (pData) {
        if (*(const unsigned int*)pData == KV_BINARY_POOLED_FORMAT) {
            if (CRC32_ProcessSingleBuffer(pData + 8, buffer.TellMaxPut() - 8) != *(const unsigned int*)(pData + 4))
                return false;
            buffer.SeekGet(CUtlBuffer::SEEK_CURRENT, 8);
        } else if (pData[buffer.TellPut() - 1] != KV_BINARY_END_MARKER) {
            return false;
        }
    }
    return true;
}

// src: public SDK KeyValues::ReadAsBinary (remove the current content, reset, read), in this build with the
//      recursive reader split off (server.dll:0xbe4d10 takes the buffer and a 0x8000-byte string scratch area that
//      lives in this frame).
bool KeyValues::ReadAsBinary(CUtlBuffer& buffer) { // src: server.dll:0xbe4b90, client.dll:0xc01c40
    if (!KeyValues_IsReadableBinaryBuffer(buffer))
        return false;

    RemoveEverything(); // remove current content

    // reset
    m_iKeyName = 0xFFFFFF;
    FreeAllocatedValue();
    m_bHasEscapeSequences = 0;
    m_pPeer = nullptr;

    char szStringBuffer[0x8000];
    return ReadAsBinary(buffer, szStringBuffer, sizeof(szStringBuffer));
}

void KeyValues::RecursiveMergeKeyValues(KeyValues* baseKV) { // src: server.dll:0xbe6970, client.dll:0xc03a20, host.dll:0x29fb10
    for (KeyValues* baseElement = baseKV->GetFirstSubKey(); baseElement != nullptr; baseElement = baseElement->m_pPeer) {
        bool bFoundMatch = false;
        for (KeyValues* newElement = Internal_GetSubKey(); newElement != nullptr; newElement = newElement->m_pPeer) {
            const char* pszCurName = newElement->GetName();
            const char* pszBaseName = baseElement->GetName();
            if (!strcmp(pszBaseName, pszCurName)) {
                newElement->RecursiveMergeKeyValues(baseElement);
                bFoundMatch = true;
                break;
            }
        }
        if (!bFoundMatch) {
            AddSubKey(baseElement->MakeCopy());
        }
    }
}

void KeyValues::MergeBaseKeys(CUtlVector<KeyValues*>& baseKeys) { // src: server.dll:0xbe3890, client.dll:0xc00850, host.dll:0x29e630
    int c = baseKeys.Count();
    for (int i = 0; i < c; ++i) {
        RecursiveMergeKeyValues(baseKeys[i]);
    }
}
