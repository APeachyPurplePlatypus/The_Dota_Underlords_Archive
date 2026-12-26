#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPanelBase { virtual ~CPanelBase(); };
struct CMemberDtor { ~CMemberDtor(); };
struct CMemberRelease { void* m_p; void Release(); ~CMemberRelease() { if (m_p) Release(); } };
struct CPtrHolder { };
template <int kTag>
class __declspec(novtable) CCls_93bff0 : public CPanelBase { // client.dll 0x93bff0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    CMemberRelease m_M1;
    CMemberRelease m_M2;
    CMemberDtor m_M3;
    uint8_t unk39; uint16_t unk3a; uint32_t unk3c; uint64_t unk40; uint64_t unk48;
    virtual ~CCls_93bff0() {  }
};
template class CCls_93bff0<0>;
template <int kTag>
class __declspec(novtable) CCls_93fb20 : public CPanelBase { // client.dll 0x93fb20
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    CMemberRelease m_M1;
    CMemberRelease m_M2;
    CMemberDtor m_M3;
    uint8_t unk71; uint16_t unk72; uint32_t unk74; uint64_t unk78; uint64_t unk80;
    virtual ~CCls_93fb20() {  }
};
template class CCls_93fb20<0>;
template <int kTag>
class __declspec(novtable) CCls_945b00 : public CPanelBase { // client.dll 0x945b00
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    CMemberRelease m_M1;
    CMemberRelease m_M2;
    CMemberDtor m_M3;
    uint8_t unk39; uint16_t unk3a; uint32_t unk3c; uint64_t unk40; uint64_t unk48; uint64_t unk50;
    virtual ~CCls_945b00() {  }
};
template class CCls_945b00<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_93bff0<0>) == 80, "CCls_93bff0 size");
static_assert(offsetof(CCls_93bff0<0>, m_M1) == 40, "CCls_93bff0::m_M1");
static_assert(offsetof(CCls_93bff0<0>, m_M2) == 48, "CCls_93bff0::m_M2");
static_assert(offsetof(CCls_93bff0<0>, m_M3) == 56, "CCls_93bff0::m_M3");
static_assert(sizeof(CCls_93fb20<0>) == 136, "CCls_93fb20 size");
static_assert(offsetof(CCls_93fb20<0>, m_M1) == 96, "CCls_93fb20::m_M1");
static_assert(offsetof(CCls_93fb20<0>, m_M2) == 104, "CCls_93fb20::m_M2");
static_assert(offsetof(CCls_93fb20<0>, m_M3) == 112, "CCls_93fb20::m_M3");
static_assert(sizeof(CCls_945b00<0>) == 88, "CCls_945b00 size");
static_assert(offsetof(CCls_945b00<0>, m_M1) == 40, "CCls_945b00::m_M1");
static_assert(offsetof(CCls_945b00<0>, m_M2) == 48, "CCls_945b00::m_M2");
static_assert(offsetof(CCls_945b00<0>, m_M3) == 56, "CCls_945b00::m_M3");
