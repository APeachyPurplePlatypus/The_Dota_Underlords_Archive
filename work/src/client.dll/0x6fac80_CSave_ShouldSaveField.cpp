// src: RTTI (.?AVCSave@@ in client.dll & server.dll);
//      str "WARNING! Field %s is using the wrong FIELD_ type!\nFix this or you'll see a crash.\n";
//      disasm client.dll:0x6fac80 (1ch, 674 B; server variant at server.dll:0x73b630 inverts the 0x1000 flag check).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include <stdint.h>

#include "source2/csave_block_ops.h"
#include "source2/crestore_empty_fields.h"

// client.dll:0x6fac80 (674 B)
bool CSave::ShouldSaveField(const void* pData, const EmptyFieldDesc_t* pField)
{
    uint8_t fieldType = pField->m_nFieldType;
    if (fieldType == 0) {
        return false;
    }

    uint32_t flags = pField->m_nFlags;
    if ((flags & 0x280000) != 0) {
        return false;
    }

    bool bSave = (flags & 0x0002) != 0;
    if (!bSave) {
        return false;
    }

    if (m_bNetworkedEntity) {
        bool bClientOnly = (flags & 0x1000) != 0;
        if (!bClientOnly) {
            return false;
        }
    }

    switch (fieldType) {
    case 10: { // FIELD_EMBEDDED
        uint32_t nPtrFlag = flags & 0x40;
        if (nPtrFlag && pField->m_nFieldSize != 1) {
            return false;
        }
        EmptyDatamap_t* pMap = pField->m_pEmbeddedMap;
        if (!pMap || !pData) {
            return false;
        }
        if (nPtrFlag && *static_cast<const void* const*>(pData) == nullptr) {
            return false;
        }
        if (pMap->m_pBaseMap != nullptr) {
            return true;
        }
        int32_t nCount = pField->m_nFieldSize;
        const uint8_t* pCur = nPtrFlag ? *static_cast<const uint8_t* const*>(pData) : static_cast<const uint8_t*>(pData);
        while (--nCount >= 0) {
            EmptyDatamap_t* pSubMap = pField->m_pEmbeddedMap;
            EmptyFieldDesc_t* pDesc = pSubMap->m_pDataDesc;
            EmptyFieldDesc_t* pEnd = pDesc + pSubMap->m_nDataNumFields;
            for (; pDesc < pEnd; ++pDesc) {
                if (ShouldSaveField(pCur + pDesc->m_nFieldOffset, pDesc)) {
                    return true;
                }
            }
            pCur += pField->m_nFieldSizeInBytes;
        }
        return false;
    }

    case 11: { // FIELD_CUSTOM
        if (!pData) {
            return false;
        }
        EmptyFieldInfo_t info;
        info.m_pField = const_cast<void*>(pData);
        info.m_pBaseObject = const_cast<uint8_t*>(static_cast<const uint8_t*>(pData) - pField->m_nFieldOffset);
        info.m_pTypeDesc = const_cast<EmptyFieldDesc_t*>(pField);
        if (pField->m_pSaveRestoreOps->IsEmpty(info)) {
            return false;
        }
        return true;
    }

    case 13: { // FIELD_EHANDLE
        if (!pData) {
            return false;
        }
        int32_t nTypeSize = RestoreFieldTypeSize(fieldType);
        if (pField->m_nFieldSizeInBytes != pField->m_nFieldSize * nTypeSize) {
            Warning("WARNING! Field %s is using the wrong FIELD_ type!\nFix this or you'll see a crash.\n", pField->m_pszFieldName);
        }
        const int32_t* pHandles = static_cast<const int32_t*>(pData);
        for (int32_t i = 0; i < pField->m_nFieldSize; ++i, ++pHandles) {
            if (*pHandles != -1) {
                return true;
            }
        }
        return false;
    }

    case 14:
    case 21:
    case 22:
    case 46:
    case 54:
        return true;

    case 63:
        return false;

    default: {
        if (!pData) {
            return false;
        }
        int32_t nTypeSize = RestoreFieldTypeSize(fieldType);
        if (pField->m_nFieldSizeInBytes != pField->m_nFieldSize * nTypeSize) {
            Warning("WARNING! Field %s is using the wrong FIELD_ type!\nFix this or you'll see a crash.\n", pField->m_pszFieldName);
        }
        int32_t nBytes = RestoreFieldTypeSize(pField->m_nFieldType) * pField->m_nFieldSize;
        if (nBytes != 4) {
            const uint8_t* pBytes = static_cast<const uint8_t*>(pData);
            const uint8_t* pEnd = pBytes + nBytes;
            while (pBytes < pEnd) {
                if (*pBytes++ != 0) {
                    return true;
                }
            }
            return false;
        } else {
            if (*static_cast<const int32_t*>(pData) != 0) {
                return true;
            }
            return false;
        }
    }
    }
}
