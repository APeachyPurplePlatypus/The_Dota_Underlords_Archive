// src: guess - CBoneToWorldCache::Init (client.dll:0x60bf60, 339 B, 3 chunks)

#include <string.h>

#include "source2/client_skeleton_bone_setup_helper.h"

void CBoneToWorldCache::Init(int nNumBones) {
    if (nNumBones <= 100) {
        if (m_bHeapAllocated) {
            g_pMemAlloc->Free(m_pMatrices);
            g_pMemAlloc->Free(m_pComputedBits);
        }
        m_pComputedBits = nullptr;
        m_nNumBones = 0;
        m_pMatrices = m_InlineMatrices;
        m_pComputedBits = reinterpret_cast<uint32_t*>(m_InlineComputedBits);
        m_nNumBones = static_cast<uint16_t>(nNumBones);
        m_bHeapAllocated = false;
    } else {
        if (m_bHeapAllocated) {
            g_pMemAlloc->Free(m_pMatrices);
            g_pMemAlloc->Free(m_pComputedBits);
        }
        m_pMatrices = nullptr;
        m_pComputedBits = nullptr;
        m_nNumBones = 0;
        m_bHeapAllocated = false;
        m_pMatrices = new matrix3x4a_t[nNumBones];
        int nWords = (nNumBones + 31) / 32;
        uint32_t* pBits = new uint32_t[nWords];
        memset(pBits, 0, static_cast<size_t>(nWords) * sizeof(uint32_t));
        m_pComputedBits = pBits;
        m_nNumBones = static_cast<uint16_t>(nNumBones);
        m_bHeapAllocated = true;
    }
    memset(m_pComputedBits, 0, ((m_nNumBones + 31) / 32) * sizeof(uint32_t));
}
