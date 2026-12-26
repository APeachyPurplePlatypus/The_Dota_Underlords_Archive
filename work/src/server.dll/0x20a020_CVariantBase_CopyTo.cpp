// src: disasm (server.dll:0x20a020..0x20a279, 601 B, 3 CHAININFO chunks);
//      public Source 2 SDK variant.h CVariantBase::CopyTo with arena allocator (Alloc server.dll:0xb36c00, no-op Free);
//      guess - CVariantArenaAllocator, VariantQuat_t.

#include <stdint.h>
#include <string.h>

#include "source2/fieldtype.h"

void* VariantArenaAlloc(int nBytes); // src: server.dll:0xb36c00

struct VariantQuat_t {
    float x;
    float y;
    float z;
    float w;
};

struct CVariantArenaAllocator {
    static void* Allocate(int nBytes) { return VariantArenaAlloc(nBytes); }
    static void Free(void*) {}
};

template <typename CValueAllocator = CVariantArenaAllocator>
class CVariantArenaBase {
public:
    void Free()
    {
        if (m_flags & 1) {
            CValueAllocator::Free(m_pData);
            m_flags &= ~1;
        }
    }

    void Clear()
    {
        Free();
        m_u64 = 0;
        m_type = 0;
    }

    bool CopyTo(CVariantArenaBase* pDest) const;

    union {
        const char* m_pszString;
        const float* m_pflValues;
        const VariantQuat_t* m_pQuat;
        void* m_pData;
        uint64_t m_u64;
    };
    int16_t m_type;
    uint16_t m_flags;
};

template <typename CValueAllocator>
bool CVariantArenaBase<CValueAllocator>::CopyTo(CVariantArenaBase* pDest) const
{
    pDest->Clear();
    switch (m_type) {
    case FIELD_CSTRING: {
        const char* psz = m_pszString;
        pDest->Free();
        pDest->m_type = FIELD_CSTRING;
        if (psz) {
            int nLen = static_cast<int>(strlen(psz)) + 1;
            char* pBuf = static_cast<char*>(CValueAllocator::Allocate(nLen));
            pDest->m_pData = pBuf;
            memcpy(pBuf, psz, nLen);
            pDest->m_flags |= 1;
        }
        return true;
    }
    case FIELD_VECTOR2D: {
        const float* pSrc = m_pflValues;
        pDest->Free();
        pDest->m_type = FIELD_VECTOR2D;
        float* pDst = static_cast<float*>(CValueAllocator::Allocate(8));
        pDest->m_pData = pDst;
        pDst[0] = pSrc[0];
        pDst[1] = pSrc[1];
        pDest->m_flags |= 1;
        return true;
    }
    case FIELD_VECTOR: {
        const float* pSrc = m_pflValues;
        pDest->Free();
        pDest->m_type = FIELD_VECTOR;
        float* pDst = static_cast<float*>(CValueAllocator::Allocate(12));
        pDest->m_pData = pDst;
        pDst[0] = pSrc[0];
        pDst[1] = pSrc[1];
        pDst[2] = pSrc[2];
        pDest->m_flags |= 1;
        return true;
    }
    case 27: { // FIELD_VECTOR4D
        const float* pSrc = m_pflValues;
        pDest->Free();
        pDest->m_type = 27;
        float* pDst = static_cast<float*>(CValueAllocator::Allocate(16));
        pDest->m_pData = pDst;
        pDst[0] = pSrc[0];
        pDst[1] = pSrc[1];
        pDst[2] = pSrc[2];
        pDst[3] = pSrc[3];
        pDest->m_flags |= 1;
        return true;
    }
    case FIELD_QANGLE: {
        const float* pSrc = m_pflValues;
        pDest->Free();
        pDest->m_type = FIELD_QANGLE;
        float* pDst = static_cast<float*>(CValueAllocator::Allocate(12));
        pDest->m_pData = pDst;
        pDst[0] = pSrc[0];
        pDst[1] = pSrc[1];
        pDst[2] = pSrc[2];
        pDest->m_flags |= 1;
        return true;
    }
    case FIELD_QUATERNION: {
        const VariantQuat_t* pSrc = m_pQuat;
        pDest->Free();
        pDest->m_type = FIELD_QUATERNION;
        VariantQuat_t* pDst = static_cast<VariantQuat_t*>(CValueAllocator::Allocate(sizeof(VariantQuat_t)));
        pDest->m_pData = pDst;
        *pDst = *pSrc;
        pDest->m_flags |= 1;
        return true;
    }
    default:
        pDest->m_type = m_type;
        pDest->m_u64 = m_u64;
        return true;
    }
}

template bool CVariantArenaBase<CVariantArenaAllocator>::CopyTo(CVariantArenaBase<CVariantArenaAllocator>*) const;
