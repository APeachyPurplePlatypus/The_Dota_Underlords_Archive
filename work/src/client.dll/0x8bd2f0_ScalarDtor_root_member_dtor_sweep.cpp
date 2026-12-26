// src: RTTI vtable scalar deleting destructor, root polymorphic class with one out-of-line member destructor at +8 (generated sweep, w30_sdd)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CMemberDtor { ~CMemberDtor(); };
class CBaseTempEntity { // client.dll 0x8bd2f0
public:
    CMemberDtor m_M0;
    uint8_t unk09; uint16_t unk0a; uint32_t unk0c; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40;
    virtual ~CBaseTempEntity() {}
};
template <int kTag>
class CCls_930c70 { // client.dll 0x930c70
public:
    CMemberDtor m_M0;
    uint8_t unk09; uint16_t unk0a; uint32_t unk0c; uint64_t unk10; uint64_t unk18;
    virtual ~CCls_930c70() {}
};
template class CCls_930c70<0>;
template <int kTag>
class CCls_997560 { // client.dll 0x997560
public:
    CMemberDtor m_M0;
    uint8_t unk09; uint16_t unk0a; uint32_t unk0c; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    virtual ~CCls_997560() {}
};
template class CCls_997560<0>;
template <int kTag>
class CCls_9975b0 { // client.dll 0x9975b0
public:
    CMemberDtor m_M0;
    uint8_t unk09; uint16_t unk0a; uint32_t unk0c; uint64_t unk10;
    virtual ~CCls_9975b0() {}
};
template class CCls_9975b0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CBaseTempEntity) == 72, "CBaseTempEntity size");
static_assert(offsetof(CBaseTempEntity, m_M0) == 8, "CBaseTempEntity::m_M0");
static_assert(sizeof(CCls_930c70<0>) == 32, "CCls_930c70 size");
static_assert(offsetof(CCls_930c70<0>, m_M0) == 8, "CCls_930c70::m_M0");
static_assert(sizeof(CCls_997560<0>) == 40, "CCls_997560 size");
static_assert(offsetof(CCls_997560<0>, m_M0) == 8, "CCls_997560::m_M0");
static_assert(sizeof(CCls_9975b0<0>) == 24, "CCls_9975b0 size");
static_assert(offsetof(CCls_9975b0<0>, m_M0) == 8, "CCls_9975b0::m_M0");
