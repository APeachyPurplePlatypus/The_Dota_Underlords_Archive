// src: RTTI CDAC_ML_Bot scalar deleting destructor, shape K2 (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CMemberDtor { char m_b; ~CMemberDtor(); };
struct CBaseOut { virtual ~CBaseOut(); };
struct IDACPlayerBot { virtual ~IDACPlayerBot() {} };
template <int kTag> class __declspec(novtable) CCls_29e010 : public IDACPlayerBot { public: uint64_t unk08; uint64_t unk10; CPurgeable m_M; uint64_t unk20; virtual ~CCls_29e010() {} };
template class CCls_29e010<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_29e010<0>) == 40, "CCls_29e010 size");
static_assert(offsetof(CCls_29e010<0>, m_M) == 24, "CCls_29e010::m_M");
