// src: FUN_0782d0; RTTI CPanoramaWorldPanel_CPanoramaProceduralLayer vtable slot 0
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CPanoramaWorldPanel_CPanoramaProceduralLayer;
class CObjAt8;
class CPanoramaWorldPanel_CPanoramaProceduralLayer {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    unsigned long long unk0;  // vtable pointer slot; not in schema
    CObjAt8* unk_8;  // +0x8; name unknown
    void VFunc_0(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CPanoramaWorldPanel_CPanoramaProceduralLayer, unk_8) == 0x8, "CPanoramaWorldPanel_CPanoramaProceduralLayer::unk_8 offset");
class CObjAt8 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0(void*, void*, void*);
    virtual void VFunc_1(void*, void*, void*);
};
void CPanoramaWorldPanel_CPanoramaProceduralLayer::VFunc_0(void* arg1, void* arg2, void* arg3) {
    if (this->unk_8 != 0) {
        this->unk_8->VFunc_1(arg1, arg2, arg3);
        this->unk_8->VFunc_0(arg1, arg2, arg3);
        return;
    }
}
