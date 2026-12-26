// src: str "CTSListBase::CTSListBase", tslist.h line 0x76 (public tier0/tslist.h)
//   dynamic initialisers of three file-scope lists, 225 B each, server.dll / client.dll
//     s_NodePool   0x94ba0 (object 0x125ba40) / 0x735d0 (0x112de00); its atexit destructor 0xc4acf0 pops and frees every node
//     s_FreeListA  0x94c90 (object 0x125ba90) / 0x73780 (0x112df50); its atexit destructor 0xc4ae00 only detaches the list
//     s_FreeListB  0x94d80 (object 0x125ba70) / 0x73870 (0x112df30); atexit destructor 0xc4ae90, as above
// Same constructor form as work/src/host.dll/0x002f50_TSList_StaticInit.cpp.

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

    TSLNodeBase_t* Pop();
    TSLNodeBase_t* Detach();

private:
    TSLHead_t m_Head;
};

// src: public SDK tier0/tslist.h CTSPool: the destructor frees the pooled nodes
template <class T>
class CTSPool : public CTSListBase {
public:
    struct Node_t : public TSLNodeBase_t {
        T elem;
    };

    ~CTSPool() { Purge(); }

    void Purge() {
        while (Node_t* pNode = static_cast<Node_t*>(Pop()))
            delete pNode;
    }
};

static CTSPool<void*> s_NodePool; // guess: name and element type
static CTSListBase s_FreeListA;   // guess: name and use
static CTSListBase s_FreeListB;   // guess: name and use
