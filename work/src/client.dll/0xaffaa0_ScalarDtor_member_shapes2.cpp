// src: RTTI CRadioButton@panorama scalar deleting destructor, shape K4 (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CMemberDtor { char m_b; ~CMemberDtor(); };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
template <int kTag> class CMid_affaa0 : public CBaseOut { public: virtual ~CMid_affaa0() {} };
template <int kTag> class __declspec(novtable) CCls_affaa0 : public CMid_affaa0<kTag> { public: uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; CPurgeable m_M; uint64_t unk48; virtual ~CCls_affaa0() {} };
template class CCls_affaa0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_affaa0<0>) == 80, "CCls_affaa0 size");
static_assert(offsetof(CCls_affaa0<0>, m_M) == 64, "CCls_affaa0::m_M");
