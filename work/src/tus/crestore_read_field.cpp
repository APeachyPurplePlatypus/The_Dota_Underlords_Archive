// src: public Source SDK game/shared/saverestore.cpp CRestore::ReadField
//      server.dll:0x73fbc0 / client.dll:0x6ff210 (2400 B x 2)
//      str "Attempted to restore FIELD_EMBEDDEDBYREF %s but there is no destination memory\n",
//          " failed to restore %s\n", "Bad field type\n"

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/mathlib_types.h"
#include "source2/color.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#endif
#include "source2/crestore_empty_fields.h"
#include "source2/entity2saverestore.h"
#include "source2/fieldtype.h"
#include "source2/interfaces/iresourcesystem.h"
#include "source2/tier1/resourcename.h"
#include "source2/tier1_resource_name_table.h"

extern Vector vec3_origin; // src: server.dll:0x12557a0, client.dll:0x111d0b0
extern int g_nLogSaveRestore; // src: server.dll:0x1289198, client.dll:0x1136728; guess: name

extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(
    int nChannelID, LoggingSeverity_t eSeverity, const char* pszMessage, ...);

typedef void (*CustomRestoreFunc_t)(const EmptyFieldInfo_t* pFieldInfo, IRestoreDataReader* pRestore, int32_t nBytesAvailable);

