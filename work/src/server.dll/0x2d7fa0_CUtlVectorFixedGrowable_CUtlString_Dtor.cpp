// src: str (`public/tier1/utlvector.h`) - CUtlVectorFixedGrowable<CUtlString, 8> destructor (1 chunk, 199 B)
//   server.dll @ 0x2d7fa0 (199B)
#include "source2/tier1/kv3.h"

struct StrVecFixed8Owner_t {
    CUtlVectorFixedGrowableKV3<CUtlString, 8> m_vec;
    ~StrVecFixed8Owner_t();
};

StrVecFixed8Owner_t::~StrVecFixed8Owner_t() {
}

static_assert(sizeof(StrVecFixed8Owner_t) == 0x58, "StrVecFixed8Owner_t size");
