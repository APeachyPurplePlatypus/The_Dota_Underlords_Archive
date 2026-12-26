// src: RTTI vtable scalar deleting destructor, two vptrs, out-of-line member destructor between the vptr stores and the out-of-line primary base destructor (generated sweep, w30_sdd)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
template <int N> struct CPrimaryBase { virtual ~CPrimaryBase(); char m_Pad[N - 8]; };
struct ISecondary { virtual void f() = 0; };
struct CMemberDtor { ~CMemberDtor(); };
template <int kTag>
class CCls_1fc990 : public CPrimaryBase<56>, public ISecondary { // client.dll 0x1fc990
public:
    CMemberDtor m_M0;
    uint8_t unk41; uint16_t unk42; uint32_t unk44; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60;
    virtual ~CCls_1fc990() {}
    virtual void f() {}
};
template class CCls_1fc990<0>;
template <int kTag>
class CCls_1fd1e0 : public CPrimaryBase<32>, public ISecondary { // client.dll 0x1fd1e0
public:
    CMemberDtor m_M0;
    uint8_t unk29; uint16_t unk2a; uint32_t unk2c; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50;
    virtual ~CCls_1fd1e0() {}
    virtual void f() {}
};
template class CCls_1fd1e0<0>;
template <int kTag>
class CCls_1fd9b0 : public CPrimaryBase<72>, public ISecondary { // client.dll 0x1fd9b0
public:
    CMemberDtor m_M0;
    uint8_t unk51; uint16_t unk52; uint32_t unk54; uint64_t unk58; uint64_t unk60; uint64_t unk68;
    virtual ~CCls_1fd9b0() {}
    virtual void f() {}
};
template class CCls_1fd9b0<0>;
template <int kTag>
class CCls_20cf60 : public CPrimaryBase<32>, public ISecondary { // client.dll 0x20cf60
public:
    uint64_t unk28; uint64_t unk30; uint64_t unk38;
    CMemberDtor m_M0;
    uint8_t unk41; uint16_t unk42; uint32_t unk44; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70;
    virtual ~CCls_20cf60() {}
    virtual void f() {}
};
template class CCls_20cf60<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_1fc990<0>) == 104, "CCls_1fc990 size");
static_assert(offsetof(CCls_1fc990<0>, m_M0) == 64, "CCls_1fc990::m_M0");
static_assert(sizeof(CCls_1fd1e0<0>) == 88, "CCls_1fd1e0 size");
static_assert(offsetof(CCls_1fd1e0<0>, m_M0) == 40, "CCls_1fd1e0::m_M0");
static_assert(sizeof(CCls_1fd9b0<0>) == 112, "CCls_1fd9b0 size");
static_assert(offsetof(CCls_1fd9b0<0>, m_M0) == 80, "CCls_1fd9b0::m_M0");
static_assert(sizeof(CCls_20cf60<0>) == 120, "CCls_20cf60 size");
static_assert(offsetof(CCls_20cf60<0>, m_M0) == 64, "CCls_20cf60::m_M0");
