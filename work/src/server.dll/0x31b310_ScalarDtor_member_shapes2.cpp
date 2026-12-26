// src: RTTI ?$CProtoBufSharedObject@VCSODACServerStaticLobby@@ scalar deleting destructor, shape K5 (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CMemberDtor { char m_b; ~CMemberDtor(); };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
template <int kTag> class CCls_31b310 : public CBaseIn { public:  CMemberDtor m_M; uint8_t unk09; uint16_t unk0a; uint32_t unk0c; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; virtual ~CCls_31b310() {} };
template class CCls_31b310<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_31b310<0>) == 152, "CCls_31b310 size");
static_assert(offsetof(CCls_31b310<0>, m_M) == 8, "CCls_31b310::m_M");
