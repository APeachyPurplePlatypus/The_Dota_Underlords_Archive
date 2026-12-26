// src: guess - destructor for 0x100-byte container holding 2 CUtlString, CUtlVector<uint64_t>, 2 SubObj48_t, and CUtlVector<ElemD0_t> (5 chunks, 353 B)
//   server.dll @ 0x198f30 (6B) + 0x198f36 (22B) + 0x198f4c (56B) + 0x198f84 (250B) + 0x19907e (19B)
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct VecDtorInner90_t {
    ~VecDtorInner90_t();
    CUtlVector<uint64_t> m_v00;
    uint64_t m_u18;
    CUtlVector<uint64_t> m_v20;
    CUtlVector<uint64_t> m_v38;
    CUtlVector<uint64_t> m_v50;
    CUtlVector<uint64_t> m_v68;
    CUtlVector<uint64_t> m_v80;
    CUtlVector<uint64_t> m_v98;
    CUtlVector<uint64_t> m_vb0;
};

struct ElemD0_90_t {
    uint64_t m_uId;
    VecDtorInner90_t m_inner;
};

struct SubObj48_90_t {
    ~SubObj48_90_t();
    CUtlVector<uint64_t> m_v00;
    CUtlVector<uint64_t> m_v18;
    CUtlVector<uint64_t> m_v30;
};

struct Container100_t {
    CUtlString m_str00;             // +0x00
    CUtlVector<uint64_t> m_vec08;   // +0x08 (0x18 B)
    CUtlString m_str20;             // +0x20
    uint64_t m_u28;                 // +0x28
    uint64_t m_u30;                 // +0x30
    uint64_t m_u38;                 // +0x38
    uint64_t m_u40;                 // +0x40
    SubObj48_90_t m_sub48;          // +0x48 (0x48 B)
    SubObj48_90_t m_sub90;          // +0x90 (0x48 B)
    uint64_t m_uD8;                 // +0xd8
    uint64_t m_uE0;                 // +0xe0
    CUtlVector<ElemD0_90_t> m_vecE8; // +0xe8 (0x18 B)
    ~Container100_t();
};

static_assert(sizeof(ElemD0_90_t) == 0xd0, "ElemD0_90_t size");
static_assert(sizeof(Container100_t) == 0x100, "Container100_t size");
static_assert(offsetof(Container100_t, m_vecE8) == 0xe8, "m_vecE8 offset");

Container100_t::~Container100_t() {}
