// src: str "CTSListBase::CTSListBase", tslist.h line 0x76 (public tier0/tslist.h)
//   dynamic initialisers of two file-scope lists: host.dll:0x2f50 (object 0x3a92b0), 0x3040 (object 0x3a9290), 225 B each
// The constructor is written inline as in the original header; source2/tier0_tslist_g13.h declares it out of line.

#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/tier1/utlmemory.h"

#define TIER0_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier0\\"

struct TSLNodeBase_t {
    TSLNodeBase_t* Next;
};

struct alignas(16) TSLHead_t {
    TSLNodeBase_t* Next;
    int64_t m_nDepthSeq;
};
static_assert(sizeof(TSLHead_t) == 16, "TSLHead_t size");

class CTSListBase {
public:
    CTSListBase() {
        if (((size_t)&m_Head) % 16 != 0) {
            UTL_ERROR(TIER0_PATH "tslist.h", 0x76, "CTSListBase::CTSListBase", "CTSListBase: Misaligned list\n");
        }
        // Next and depth / sequence are cleared as one 128-bit value
        _mm_store_si128((__m128i*)&m_Head, _mm_setzero_si128());
    }
    ~CTSListBase() { Detach(); }

    TSLNodeBase_t* Detach();

private:
    TSLHead_t m_Head;
};

static CTSListBase s_FreeListA; // guess: name and use
static CTSListBase s_FreeListB; // guess: name and use
