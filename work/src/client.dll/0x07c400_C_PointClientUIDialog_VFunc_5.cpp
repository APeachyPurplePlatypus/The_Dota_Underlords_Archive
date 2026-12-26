// src: FUN_07c400; RTTI C_PointClientUIDialog vtable slot 5
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class C_PointClientUIDialog {
public:
    void VFunc_5(void* arg1, void* arg2);
};

extern void FUN_a68790(void*, void*, void*);
extern void FUN_2609c0(void*, void*, int, int);
void C_PointClientUIDialog::VFunc_5(void* arg1, void* arg2) {
    FUN_a68790(this, arg1, arg2);
    FUN_2609c0(this, arg1, 0, 0);
}
