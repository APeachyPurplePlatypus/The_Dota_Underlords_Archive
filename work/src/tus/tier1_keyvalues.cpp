// src: public/tier1/keyvalues.h, tier1/keyvalues.cpp
//      host.dll:0x29c480, 0x29c600, 0x29c9c0, 0x29cbc0, 0x29cd70, 0x29ce30, 0x29cee0, 0x29cf80, 0x29d020, 0x29d190, 0x29d250, 0x29d2f0
// Reconstructed Source 2 Translation Unit: tier1/keyvalues.cpp (dtor, Clear, GetName, value setters)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/keyvalues.h"

CKeyValuesTier1::~CKeyValuesTier1() { // src: host.dll:0x29c480 (154B x3)
    RemoveEverything();
    KV_CLEAR_VALUE_BODY(this);
}

void CKeyValuesTier1::Clear() { // src: host.dll:0x29c600 (357B x3)
    CKeyValuesTier1* pSub = (m_iDataType == TYPE_NONE && m_bSubKey) ? m_pSub : nullptr;
    if (pSub) {
        delete pSub;
        m_bSubKey = 0;
    }
    KV_CLEAR_VALUE_BODY(this);
}

const char* CKeyValuesTier1::GetName(const CKeyValuesTier1* pKV) { // src: host.dll:0x29c9c0 (57B x3)
    if (pKV) {
        return KeyValuesSystem()->GetStringForSymbol(pKV->m_iKeyName);
    }
    return "";
}

void CKeyValuesTier1::FreeAllocatedValue() { // src: host.dll:0x29cbc0 (149B x3)
    KV_CLEAR_VALUE_BODY(this);
}

void CKeyValuesTier1::SetColorValue(ColorKV value) { // src: host.dll:0x29cd70 (186B x3)
    KV_CLEAR_VALUE_BODY(this);
    m_iDataType = TYPE_COLOR;
    m_Color[0] = value.r;
    m_Color[1] = value.g;
    m_Color[2] = value.b;
    m_Color[3] = value.a;
}

void CKeyValuesTier1::SetFloatValue(float value) { // src: host.dll:0x29ce30 (162B x3)
    KV_CLEAR_VALUE_BODY(this);
    m_iDataType = TYPE_FLOAT;
    m_flValue = value;
}

void CKeyValuesTier1::SetIntValue(int value) { // src: host.dll:0x29cee0 (158B x3)
    KV_CLEAR_VALUE_BODY(this);
    m_iDataType = TYPE_INT;
    m_iValue = value;
}

void CKeyValuesTier1::SetPtrValue(void* value) { // src: host.dll:0x29cf80 (153B x3)
    KV_CLEAR_VALUE_NOZERO_BODY(this);
    m_iDataType = TYPE_NONE;
    m_bAllocatedExternal = 0;
    m_bSubKey = 0;
    m_iDataType = TYPE_PTR;
    m_pValue = value;
}

void CKeyValuesTier1::SetStringValue(const char* value) { // src: host.dll:0x29d020 (366B x3)
    if (!value) {
        value = "";
    }
    int nLen = (int)strlen(value) + 1;
    char* pTemp = nullptr;
    if (m_sValue && m_sValue == value) {
        pTemp = (char*)g_pMemAlloc->Alloc(nLen);
        memcpy(pTemp, value, nLen);
        value = pTemp;
    }

    KV_CLEAR_VALUE_BODY(this);

    if ((size_t)nLen <= sizeof(m_szInline)) {
        memcpy(m_szInline, value, (size_t)nLen);
        m_bAllocatedExternal = 0;
    } else {
        m_sValue = KeyValuesSystem()->AllocKeyValuesString(value);
        m_bAllocatedExternal = 1;
    }
    m_iDataType = TYPE_STRING;

    if (pTemp) {
        g_pMemAlloc->Free(pTemp);
    }
}

void CKeyValuesTier1::SetFirstSubKey(CKeyValuesTier1* pSub) { // src: host.dll:0x29d190 (184B x3)
    if (!pSub) {
        m_bSubKey = 0;
        return;
    }
    if (m_iDataType != TYPE_NONE) {
        KV_CLEAR_VALUE_NOZERO_BODY(this);
        m_iDataType = TYPE_NONE;
        m_bAllocatedExternal = 0;
        m_bSubKey = 0;
    }
    m_pSub = pSub;
    m_bSubKey = 1;
}

void CKeyValuesTier1::SetUint64Value(uint64_t value) { // src: host.dll:0x29d250 (153B x3)
    KV_CLEAR_VALUE_NOZERO_BODY(this);
    m_iDataType = TYPE_NONE;
    m_bAllocatedExternal = 0;
    m_bSubKey = 0;
    m_iDataType = TYPE_UINT64;
    m_u64Value = value;
}

void CKeyValuesTier1::SetWStringValue(const wchar_t* value) { // src: host.dll:0x29d2f0 (374B x3)
    if (!value) {
        value = L"";
    }
    int nLen = (int)wcslen(value) + 1;
    wchar_t* pTemp = nullptr;
    if (m_wsValue && m_wsValue == value) {
        pTemp = (wchar_t*)g_pMemAlloc->Alloc((size_t)nLen * sizeof(wchar_t));
        memcpy(pTemp, value, (size_t)nLen * sizeof(wchar_t));
        value = pTemp;
    }

    KV_CLEAR_VALUE_BODY(this);

    size_t nBytes = (size_t)nLen * sizeof(wchar_t);
    if (nBytes <= sizeof(m_wszInline)) {
        memcpy(m_wszInline, value, nBytes);
        m_bAllocatedExternal = 0;
    } else {
        m_wsValue = KeyValuesSystem()->AllocKeyValuesWString(value);
        m_bAllocatedExternal = 1;
    }
    m_iDataType = TYPE_WSTRING;

    if (pTemp) {
        g_pMemAlloc->Free(pTemp);
    }
}
