// src: RTTI scalar deleting destructor, members [('0x40', True), ('0x48', True)] (generated w38_sdd2 gen10)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
template <int kTag> class __declspec(novtable) CCls_1973e0 : public CBaseOut { public: uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; CPurgeable m_M0; CPurgeable m_M1; uint64_t unk50; uint64_t unk58; virtual ~CCls_1973e0() {} };
template class CCls_1973e0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_1973e0<0>) == 96, "CCls_1973e0 size");
static_assert(offsetof(CCls_1973e0<0>, m_M0) == 64, "CCls_1973e0::m_M0");
static_assert(offsetof(CCls_1973e0<0>, m_M1) == 72, "CCls_1973e0::m_M1");
