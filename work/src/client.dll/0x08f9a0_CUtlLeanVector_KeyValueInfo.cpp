// src: str "CUtlLeanVectorImpl<class CUtlLeanVectorBase<struct CEntityKeyValues::KeyValueInfo_t,short>,struct CEntityKeyValues::KeyValueInfo_t,short>::AddToTailGetPtr"
//      (client.dll 0xd06b30), "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlleanvector.h"
// Instances: AddToTailGetPtr (0x8f9a0), AddToTail() (0x8fad0). Uses the local utlleanvector_base_early.h
// (CUtlLeanVectorBase::Base() written with an early return), not the shared utlleanvector.h.

#include "include/utlleanvector_base_early.h"

class CEntityKeyValues {
public:
    // src: str "CEntityKeyValues::KeyValueInfo_t" (class name); member names and types are guesses from the
    // 24-byte stride, the 12-byte zeroing constructor and the pointer callers test at +0x10.
    struct KeyValueInfo_t {
        uint64_t m_nValueData; // guess
        int32_t m_nValueType;  // guess
        int32_t m_nFlags;      // guess
        void* m_pKeyName;      // guess: callers compare it with null
        KeyValueInfo_t() {
            m_nValueType = 0;
            m_nValueData = 0;
        }
    };
};
static_assert(sizeof(CEntityKeyValues::KeyValueInfo_t) == 24, "KeyValueInfo_t size");

typedef CUtlLeanVectorImpl<CUtlLeanVectorBase<CEntityKeyValues::KeyValueInfo_t, short>, CEntityKeyValues::KeyValueInfo_t, short> KeyValueInfoVector_t;
template CEntityKeyValues::KeyValueInfo_t* KeyValueInfoVector_t::AddToTailGetPtr();
template short KeyValueInfoVector_t::AddToTail();
