// src: RTTI scalar deleting destructor, members [('0x20', True), ('0x28', True)] (generated w38_sdd2 gen10)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
template <int kTag> class CCls_ba81d0 : public CBaseOut { public: uint64_t unk08; uint64_t unk10; uint64_t unk18; CPurgeable m_M0; CPurgeable m_M1; uint64_t unk30; virtual ~CCls_ba81d0() {} };
template class CCls_ba81d0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_ba81d0<0>) == 56, "CCls_ba81d0 size");
static_assert(offsetof(CCls_ba81d0<0>, m_M0) == 32, "CCls_ba81d0::m_M0");
static_assert(offsetof(CCls_ba81d0<0>, m_M1) == 40, "CCls_ba81d0::m_M1");
