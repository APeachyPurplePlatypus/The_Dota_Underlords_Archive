// src: RTTI CStylePropertyFont@panorama scalar deleting destructor, shape K2 (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CMemberDtor { char m_b; ~CMemberDtor(); };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
template <int kTag> class __declspec(novtable) CCls_b4c170 : public CBaseIn { public: uint64_t unk08; CPurgeable m_M; uint64_t unk18; virtual ~CCls_b4c170() {} };
template class CCls_b4c170<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_b4c170<0>) == 32, "CCls_b4c170 size");
static_assert(offsetof(CCls_b4c170<0>, m_M) == 16, "CCls_b4c170::m_M");
