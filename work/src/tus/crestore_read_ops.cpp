// src: public Source SDK game/shared/saverestore.cpp CRestore::ReadEntityPtr /
//      ReadMatrix3x4Worldspace / ReadPositionVector / ReadQAngleWorldspace / ReadFunction;
//      RTTI .?AVCRestore@@ (IRestore vtable server.dll:0xef31c0 / client.dll:0xe514c8);
//      str "Restore underflow!\n", "Failed to find function %s\n"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_entity_handle_lookup.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#endif
#include "source2/mathlib_types.h"
#include "source2/crestore_empty_fields.h"
#include "source2/entity2saverestore.h"

// src: BEGIN_DATADESC(entitytable_t) at server.dll:0x7324a0 (all 13 field names and offsets verified;
//      stride 0xb8 at server.dll:0x73f99e; matches work/src/tus/utlvector_growth_saverestore_types.cpp).
struct entitytable_t {
    int32_t id;                            // +0x00
    int32_t edictindex;                    // +0x04
    int32_t saveentityindex;               // +0x08
    int32_t restoreentityindex;            // +0x0c
    CBaseHandle hEnt;                      // +0x10
    int32_t location;                      // +0x14
    int32_t size;                          // +0x18
    int32_t flags;                         // +0x1c
    const char* classname;                 // +0x20
    const char* globalname;                // +0x28
    const char* entityname;                // +0x30
    Vector landmarkModelSpace;             // +0x38
    CEntityKeyValues m_PrecacheEntityKeys; // +0x48
};
static_assert(offsetof(entitytable_t, hEnt) == 0x10, "entitytable_t::hEnt");
static_assert(offsetof(entitytable_t, m_PrecacheEntityKeys) == 0x48, "entitytable_t::m_PrecacheEntityKeys");
static_assert(sizeof(entitytable_t) == 0xb8, "entitytable_t size");

// src: public Source SDK saverestore.cpp CSaveRestore::EntityFromIndex
static inline CBaseEntity* RestoreEntityFromIndex(const CGameSaveRestoreInfo* pGameInfo, int32_t entityIndex) {
    if (!pGameInfo || entityIndex < 0)
        return nullptr;
    for (int32_t i = 0; i < pGameInfo->m_nCurrentEntityIndex; ++i) {
        const entitytable_t* pTable =
            static_cast<const entitytable_t*>(pGameInfo->m_pCurrentEntity) + i;
        if (pTable->id == entityIndex)
            return EntityInstanceFromHandle(g_pEntityList, pTable->hEnt);
    }
    return nullptr;
}

// src: public Source SDK saverestore.cpp CRestore::BufferReadBytes
static inline void RestoreBufferReadBytes(CSaveRestoreData* pData, void* pOutput, int32_t nSize) {
    if (!pData)
        return;
    int32_t nAvail = pData->m_nBufferSize - pData->m_nSize;
    if (nAvail == 0)
        return;
    if (nSize > nAvail) {
        pData->m_nSize = pData->m_nBufferSize;
        Warning("Restore underflow!\n");
        return;
    }
    if (pOutput)
        memcpy(pOutput, pData->m_pCurrentData, static_cast<size_t>(nSize));
    pData->m_pCurrentData += nSize;
    pData->m_nSize += nSize;
}

// src: public Source SDK saverestore.cpp CRestore::BufferReadString
static inline const char* RestoreBufferReadString(CSaveRestoreData* pData, int32_t nBytes) {
    if (!pData)
        return nullptr;
    const char* pszString = pData->m_pCurrentData;
    int32_t nAvail = pData->m_nBufferSize - pData->m_nSize;
    if (nAvail != 0) {
        if (nBytes > nAvail) {
            pData->m_nSize = pData->m_nBufferSize;
            Warning("Restore underflow!\n");
        } else {
            pData->m_pCurrentData += nBytes;
            pData->m_nSize += nBytes;
        }
    }
    return pszString;
}

// src: public Source SDK saverestore.cpp CRestore::FunctionFromName
static inline void* RestoreFunctionFromName(EmptyDatamap_t* pRootMap, const char* pszFuncName) {
    for (EmptyDatamap_t* pMap = pRootMap; pMap != nullptr; pMap = pMap->m_pBaseMap) {
        for (int32_t i = 0; i < pMap->m_nDataNumFields; ++i) {
            if ((pMap->m_pDataDesc[i].m_nFlags & 0x20) &&
                strcmp(pszFuncName, pMap->m_pDataDesc[i].m_pszFieldName) == 0) {
                return pMap->m_pDataDesc[i].m_pInputFunc;
            }
        }
    }
    Msg("Failed to find function %s\n", pszFuncName);
    return nullptr;
}

// Shared landmark position transform expanded identically in server.dll:0x7407a7 and 0x73e9f9; guess: name
static inline Vector RestoreTransformPosition(const CGameSaveRestoreInfo* pGameInfo, const Vector& vecPos) {
    if (pGameInfo->m_bUseLandmark && pGameInfo->m_pFieldCache) {
        const SaveRestoreLandmarkTransform_t* pTransform =
            static_cast<const SaveRestoreLandmarkTransform_t*>(pGameInfo->m_pFieldCache);
        matrix3x4_t matLocal;
        matrix3x4_t matTemp;
        matrix3x4_t matFinal;
        AngleMatrix(vec3_angle, vecPos, matLocal);
        ConcatTransforms(pTransform->m_matWorldToLandmark, matLocal, matTemp);
        ConcatTransforms(pTransform->m_matLandmarkToWorld, matTemp, matFinal);
        return Vector(matFinal[0][3], matFinal[1][3], matFinal[2][3]);
    }
    return vecPos;
}

