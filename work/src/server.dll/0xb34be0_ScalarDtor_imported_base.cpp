// src: RTTI ?$CStackAnnotation@PEAVCEntityInstance@@PEAV1@PEAUEntityIOOu scalar deleting destructor (calls imported tier0 ~IStack_Annotation) (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
class __declspec(dllimport) IStack_Annotation { public: virtual ~IStack_Annotation(); };
template <int kTag>
class __declspec(novtable) CCls_b34be0 : public IStack_Annotation { // server.dll 0xb34be0
public:
    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50;
    virtual ~CCls_b34be0() {}
};
template class CCls_b34be0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_b34be0<0>) == 88, "CCls_b34be0 size");
