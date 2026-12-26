// src: guess - CUtlVector<T>::InsertMultipleBefore(int, int) out-of-line instantiations (batch 17 game domain)
#include <cstdint>
#include <cstring>
#include "source2/tier1/utlvector.h"

struct B17S64Complex {
    uint64_t m_a;
    uint64_t m_b;
    uint64_t m_c;
    uint32_t m_d;
    uint32_t m_e;
    uint64_t m_f;
    uint64_t m_g;
    uint64_t m_h;
    uint8_t m_i;
    B17S64Complex() {
        m_a = 0;
        m_b = 0;
        m_c = 0;
        m_e = 0x07000000;
        m_d = 0;
        m_i = 0;
    }
};
static_assert(sizeof(B17S64Complex) == 64, "B17S64Complex size");

struct B17S32Neg1D8Q16Q24 {
    int32_t m_a;
    uint32_t m_extra;
    uint32_t m_b;
    uint64_t m_c;
    uint64_t m_d;
    B17S32Neg1D8Q16Q24() : m_a(-1), m_b(0), m_c(0), m_d(0) {}
};
static_assert(sizeof(B17S32Neg1D8Q16Q24) == 32, "B17S32Neg1D8Q16Q24 size");

// src: RTTI .?AUinteractions_data_t@@
struct interactions_data_t {
    virtual ~interactions_data_t();
    int32_t m_id;
    uint64_t m_q10;
    uint64_t m_q18;
    uint64_t m_q20;
    uint64_t m_q28;
    uint64_t m_q30;
    uint64_t m_q38;
    uint16_t m_w40;
    uint64_t m_q48;
    uint64_t m_q50;
    uint64_t m_q58;
    uint64_t m_q60;
    uint32_t m_d68;
    interactions_data_t()
        : m_id(-1), m_q10(0), m_q18(0), m_q20(0), m_q28(0), m_q30(0), m_q38(0),
          m_w40(0), m_q48(0), m_q50(0), m_q58(0), m_q60(0), m_d68(0) {}
};
static_assert(sizeof(interactions_data_t) == 0x70, "interactions_data_t size");

template int CUtlVector<B17S64Complex>::InsertMultipleBefore(int, int);
template int CUtlVector<B17S32Neg1D8Q16Q24>::InsertMultipleBefore(int, int);
template int CUtlVector<interactions_data_t>::InsertMultipleBefore(int, int);
