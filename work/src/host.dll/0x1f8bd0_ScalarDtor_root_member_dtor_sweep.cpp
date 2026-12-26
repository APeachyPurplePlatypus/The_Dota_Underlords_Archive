// src: RTTI vtable scalar deleting destructor, root polymorphic class with one out-of-line member destructor at +8 (generated sweep, w30_sdd)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CMemberDtor { ~CMemberDtor(); };
template <int kTag>
class CCls_1f8bd0 { // host.dll 0x1f8bd0
public:
    CMemberDtor m_M0;
    uint8_t unk09; uint16_t unk0a; uint32_t unk0c; uint64_t unk10;
    virtual ~CCls_1f8bd0() {}
};
template class CCls_1f8bd0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_1f8bd0<0>) == 24, "CCls_1f8bd0 size");
static_assert(offsetof(CCls_1f8bd0<0>, m_M0) == 8, "CCls_1f8bd0::m_M0");
