#include "source2/predictioncopy.h"
#include <new>

// src: guess - SetExists is the presence update in CReferencedFieldPredictionCopyDataOps<CGameSceneNode, 10>::TransferData.
template <typename T>
void CReferencedFieldAccessor<T>::SetExists(bool bExists, bool bDeferAlloc)
{
    constexpr int packedStorage = 1;
    constexpr int packedAlignment = 4;
    if (m_nStorageType == packedStorage) {
        int offset = 0;
        if (bExists) {
            datamap_t* map = m_pMap;
            if (map && !map->m_pOptimizedDataMap)
                PrepareDataMap(map);

            const int packedSize = ((map->m_nPackedSize + (packedAlignment - 1)) / packedAlignment) * packedAlignment;
            if (!bDeferAlloc) {
                auto* packedField = static_cast<uint8_t*>(m_pBuffer->Alloc(packedSize, 0, 0));
                offset = static_cast<int>(packedField - static_cast<uint8_t*>(m_pBuffer->GetBasePtr()));
            } else {
                offset = m_pBuffer->GetWriteOffset();
            }
        }

        if (m_bSpew)
            Msg("%s writing meta data %d\n", m_Path.ToString().Get(), bExists);

        m_pPackedHeader->m_bExists = bExists;
        m_pPackedHeader->m_nOffset = bExists ? offset : 0;
    } else if (!bExists) {
        if (*m_pFieldPtr) {
            delete *m_pFieldPtr;
            *m_pFieldPtr = nullptr;
        }
    } else if (!*m_pFieldPtr) {
        void* storage = g_pMemAlloc->Alloc(sizeof(T));
        *m_pFieldPtr = storage ? new (storage) T : nullptr;
    }
}

template void CReferencedFieldAccessor<CGameSceneNode>::SetExists(bool, bool);
