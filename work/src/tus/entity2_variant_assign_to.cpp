// src: public Source 2 SDK public/variant.h (CVariantBase::AssignTo);
//      str "No free conversion of %s variant to %s right now\n", "float64";
//      verified against server.dll:0xb30f30 (569 B, 3 chunks) / client.dll:0xa5e840 (569 B, 3 chunks)
//                       server.dll:0xb30d90 (402 B, 1 chunk)  / client.dll:0xa5e6a0 (402 B, 1 chunk).
// Canonical recipe: tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include <stdint.h>
#include <string.h>

#include "source2/script_variant_assign_g16.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning
const char* GetFieldTypeName(uint16_t nType);                         // src: server.dll:0x0a3420, client.dll:0x08ea60

static const int16_t SCRIPT_FIELD_CHARACTER = 8;
static const int16_t SCRIPT_FIELD_INT64 = 26;

// server.dll:0xb30f30 / client.dll:0xa5e840 (569 B x 2 = 1,138 B, 3 chunks)
bool CScriptVariantAssign::AssignTo(CScriptVariantAssign* pDest) const {
    pDest->Clear();
    switch (m_nType) {
    case SCRIPT_FIELD_STRING:
        pDest->CopyData(m_pszString, true);
        return true;
    case SCRIPT_FIELD_VECTOR2D:
        pDest->CopyData(*static_cast<const Vector2D*>(m_pHandle));
        return true;
    case SCRIPT_FIELD_VECTOR:
        pDest->AssignVector(*m_pVector, true);
        return true;
    case SCRIPT_FIELD_VECTOR4D:
        pDest->AssignVector4D(*static_cast<const Quaternion*>(m_pHandle), true);
        return true;
    case SCRIPT_FIELD_QANGLE:
        pDest->AssignQAngle(*m_pQAngle, true);
        return true;
    case SCRIPT_FIELD_QUATERNION:
        pDest->CopyData(*static_cast<const Quaternion*>(m_pHandle));
        return true;
    default:
        pDest->m_nType = m_nType;
        pDest->m_pHandle = m_pHandle;
        return true;
    }
}

// server.dll:0xb30d90 / client.dll:0xa5e6a0 (402 B x 2 = 804 B, 1 chunk)
bool CScriptVariantAssign::AssignTo(double* pDest) const {
    if (m_nType == SCRIPT_FIELD_FLOAT64) {
        *pDest = m_double;
        return true;
    }
    if (m_nType == SCRIPT_FIELD_VECTOR || m_nType == SCRIPT_FIELD_QUATERNION ||
        m_nType == SCRIPT_FIELD_VECTOR2D || m_nType == SCRIPT_FIELD_VECTOR4D ||
        m_nType == SCRIPT_FIELD_STRING || m_nType == SCRIPT_FIELD_QANGLE) {
        Warning("No free conversion of %s variant to %s right now\n", GetFieldTypeName(static_cast<uint16_t>(m_nType)), "float64");
        *pDest = 0.0;
        return false;
    }
    switch (m_nType) {
    case SCRIPT_FIELD_VOID:
        *pDest = 0.0;
        return false;
    case SCRIPT_FIELD_INTEGER:
        *pDest = m_int;
        return true;
    case SCRIPT_FIELD_UINT32:
        *pDest = m_uint;
        return true;
    case SCRIPT_FIELD_FLOAT:
        *pDest = m_float;
        return true;
    case SCRIPT_FIELD_INT64:
        *pDest = static_cast<double>(static_cast<int64_t>(m_uint64));
        return true;
    case SCRIPT_FIELD_UINT64:
        *pDest = static_cast<double>(m_uint64);
        return true;
    case SCRIPT_FIELD_FLOAT64:
        *pDest = m_double;
        return true;
    case SCRIPT_FIELD_CHARACTER:
        *pDest = static_cast<signed char>(m_int);
        return true;
    case SCRIPT_FIELD_BOOLEAN:
        *pDest = m_bool;
        return true;
    default:
        return false;
    }
}
