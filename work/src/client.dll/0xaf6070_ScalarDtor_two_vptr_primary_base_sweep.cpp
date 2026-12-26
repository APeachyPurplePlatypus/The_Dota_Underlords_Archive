// src: RTTI vtable scalar deleting destructor, two vtable pointers + out-of-line primary base destructor (generated sweep)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
template <int N> struct CPrimaryBase { virtual ~CPrimaryBase(); char m_Pad[N - 8]; };
struct CSecondaryBase { virtual void f() = 0; };
template <int kTag>
class CCls_af6070 : public CPrimaryBase<32>, public CSecondaryBase { // client.dll 0xaf6070
public:
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0;
    virtual ~CCls_af6070() {}
    virtual void f() {}
};
template class CCls_af6070<0>;
template <int kTag>
class CCls_af60c0 : public CPrimaryBase<32>, public CSecondaryBase { // client.dll 0xaf60c0
public:
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0;
    virtual ~CCls_af60c0() {}
    virtual void f() {}
};
template class CCls_af60c0<0>;
template <int kTag>
class CCls_b7c590 : public CPrimaryBase<32>, public CSecondaryBase { // client.dll 0xb7c590
public:
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0;
    virtual ~CCls_b7c590() {}
    virtual void f() {}
};
template class CCls_b7c590<0>;
template <int kTag>
class CCls_b7c5e0 : public CPrimaryBase<32>, public CSecondaryBase { // client.dll 0xb7c5e0
public:
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0;
    virtual ~CCls_b7c5e0() {}
    virtual void f() {}
};
template class CCls_b7c5e0<0>;
template <int kTag>
class CCls_baaf60 : public CPrimaryBase<32>, public CSecondaryBase { // client.dll 0xbaaf60
public:
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0;
    virtual ~CCls_baaf60() {}
    virtual void f() {}
};
template class CCls_baaf60<0>;
template <int kTag>
class CCls_baaf10 : public CPrimaryBase<32>, public CSecondaryBase { // client.dll 0xbaaf10
public:
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    virtual ~CCls_baaf10() {}
    virtual void f() {}
};
template class CCls_baaf10<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_af6070<0>) == 168, "CCls_af6070 size");
static_assert(sizeof(CCls_af60c0<0>) == 168, "CCls_af60c0 size");
static_assert(sizeof(CCls_b7c590<0>) == 168, "CCls_b7c590 size");
static_assert(sizeof(CCls_b7c5e0<0>) == 168, "CCls_b7c5e0 size");
static_assert(sizeof(CCls_baaf60<0>) == 168, "CCls_baaf60 size");
static_assert(sizeof(CCls_baaf10<0>) == 144, "CCls_baaf10 size");
