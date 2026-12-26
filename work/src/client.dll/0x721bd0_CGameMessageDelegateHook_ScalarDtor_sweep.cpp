// src: RTTI CGameMessageDelegateHook<T> (generated sweep: scalar deleting destructor, unregister(this) + member destructor, client.dll 0x721bd0 family)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CDelegateList { ~CDelegateList(); };
template <typename T>
class CGameMessageDelegateHook {
public:
    virtual ~CGameMessageDelegateHook() {
        Unregister(this);
    }
    void Unregister(CGameMessageDelegateHook* pHook);
    CDelegateList m_Delegates;
    uint8_t unk09; uint16_t unk0a; uint32_t unk0c; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint8_t unk50;
};
struct M0 {}; struct M1 {};
template class CGameMessageDelegateHook<M0>;
template class CGameMessageDelegateHook<M1>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CGameMessageDelegateHook<struct M0>) == 88, "CGameMessageDelegateHook size");
static_assert(offsetof(CGameMessageDelegateHook<struct M0>, m_Delegates) == 8, "CGameMessageDelegateHook::m_Delegates");