// server.dll:0x73fbc0, client.dll:0x6ff210
void CRestore::ReadField(
    const CRestoreBlockHeader& header,
    void* pDest,
    EmptyDatamap_t* pRootMap,
    EmptyFieldDesc_t* pField)
{
    switch (pField->m_nFieldType) {
    case FIELD_FLOAT32:
        ReadFloatArray(pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_FLOAT64:
        ReadInt64Array(pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_STRING:
    case 17: // FIELD_MODELNAME
        ReadStringSymbols(pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_VECTOR:
    case FIELD_QANGLE:
    case 45: // FIELD_VECTOR_WORLDSPACE / network vector
        ReadVectorNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_VECTOR2D:
        ReadVector2DNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_VECTOR4D:
        ReadVector4Named(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_QUATERNION:
        ReadQuaternionNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_INT32:
    case 9: // FIELD_COLOR32
        ReadIntArray(static_cast<int32_t*>(pDest), pField->m_nFieldSize, header.m_nSize);
        break;
    case 26: // FIELD_INT64
        ReadInt64Named(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_UINT32:
        ReadUInt32Array(pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_UINT64:
        ReadUInt64Named(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_BOOLEAN:
        ReadByteArray(pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_INT16:
    case 58: // FIELD_UINT16
        ReadShortArray(static_cast<int16_t*>(pDest), pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_CHARACTER:
    case 57: // FIELD_UINT8
        ReadByteNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 10: { // FIELD_EMBEDDED
        int bByRef = pField->m_nFlags & 0x40;
        if (bByRef && *static_cast<void**>(pDest) == nullptr) {
            SetReadPos(GetPosition() + header.m_nSize);
            Warning("Attempted to restore FIELD_EMBEDDEDBYREF %s but there is no destination memory\n", pField->m_pszFieldName);
            break;
        }
        int nCount = pField->m_nFieldSize;
        if (bByRef) {
            pDest = *static_cast<void**>(pDest);
        }
        while (--nCount >= 0) {
            ReadAll(pDest, pField->m_pEmbeddedMap);
            pDest = static_cast<char*>(pDest) + pField->m_nFieldSizeInBytes;
        }
        break;
    }
    case 11: { // FIELD_CUSTOM
        int nEndPos = GetPosition() + header.m_nSize;
        EmptyFieldInfo_t fieldInfo = {
            pDest,
            static_cast<char*>(pDest) - pField->m_nFieldOffset,
            pField
        };
        pField->m_pSaveRestoreOps->Restore(fieldInfo, static_cast<IRestoreDataReader*>(this));
        SetReadPos(nEndPos);
        break;
    }
    case 63: { // FIELD_CUSTOM_FUNCTION
        GetPosition();
        EmptyFieldInfo_t fieldInfo = {
            pDest,
            static_cast<char*>(pDest) - pField->m_nFieldOffset,
            pField
        };
        reinterpret_cast<CustomRestoreFunc_t>(pField->m_pSaveRestoreOps)(
            &fieldInfo, static_cast<IRestoreDataReader*>(this), header.m_nSize);
        break;
    }
    case 14: // FIELD_POSITION_VECTOR
        ReadPositionVectorNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 15: // FIELD_TIME
        ReadTime(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 16: // FIELD_TICK
        ReadTick(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 19: // FIELD_FUNCTION
        ReadFunction(pRootMap, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 12: // FIELD_CLASSPTR
        ReadEntityPtr(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_EHANDLE:
        ReadEHandle(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 20: // FIELD_VMATRIX
        ReadVMatrixNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 21: // FIELD_VMATRIX_WORLDSPACE
        ReadVMatrixWorldspace(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 62: // FIELD_MATRIX3X4
        ReadMatrix3x4Named(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 22: // FIELD_MATRIX3X4_WORLDSPACE
        ReadMatrix3x4Worldspace(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 40: // FIELD_NETWORK_ORIGIN_CELL_QUANTIZED_VECTOR
        ReadNetworkOriginCellCoordQuantizedVector(false, pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 54: // FIELD_NETWORK_ORIGIN_CELL_QUANTIZED_POSITION_VECTOR
        ReadNetworkOriginCellCoordQuantizedVector(true, pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 43: // FIELD_NETWORK_QUANTIZED_VECTOR
        ReadNetworkedOriginQuantizedVector(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 23: // FIELD_INTERVAL
        ReadIntervalNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 41: // FIELD_RESOURCE
    case 42:
    case 55:
    case 56:
    case 61: {
        int32_t nResIndex = -1;
        ReadIntArray(&nResIndex, 1, header.m_nSize);
        CGameSaveRestoreInfo* pGameInfo = static_cast<CGameSaveRestoreInfo*>(m_pGameInfo);
        const char* pszResourceName = ResourceNameTable_GetString(
            reinterpret_cast<const CResourceNameTable*>(&pGameInfo->m_nModelTableCount),
            nResIndex);
        CResourceName resName(pszResourceName, reinterpret_cast<ResourceType_t>(pField->m_pEmbeddedMap));
        IResourceSystem* pResSystem = g_pResourceSystem;
        ResourceHandle_t hRes = !pResSystem->GetResourceState(resName)
            ? nullptr
            : pResSystem->FindOrRegisterResourceByName(resName, false);
        CStrongHandle<void>* pOutHandle = static_cast<CStrongHandle<void>*>(pDest);
        if (pOutHandle->m_pBinding) {
            if (g_pResourceHandleUtils) {
                if (pOutHandle->m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                    g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                        pOutHandle->m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(pOutHandle));
                --pOutHandle->m_pBinding->m_nRefCount;
                if (g_pResourceHandleUtils && pOutHandle->m_pBinding->m_nRefCount == 0)
                    g_pResourceHandleUtils->DeleteResource(pOutHandle->m_pBinding);
            }
        }
        IResourceHandleUtils* pUtils = g_pResourceHandleUtils;
        pOutHandle->m_pBinding = hRes;
        if (hRes) {
            if (hRes->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                pUtils->ResourceReferenceLeakTracking_AddRef(
                    hRes, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(pOutHandle));
            ++pOutHandle->m_pBinding->m_nRefCount;
        }
        if (!pOutHandle->m_pBinding) {
            if (LoggingSystem_IsChannelEnabled(g_nLogSaveRestore, LS_ASSERT)) {
                LoggingSystem_Log(g_nLogSaveRestore, LS_ASSERT, " failed to restore %s\n", pszResourceName);
            }
        }
        break;
    }
    case 44: // FIELD_NETWORK_QUANTIZED_FLOAT
        ReadNetworkedQuantizedFloat(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 53: // FIELD_UTLSTRING_ARRAY
        ReadUtlStringArray(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case FIELD_UTLSTRINGTOKEN: {
        int32_t nVal;
        ReadIntArray(&nVal, 1, header.m_nSize);
        *static_cast<int32_t*>(pDest) = nVal;
        break;
    }
    case 46: // FIELD_QANGLE_WORLDSPACE
        ReadQAngleWorldspace(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 47: { // FIELD_QUATERNION_WORLDSPACE
        int nCount = ReadQuaternionNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        Quaternion* pQuats = static_cast<Quaternion*>(pDest);
        while (--nCount >= 0) {
            Quaternion& q = pQuats[nCount];
            Quaternion qOut;
            CGameSaveRestoreInfo* pInfo = static_cast<CGameSaveRestoreInfo*>(m_pGameInfo);
            if (pInfo->m_bUseLandmark && pInfo->m_pFieldCache) {
                SaveRestoreLandmarkTransform_t* pTransform =
                    static_cast<SaveRestoreLandmarkTransform_t*>(pInfo->m_pFieldCache);
                matrix3x4_t matLocal;
                matrix3x4_t matTemp;
                matrix3x4_t matFinal;
                QuaternionMatrix(q, vec3_origin, matLocal);
                ConcatTransforms(pTransform->m_matWorldToLandmark, matLocal, matTemp);
                ConcatTransforms(pTransform->m_matLandmarkToWorld, matTemp, matFinal);
                MatrixQuaternion(matFinal, qOut);
            } else {
                qOut = q;
            }
            q = qOut;
        }
        break;
    }
    case 59: // FIELD_UTLSYMBOL
        ReadUtlSymbolNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 60: // FIELD_UTLSYMBOLLARGE
        ReadUtlSymbolLargeNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 64: // FIELD_UTLSTRINGTOKEN_NAMED
        ReadUtlStringTokenNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    case 65: // FIELD_GLOBALSYMBOL
        ReadGlobalSymbolNamed(pField->m_pszFieldName, pDest, pField->m_nFieldSize, header.m_nSize);
        break;
    default:
        Warning("Bad field type\n");
        break;
    }
}
