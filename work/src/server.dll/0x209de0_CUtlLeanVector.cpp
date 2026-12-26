// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlleanvector.h`,
//            "%s allocation count overflow( %llu > %llu )\n",
//            "%s allocation count overflow( %llu >= %llu )\n", and embedded MSVC __FUNCTION__ signatures);
//      verified against server.dll (0x0b3d30, 0x209de0, 0x209f10, 0x9d9d80) and
//      client.dll (0x08f2a0, 0x08f3d0, 0x5c9bf0, 0x9215d0)
//      on MSVC 14.29.30037 --profile valve (0 extra flags).

#include "../../include/source2/tier1/utlleanvector.h"

struct CAssetModifierCriteria {
    struct CriteriaVal_t {
        uint32_t m_nType;
        uint32_t m_nValue;
        CriteriaVal_t() : m_nType(0) {}
    };
};
static_assert(sizeof(CAssetModifierCriteria::CriteriaVal_t) == 8, "CriteriaVal_t size");

struct texture_use_info_t {
    void* m_pTexture;
    uint16_t m_nUsage;
    texture_use_info_t() : m_pTexture(nullptr) {}
    texture_use_info_t& operator=(const texture_use_info_t& rhs) {
        m_pTexture = rhs.m_pTexture;
        m_nUsage = rhs.m_nUsage;
        return *this;
    }
};
static_assert(sizeof(texture_use_info_t) == 16, "texture_use_info_t size");

template void CUtlLeanVectorFixedGrowableBase<CAssetModifierCriteria::CriteriaVal_t, 8, short>::EnsureCapacity(int);
template void CUtlLeanVectorFixedGrowableBase<texture_use_info_t, 256, short>::EnsureCapacity(int);

template short CUtlLeanVectorFixedGrowable<unsigned int, 3, short>::AddToTail(const unsigned int&);
template unsigned int* CUtlLeanVectorImpl<CUtlLeanVectorFixedGrowableBase<unsigned int, 9, short>, unsigned int, short>::AddToTailGetPtr();
template short CUtlLeanVectorImpl<CUtlLeanVectorFixedGrowableBase<unsigned int, 9, short>, unsigned int, short>::AddToTail();
