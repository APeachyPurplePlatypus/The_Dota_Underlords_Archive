// src: FUN_870cf0; RTTI CItemGeneric vtable slot 9
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CItemGeneric {
public:
    void VFunc_9(int arg1);
};

extern void FUN_871ed0(void*);
extern void FUN_6f2ea0(void*, int);
void CItemGeneric::VFunc_9(int arg1) {
    FUN_871ed0(this);
    FUN_6f2ea0(this, arg1);
}
