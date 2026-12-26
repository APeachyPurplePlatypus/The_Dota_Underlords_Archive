// src: RTTI (.?AVCRestore@@ in server.dll & client.dll);
//      str "WARNING! Field %s is using the wrong FIELD_ type!\nFix this or you'll see a crash.\n";
//      disasm server.dll:0x73ce50 / client.dll:0x6fc4a0 (4ch, 604 B x2);
//      reads frozen source2/crestore_g11.h read-only.
// Reconstructed Source 2 CRestore::EmptyFields (server & client).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`)

#include <intrin.h>
#include <string.h>

#include "source2/crestore_empty_fields.h"

static inline bool IsClientSideFieldFlag(uint32_t flags) {
    return static_cast<bool>((flags >> 12) & 1u);
}

// server.dll:0x73ce50 (4ch, 604 B)
void CRestoreEmptyFields::EmptyFieldsServer(void* pBaseData, EmptyFieldDesc_t* pFields, int32_t fieldCount) {
    for (int32_t i = 0; i < fieldCount; ++i) {
        EmptyFieldDesc_t* pField = &pFields[i];
        if (!(pField->m_nFlags & 0x2)) {
            continue;
        }
        if (IsGameRestore() && IsClientSideFieldFlag(pField->m_nFlags)) {
            continue;
        }
        if (m_bGlobal && (pField->m_nFlags & 0x1)) {
            continue;
        }
        switch (pField->m_nFieldType) {
        case 0x28:
        case 0x2b:
        case 0x2c:
        case 0x36:
            continue;
        default:
            break;
        }
        char* pOutputData = static_cast<char*>(pBaseData) + pField->m_nFieldOffset;
        switch (pField->m_nFieldType) {
        case 0x0b: {
            EmptyFieldInfo_t info;
            info.m_pField = pOutputData;
            info.m_pBaseObject = pBaseData;
            info.m_pTypeDesc = pField;
            pField->m_pSaveRestoreOps->MakeEmpty(info);
            break;
        }
        case 0x0a: {
            uint32_t nPtrFlag = pField->m_nFlags & 0x40;
            void** ppEmbedded = static_cast<void**>(static_cast<void*>(pOutputData));
            if (nPtrFlag && !*ppEmbedded) {
                break;
            }
            int32_t nCount = pField->m_nFieldSize;
            char* pElem = nPtrFlag ? static_cast<char*>(*ppEmbedded) : pOutputData;
            for (int32_t j = nCount - 1; j >= 0; --j) {
                EmptyFieldsServer(pElem, pField->m_pEmbeddedMap->m_pDataDesc, pField->m_pEmbeddedMap->m_nDataNumFields);
                pElem += pField->m_nFieldSizeInBytes;
            }
            break;
        }
        case 0x29:
        case 0x2a:
        case 0x37:
        case 0x38:
        case 0x3d: {
            RestoreResourceBinding_t** ppBinding =
                static_cast<RestoreResourceBinding_t**>(static_cast<void*>(pOutputData));
            RestoreResourceBinding_t* pBinding = *ppBinding;
            if (pBinding && g_pRestoreResourceSystem) {
                if (pBinding->m_nFlags & 0x20) {
                    g_pRestoreResourceSystem->TrackBindingRelease(pBinding, 2, ppBinding);
                    pBinding = *ppBinding;
                }
                _InterlockedDecrement(&pBinding->m_nRefCount);
                if (g_pRestoreResourceSystem) {
                    if ((*ppBinding)->m_nRefCount == 0) {
                        g_pRestoreResourceSystem->DestroyBinding(*ppBinding);
                    }
                }
            }
            *ppBinding = nullptr;
            break;
        }
        default: {
            int32_t nSize = RestoreFieldTypeSize(pField->m_nFieldType) * pField->m_nFieldSize;
            if (pField->m_nFieldSizeInBytes != nSize) {
                Warning(
                    "WARNING! Field %s is using the wrong FIELD_ type!\nFix this or you'll see a crash.\n",
                    pField->m_pszFieldName);
            }
            int32_t nClearSize = pField->m_nFieldSize * RestoreFieldTypeSize(pField->m_nFieldType);
            int32_t nFill = (pField->m_nFieldType != 0x0d) ? 0 : 0xFF;
            memset(pOutputData, nFill, nClearSize);
            break;
        }
        }
    }
}

