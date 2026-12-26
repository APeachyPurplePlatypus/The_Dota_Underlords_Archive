// src: RTTI scalar deleting destructor, members [('0x20', True), ('0x28', True), ('0x30', True)] (generated w38_sdd2 gen10)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
template <int kTag> class __declspec(novtable) CCls_11e3f0 : public CBaseOut { public: uint64_t unk08; uint64_t unk10; uint64_t unk18; CPurgeable m_M0; CPurgeable m_M1; CPurgeable m_M2; uint64_t unk38; virtual ~CCls_11e3f0() {} };
template class CCls_11e3f0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_11e3f0<0>) == 64, "CCls_11e3f0 size");
static_assert(offsetof(CCls_11e3f0<0>, m_M0) == 32, "CCls_11e3f0::m_M0");
static_assert(offsetof(CCls_11e3f0<0>, m_M1) == 40, "CCls_11e3f0::m_M1");
static_assert(offsetof(CCls_11e3f0<0>, m_M2) == 48, "CCls_11e3f0::m_M2");
