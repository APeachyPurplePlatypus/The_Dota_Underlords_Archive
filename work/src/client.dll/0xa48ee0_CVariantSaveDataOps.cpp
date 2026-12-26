// src: RTTI (.?AVCVariantSaveDataOps@@, .?AVISaveRestoreOps@@ in client.dll & server.dll)
//      str "Bad type %d in saved CVariant\n" @ 0xcabb50
// Reconstructed Source 2 CVariantSaveDataOps method (2-DLL, 6 RVAs / +1,124 B):
//   Save (client:0xa48ee0 [3-ch 562 B] / server:0xb1a780 [3-ch 562 B]).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../../include/source2/variant_savedataops.h"

// client.dll:0xa48ee0 (3-ch 562 B) / server.dll:0xb1a780 (3-ch 562 B)
void CVariantSaveDataOps::Save(const CVarSaveFieldInfo& fieldInfo, IVarSave* pSave) {
    CVarVariant* pVariant = static_cast<CVarVariant*>(fieldInfo.m_pField);
    int32_t nSaveType = static_cast<uint8_t>(pVariant->m_fieldType);
    pSave->WriteInt(&nSaveType, 1);

    uint8_t nType = static_cast<uint8_t>(pVariant->m_fieldType);
    switch (nType) {
    case 0:
        break;
    case 6:
        pSave->WriteFields(fieldInfo.m_pTypeDesc->m_pszFieldName, pVariant, nullptr, &g_VarBoolDesc, 1);
        break;
    case 5:
        pSave->WriteFields(fieldInfo.m_pTypeDesc->m_pszFieldName, pVariant, nullptr, &g_VarIntDesc, 1);
        break;
    case 33:
        pSave->WriteFields(fieldInfo.m_pTypeDesc->m_pszFieldName, pVariant, nullptr, &g_VarUInt64Desc, 1);
        break;
    case 1:
        pSave->WriteFields(fieldInfo.m_pTypeDesc->m_pszFieldName, pVariant, nullptr, &g_VarFloatDesc, 1);
        break;
    case 13:
        pSave->WriteFields(fieldInfo.m_pTypeDesc->m_pszFieldName, pVariant, nullptr, &g_VarEHandleDesc, 1);
        break;
    case 2:
    case 30: {
        const char* pszPooled = g_pVarEntitySystem->AllocPooledString(pVariant->GetString());
        pSave->WriteFields(fieldInfo.m_pTypeDesc->m_pszFieldName, &pszPooled, nullptr, &g_VarStringDesc, 1);
        break;
    }
    case 9:
        pSave->WriteFields(fieldInfo.m_pTypeDesc->m_pszFieldName, pVariant, nullptr, &g_VarColorDesc, 1);
        break;
    case 3: {
        CVarVec3 v;
        pVariant->ReadVec3(&v);
        pSave->WriteFields(fieldInfo.m_pTypeDesc->m_pszFieldName, &v, nullptr, &g_VarVectorDesc, 1);
        break;
    }
    case 14: {
        CVarVec3 v;
        pVariant->ReadVec3(&v);
        pSave->WriteFields(fieldInfo.m_pTypeDesc->m_pszFieldName, &v, nullptr, &g_VarQAngleDesc, 1);
        break;
    }
    default:
        Warning("Bad type %d in saved CVariant\n", nType);
        break;
    }
}
