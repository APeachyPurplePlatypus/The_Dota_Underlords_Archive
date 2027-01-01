#pragma once
// Bodies of CVariantBase::AssignTo and CVariantBase::ToString. Include this only in a source whose functions need them: a caller
// that is compiled behind such a body knows that the function keeps no pointer to the value (client.dll:0xa6ebb0).
#include <string.h>

#include "mathlib/vector4d.h"
#include "mathlib_types.h"
#include "variant.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int nDestLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);          // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);                                 // src: imp:tier0.dll!Warning
const char* GetFieldTypeName(uint16_t nType); // src: server.dll:0xa3420, client.dll:0x8ea60; guess: name

constexpr uint16_t kVariantOwnsData = 1;

template <int Count, fieldtype_t Type, typename Allocator>
void CopyVariantComponents(CVariantBase<Allocator>& destination, const float* values) {
    destination.Clear();
    destination.m_type = Type;
    float* components = static_cast<float*>(Allocator::Allocate(Count * sizeof(float)));
    destination.m_pData = components;
    for (int i = 0; i < Count; ++i)
        components[i] = values[i];
    destination.m_flags |= kVariantOwnsData;
}

template <typename Allocator>
void CopyVariantString(CVariantBase<Allocator>& destination, const char* value) {
    destination.Clear();
    destination.m_type = FIELD_CSTRING;
    if (!value)
        return;

    const int bytes = static_cast<int>(strlen(value)) + 1;
    destination.m_pData = Allocator::Allocate(bytes);
    memcpy(destination.m_pData, value, bytes);
    destination.m_flags |= kVariantOwnsData;
}

// src: public Source 2 SDK public/variant.h; server.dll:0xa3130, client.dll:0x255250 (749 B)
template <typename CValueAllocator>
bool CVariantBase<CValueAllocator>::AssignTo(CVariantBase* pDest) const {
    pDest->Clear();
    switch (m_type) {
    case FIELD_CSTRING:
        CopyVariantString(*pDest, m_pszString);
        return true;
    case FIELD_VECTOR2D:
        CopyVariantComponents<2, FIELD_VECTOR2D>(*pDest, m_pflValues);
        return true;
    case FIELD_VECTOR:
        CopyVariantComponents<3, FIELD_VECTOR>(*pDest, m_pflValues);
        return true;
    case FIELD_VECTOR4D:
        CopyVariantComponents<4, FIELD_VECTOR4D>(*pDest, m_pflValues);
        return true;
    case FIELD_QANGLE:
        CopyVariantComponents<3, FIELD_QANGLE>(*pDest, m_pflValues);
        return true;
    case FIELD_QUATERNION:
        pDest->CopyData(*static_cast<const Quaternion*>(m_pData), FIELD_QUATERNION);
        return true;
    default:
        pDest->m_type = m_type;
        pDest->m_u64 = m_u64;
        return true;
    }
}

// The value as text; false and an empty text for an empty value or a type without a conversion.
// src: server.dll:0xa35d0, client.dll:0x8ec10 (756 B); str "No conversion from %s to string at the moment!\n". guess: name
template <typename CValueAllocator>
bool CVariantBase<CValueAllocator>::ToString(char* pszBuf, int nBufSize) const {
    switch (m_type) {
    case FIELD_INT32:
        V_snprintf(pszBuf, nBufSize, "%d", m_nValue);
        return true;
    case FIELD_UINT32:
        V_snprintf(pszBuf, nBufSize, "%u", m_uValue);
        return true;
    case FIELD_FLOAT32:
        V_snprintf(pszBuf, nBufSize, "%g", m_flValue);
        return true;
    case FIELD_FLOAT64:
        V_snprintf(pszBuf, nBufSize, "%g", m_dValue);
        return true;
    case FIELD_BOOLEAN:
        V_snprintf(pszBuf, nBufSize, "%s", m_bValue ? "true" : "false");
        return true;
    case FIELD_CHARACTER:
        V_snprintf(pszBuf, nBufSize, "%c", m_cValue);
        return true;
    case FIELD_STRING:
    case FIELD_CSTRING:
        _V_strncpy(pszBuf, m_pszString ? m_pszString : "(null)", nBufSize);
        return true;
    case 26: // FIELD_INT64
        V_snprintf(pszBuf, nBufSize, "%lld", m_nValue64);
        return true;
    case FIELD_UINT64:
        V_snprintf(pszBuf, nBufSize, "%llu", m_u64);
        return true;
    case FIELD_VECTOR2D:
        V_snprintf(pszBuf, nBufSize, "%g %g", m_pflValues[0], m_pflValues[1]);
        return true;
    case FIELD_VECTOR:
    case FIELD_QANGLE:
        V_snprintf(pszBuf, nBufSize, "%g %g %g", m_pflValues[0], m_pflValues[1], m_pflValues[2]);
        return true;
    case FIELD_QUATERNION:
    case FIELD_VECTOR4D:
        V_snprintf(pszBuf, nBufSize, "%g %g %g %g", m_pflValues[0], m_pflValues[1], m_pflValues[2], m_pflValues[3]);
        return true;
    case 9: {
        uint32_t nColor = m_clrValue; // FIELD_COLOR32
        V_snprintf(pszBuf, nBufSize, "%d %d %d %d", (uint8_t)nColor, (uint8_t)(nColor >> 8), (uint8_t)(nColor >> 16), (uint8_t)(nColor >> 24));
        return true;
    }
    case FIELD_VOID:
        pszBuf[0] = '\0';
        return false;
    default:
        Warning("No conversion from %s to string at the moment!\n", GetFieldTypeName(m_type));
        pszBuf[0] = '\0';
        return false;
    }
}
