// src: str "%2d (%d)%s%s::%s - %s", "%2d (%d)%s::%s - %s", "CEntityHandles differ (net %s pred %s)\n"; ConVar "cl_pred_error_verbose"; public Source SDK
//      game/shared/predictioncopy.cpp CPredictionCopy::ReportFieldsDiffer / DescribeFields (here with the field as argument)
#include "source2/predictioncopy.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/entity_class_init.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/fmtstr.h"
#include "source2/tier1/utlstring.h"

#include <stdarg.h>

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int destLen, const char* pFormat, va_list params);

extern ConVar cl_pred_error_verbose; // client.dll:0x11519b0 "Show more field info when spewing prediction errors."

// src: public Source SDK public/datamap.h
enum { FTYPEDESC_KEY = 0x0004, FTYPEDESC_INSENDTABLE = 0x0100, FTYPEDESC_NOERRORCHECK = 0x0400 };

enum { // guess: names; the flags given to the describe callback
    DESCRIBE_NETWORKED = 0x01,
    DESCRIBE_NO_ERROR_CHECK = 0x02,
    DESCRIBE_DIFFERS = 0x04,
    DESCRIBE_WITHIN_TOLERANCE = 0x08,
};

// client.dll:0x319560 (716 B)
void CPredictionCopy::ReportFieldsDiffer(const PredictionFieldDesc_t* pField, const char* fmt, ...) {
    if (pField->m_pField->m_nFlags & FTYPEDESC_NOERRORCHECK)
        return;

    ++m_nErrorCount;

    if (!m_FnDescribe.empty())
        return;

    const char* pszClassName = "empty";
    CUtlString fieldName;
    if (pField->m_pField) {
        fieldName = pField->m_pField->m_pszFieldName ? pField->m_pField->m_pszFieldName : "NULL";
        pszClassName = pField->m_pMap->dataClassName;
        if (pField->m_nElement != -1) {
            fieldName += CFmtStr("[%d]", pField->m_nElement);
            CUtlString elementName;
            if (!m_FnElementName.empty() && m_FnElementName(pField, &elementName) && elementName.Length() > 0) {
                fieldName += "='";
                fieldName += elementName;
                fieldName += "'";
            }
        }
    } else {
        fieldName = "empty";
    }

    va_list argptr;
    char data[4096];
    va_start(argptr, fmt);
    V_vsnprintf(data, sizeof(data), fmt, argptr);
    va_end(argptr);

    bool bUseLongName = cl_pred_error_verbose.GetBool();
    CUtlString longName;
    for (int i = 0; i < m_FieldStack.Count(); ++i) {
        const typedescription_t* pTop = m_FieldStack[i];
        if (!pTop)
            continue;
        if (pTop->m_nFlags & FTYPEDESC_KEY)
            bUseLongName = true;
        longName += pTop->m_pszFieldName ? pTop->m_pszFieldName : "NULL";
        longName += "/";
    }

    if (bUseLongName)
        Msg("%2d (%d)%s%s::%s - %s", m_nErrorCount, m_nEntIndex, longName.String(), pszClassName, fieldName.String(), data);
    else
        Msg("%2d (%d)%s::%s - %s", m_nErrorCount, m_nEntIndex, pszClassName, fieldName.String(), data);
}

// client.dll:0x319830 (453 B)
void CPredictionCopy::DescribeFields(const CFieldPath* pPath, const PredictionFieldDesc_t* pField, difftype_t dt, const char* pszType, const char* fmt, ...) {
    if (m_FnDescribe.empty())
        return;

    const char* pszClassName = "empty";
    CUtlString fieldName;
    CUtlString elementName;
    int nFieldFlags = 0;
    if (pField->m_pField) {
        nFieldFlags = pField->m_pField->m_nFlags;
        fieldName = pField->m_pField->m_pszFieldName ? pField->m_pField->m_pszFieldName : "NULL";
        if (pField->m_nElement != -1) {
            fieldName += CFmtStr("[%d]", pField->m_nElement);
            if (!m_FnElementName.empty())
                m_FnElementName(pField, &elementName);
        }
        pszClassName = pField->m_pMap->dataClassName;
    } else {
        fieldName = "empty";
    }

    va_list argptr;
    char data[4096];
    va_start(argptr, fmt);
    V_vsnprintf(data, sizeof(data), fmt, argptr);
    va_end(argptr);

    int nFlags = 0;
    if (nFieldFlags & FTYPEDESC_INSENDTABLE)
        nFlags |= DESCRIBE_NETWORKED;
    if (nFieldFlags & FTYPEDESC_NOERRORCHECK)
        nFlags |= DESCRIBE_NO_ERROR_CHECK;
    if (dt != IDENTICAL)
        nFlags |= DESCRIBE_DIFFERS;
    if (dt == WITHINTOLERANCE)
        nFlags |= DESCRIBE_WITHIN_TOLERANCE;

    if (!m_FnDescribe.empty())
        m_FnDescribe(pPath, pszClassName, fieldName.String(), pszType, elementName.String(), nFlags, data);
}

// guess: name. "<entry index>:'<class name>'", "<entry index>:null" or "empty"; expanded twice in 0x319100.
inline void AppendEHandleDescription(CUtlString& text, const CEntityHandle& hEntity) {
    if (hEntity.IsValid()) {
        text += CFmtStr("%d:", hEntity.GetEntryIndex());
        if (C_BaseEntity* pEntity = ClientEntityFromHandle(hEntity))
            text += CFmtStr("'%s'", static_cast<const CEntityClass*>(pEntity->m_pEntity->m_pClass)->m_pClassInfo->m_pszClassName);
        else
            text += "null";
    } else {
        text += "empty";
    }
}

// client.dll:0x319100 (658 B)
void CPredictionCopy::DescribeEHandle(const CFieldPath* pPath, const PredictionFieldDesc_t* pField, difftype_t dt, const CEntityHandle* pOut, const CEntityHandle* pIn) {
    CUtlString inText;
    AppendEHandleDescription(inText, *pIn);
    CUtlString outText;
    AppendEHandleDescription(outText, *pOut);
    if (dt == DIFFERS)
        ReportFieldsDiffer(pField, "CEntityHandles differ (net %s pred %s)\n", outText.String(), inText.String());
    DescribeFields(pPath, pField, dt, "CEntityHandle", "%s", outText.String());
}
