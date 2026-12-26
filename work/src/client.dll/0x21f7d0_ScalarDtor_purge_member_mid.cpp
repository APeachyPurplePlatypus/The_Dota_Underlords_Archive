// src: RTTI class with purge-on-destroy member then base destructor (w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CBaseOut { virtual ~CBaseOut(); };
template <int kTag> class CMid_21f7d0 : public CBaseOut { public: virtual ~CMid_21f7d0() {} };
template <int kTag> class CCls_21f7d0 : public CMid_21f7d0<kTag> { public: uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; CPurgeable m_M; uint64_t unk48; virtual ~CCls_21f7d0() {} };
template class CCls_21f7d0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_21f7d0<0>) == 80, "CCls_21f7d0 size");
static_assert(offsetof(CCls_21f7d0<0>, m_M) == 64, "CCls_21f7d0::m_M");