// server.dll:0x73f920, client.dll:0x6fef70 (273 B)
int32_t CRestore::ReadEntityPtr(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) {
    int32_t entityArray[1024];
    int32_t nRead = ReadIntArray(entityArray, nCount, nBytes);
    CBaseEntity** ppEntity = static_cast<CBaseEntity**>(pValue);
    for (int32_t i = 0; i < nRead; ++i) {
        ppEntity[i] = RestoreEntityFromIndex(static_cast<const CGameSaveRestoreInfo*>(m_pGameInfo), entityArray[i]);
    }
    if (nRead < nCount) {
        memset(&ppEntity[nRead], 0, static_cast<size_t>(nCount - nRead) * sizeof(CBaseEntity*));
    }
    return nRead;
}

// server.dll:0x73e7e0, client.dll:0x6fde30 (293 B, 3 chunks)
int32_t CRestore::ReadMatrix3x4Worldspace(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) {
    matrix3x4_t* pOut = static_cast<matrix3x4_t*>(pValue);
    for (int32_t i = 0; i < nCount; ++i) {
        matrix3x4_t matRaw;
        RestoreBufferReadBytes(static_cast<CSaveRestoreData*>(m_pSaveData), &matRaw, sizeof(matrix3x4_t));
        CGameSaveRestoreInfo* pGameInfo = static_cast<CGameSaveRestoreInfo*>(m_pGameInfo);
        matrix3x4_t matFinal;
        if (pGameInfo->m_bUseLandmark && pGameInfo->m_pFieldCache) {
            const SaveRestoreLandmarkTransform_t* pTransform =
                static_cast<const SaveRestoreLandmarkTransform_t*>(pGameInfo->m_pFieldCache);
            matrix3x4_t matTemp;
            ConcatTransforms(pTransform->m_matWorldToLandmark, matRaw, matTemp);
            ConcatTransforms(pTransform->m_matLandmarkToWorld, matTemp, matFinal);
        } else {
            matFinal = matRaw;
        }
        pOut[i] = matFinal;
    }
    return nCount;
}

// server.dll:0x740730, client.dll:0x6ffd80 (338 B, 3 chunks)
int32_t CRestore::ReadPositionVectorNamed(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) {
    Vector* pVec = static_cast<Vector*>(pValue);
    int32_t nRead = ReadVectorNamed(pname, pVec, nCount, nBytes);
    for (int32_t i = nRead - 1; i >= 0; --i) {
        if (pVec[i] != vec3_invalid) {
            pVec[i] = RestoreTransformPosition(static_cast<const CGameSaveRestoreInfo*>(m_pGameInfo), pVec[i]);
        }
    }
    return nRead;
}

// server.dll:0x740890, client.dll:0x6ffee0 (288 B, 3 chunks)
int32_t CRestore::ReadQAngleWorldspace(const char* pname, void* pValue, int32_t nCount, int32_t nBytes) {
    QAngle* pAng = static_cast<QAngle*>(pValue);
    int32_t nRead = ReadVectorNamed(pname, pAng, nCount, nBytes);
    for (int32_t i = nRead - 1; i >= 0; --i) {
        const QAngle& angIn = pAng[i];
        QAngle angOut;
        const CGameSaveRestoreInfo* pGameInfo = static_cast<const CGameSaveRestoreInfo*>(m_pGameInfo);
        if (pGameInfo->m_bUseLandmark && pGameInfo->m_pFieldCache) {
            const SaveRestoreLandmarkTransform_t* pTransform =
                static_cast<const SaveRestoreLandmarkTransform_t*>(pGameInfo->m_pFieldCache);
            matrix3x4_t matLocal;
            matrix3x4_t matTemp;
            matrix3x4_t matFinal;
            AngleMatrix(angIn, vec3_origin, matLocal);
            ConcatTransforms(pTransform->m_matWorldToLandmark, matLocal, matTemp);
            ConcatTransforms(pTransform->m_matLandmarkToWorld, matTemp, matFinal);
            MatrixAngles(matFinal, angOut);
        } else {
            memcpy(&angOut, &angIn, sizeof(QAngle));
        }
        pAng[i] = angOut;
    }
    return nRead;
}

// server.dll:0x7409b0, client.dll:0x700000 (288 B, 4 chunks)
int32_t CRestore::ReadFunction(EmptyDatamap_t* pRootMap, void* pValue, int32_t nCount, int32_t nBytes) {
    void** ppFunc = static_cast<void**>(pValue);
    const char* pszFuncName = RestoreBufferReadString(static_cast<CSaveRestoreData*>(m_pSaveData), nBytes);
    if (pszFuncName[0] == '\0') {
        *ppFunc = nullptr;
    } else {
        *ppFunc = RestoreFunctionFromName(pRootMap, pszFuncName);
    }
    return 0;
}
