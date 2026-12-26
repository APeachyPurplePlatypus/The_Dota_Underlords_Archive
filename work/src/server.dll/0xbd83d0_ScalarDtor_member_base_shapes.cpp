// src: RTTI Crr2Payload scalar deleting destructor, P3 (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CMemberDtor { char m_b; ~CMemberDtor(); };
struct CBaseDtor { virtual ~CBaseDtor(); };
struct CBaseInline { virtual ~CBaseInline() {} };
template <int kTag> class __declspec(novtable) CCls_bd83d0 : public CBaseInline { public: uint64_t unk08; CMemberDtor m_M; uint8_t unk11; uint16_t unk12; uint32_t unk14; uint64_t unk18; virtual ~CCls_bd83d0() {} };
template class CCls_bd83d0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_bd83d0<0>) == 32, "CCls_bd83d0 size");
static_assert(offsetof(CCls_bd83d0<0>, m_M) == 16, "CCls_bd83d0::m_M");
