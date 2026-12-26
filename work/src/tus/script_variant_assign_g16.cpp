// src: disasm server.dll / client.dll CScriptVariant typed assignment & string helpers (5 pairs = 10 rows)
#include "source2/script_variant_assign_g16.h"

void CScriptVariantAssign::AssignVector(const Vector& val, bool bCopy) {
    if (m_nFlags & 1) {
        g_pMemAlloc->Free(m_pHandle);
        m_nFlags &= static_cast<uint16_t>(~1u);
    }
    m_pHandle = nullptr;
    m_nType = SCRIPT_FIELD_VECTOR;
    if (bCopy) {
        Vector* pCopy = static_cast<Vector*>(g_pMemAlloc->Alloc(sizeof(Vector)));
        m_pVector = pCopy;
        pCopy->x = val.x;
        pCopy->y = val.y;
        pCopy->z = val.z;
        m_nFlags |= 1;
    } else {
        m_pVector = &val;
    }
}

void CScriptVariantAssign::AssignVector4D(const Quaternion& val, bool bCopy) {
    if (m_nFlags & 1) {
        g_pMemAlloc->Free(m_pHandle);
        m_nFlags &= static_cast<uint16_t>(~1u);
    }
    m_pHandle = nullptr;
    m_nType = SCRIPT_FIELD_VECTOR4D;
    if (bCopy) {
        Quaternion* pCopy = static_cast<Quaternion*>(g_pMemAlloc->Alloc(sizeof(Quaternion)));
        m_pHandle = pCopy;
        pCopy->x = val.x;
        pCopy->y = val.y;
        pCopy->z = val.z;
        pCopy->w = val.w;
        m_nFlags |= 1;
    } else {
        m_pHandle = const_cast<Quaternion*>(&val);
    }
}

void CScriptVariantAssign::AssignQAngle(const QAngle& val, bool bCopy) {
    if (m_nFlags & 1) {
        g_pMemAlloc->Free(m_pHandle);
        m_nFlags &= static_cast<uint16_t>(~1u);
    }
    m_pHandle = nullptr;
    m_nType = SCRIPT_FIELD_QANGLE;
    if (bCopy) {
        QAngle* pCopy = static_cast<QAngle*>(g_pMemAlloc->Alloc(sizeof(QAngle)));
        m_pQAngle = pCopy;
        pCopy->x = val.x;
        pCopy->y = val.y;
        pCopy->z = val.z;
        m_nFlags |= 1;
    } else {
        m_pQAngle = &val;
    }
}

const char* CScriptVariantAssign::AsCStringFull() const {
    if (m_nType == SCRIPT_FIELD_STRING) {
        return m_pszString;
    }
    if (m_nType == SCRIPT_FIELD_CSTRING) {
        return m_pszString ? m_pszString : "";
    }
    ToString(g_szScriptVariantStrBuf, sizeof(g_szScriptVariantStrBuf));
    return g_szScriptVariantStrBuf;
}

void CScriptVariantStrTarget::AssignFromHolder(const ScriptVariantHolder_t* pHolder) {
    const char* pszVal;
    int16_t nType = pHolder->m_Variant.m_nType;
    if (nType == SCRIPT_FIELD_STRING) {
        pszVal = pHolder->m_Variant.m_pszString;
    } else if (nType == SCRIPT_FIELD_CSTRING) {
        pszVal = pHolder->m_Variant.m_pszString ? pHolder->m_Variant.m_pszString : "";
    } else {
        pHolder->m_Variant.ToString(g_szScriptVariantAssignBuf, sizeof(g_szScriptVariantAssignBuf));
        pszVal = g_szScriptVariantAssignBuf;
    }
    AssignCString(pszVal);
}
