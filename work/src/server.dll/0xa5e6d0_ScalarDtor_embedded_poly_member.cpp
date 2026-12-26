// src: RTTI scalar deleting destructor, embedded polymorphic member plus base-owned member (w38_sdd2 gen11)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CSubBase { virtual ~CSubBase(); };
struct CSub : public CSubBase { virtual ~CSub() {} };
struct CMemberDtor { char m_b; ~CMemberDtor(); };
struct CBaseTempEntity { virtual ~CBaseTempEntity() {}  CMemberDtor m_A; uint8_t unk09; uint16_t unk0a; uint32_t unk0c; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; };
template <int kTag> class __declspec(novtable) CCls_a5e6d0 : public CBaseTempEntity { public: CSub m_S; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; virtual ~CCls_a5e6d0() {} };
template class CCls_a5e6d0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CBaseTempEntity) == 72, "CBaseTempEntity size");
static_assert(offsetof(CBaseTempEntity, m_A) == 8, "CBaseTempEntity::m_A");
static_assert(sizeof(CCls_a5e6d0<0>) == 160, "CCls_a5e6d0 size");
static_assert(offsetof(CCls_a5e6d0<0>, m_S) == 72, "CCls_a5e6d0::m_S");