// client.dll:0x6fc4a0 (4ch, 604 B)
void CRestoreEmptyFields::EmptyFieldsClient(void* pBaseData, EmptyFieldDesc_t* pFields, int32_t fieldCount) {
    for (int32_t i = 0; i < fieldCount; ++i) {
        EmptyFieldDesc_t* pField = &pFields[i];
        if (!(pField->m_nFlags & 0x2)) {
            continue;
        }
        if (IsGameRestore() && !IsClientSideFieldFlag(pField->m_nFlags)) {
            continue;
        }
        if (m_bGlobal && (pField->m_nFlags & 0x1)) {
            continue;
        }
        switch (pField->m_nFieldType) {
        case 0x28:
        case 0x2b:
        case 0x2c:
        case 0x36:
            continue;
        default:
            break;
        }
        char* pOutputData = static_cast<char*>(pBaseData) + pField->m_nFieldOffset;
        switch (pField->m_nFieldType) {
        case 0x0b: {
            EmptyFieldInfo_t info;
            info.m_pField = pOutputData;
            info.m_pBaseObject = pBaseData;
            info.m_pTypeDesc = pField;
            pField->m_pSaveRestoreOps->MakeEmpty(info);
            break;
        }
        case 0x0a: {
            uint32_t nPtrFlag = pField->m_nFlags & 0x40;
            void** ppEmbedded = static_cast<void**>(static_cast<void*>(pOutputData));
            if (nPtrFlag && !*ppEmbedded) {
                break;
            }
            int32_t nCount = pField->m_nFieldSize;
            char* pElem = nPtrFlag ? static_cast<char*>(*ppEmbedded) : pOutputData;
            for (int32_t j = nCount - 1; j >= 0; --j) {
                EmptyFieldsServer(pElem, pField->m_pEmbeddedMap->m_pDataDesc, pField->m_pEmbeddedMap->m_nDataNumFields);
                pElem += pField->m_nFieldSizeInBytes;
            }
            break;
        }
        case 0x29:
        case 0x2a:
        case 0x37:
        case 0x38:
        case 0x3d: {
            RestoreResourceBinding_t** ppBinding =
                static_cast<RestoreResourceBinding_t**>(static_cast<void*>(pOutputData));
            RestoreResourceBinding_t* pBinding = *ppBinding;
            if (pBinding && g_pRestoreResourceSystem) {
                if (pBinding->m_nFlags & 0x20) {
                    g_pRestoreResourceSystem->TrackBindingRelease(pBinding, 2, ppBinding);
                    pBinding = *ppBinding;
                }
                _InterlockedDecrement(&pBinding->m_nRefCount);
                if (g_pRestoreResourceSystem) {
                    if ((*ppBinding)->m_nRefCount == 0) {
                        g_pRestoreResourceSystem->DestroyBinding(*ppBinding);
                    }
                }
            }
            *ppBinding = nullptr;
            break;
        }
        default: {
            int32_t nSize = RestoreFieldTypeSize(pField->m_nFieldType) * pField->m_nFieldSize;
            if (pField->m_nFieldSizeInBytes != nSize) {
                Warning(
                    "WARNING! Field %s is using the wrong FIELD_ type!\nFix this or you'll see a crash.\n",
                    pField->m_pszFieldName);
            }
            int32_t nClearSize = pField->m_nFieldSize * RestoreFieldTypeSize(pField->m_nFieldType);
            int32_t nFill = (pField->m_nFieldType != 0x0d) ? 0 : 0xFF;
            memset(pOutputData, nFill, nClearSize);
            break;
        }
        }
    }
}
