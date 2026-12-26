// src: FUN_07bd10; RTTI CPanoramaUISettings vtable slot 4
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CPanoramaUISettings {
public:
    void VFunc_4(void* arg1, void* arg2, void* arg3);
};

extern char g_unk_ad08df0;
extern void* FUN_bf6550(void*, void*, void*, void*);
extern void* FUN_bf6490(void*, void*);
void CPanoramaUISettings::VFunc_4(void* arg1, void* arg2, void* arg3) {
    void* rv0 = FUN_bf6550(arg3, &g_unk_ad08df0, arg2, arg3);
    void* rv1 = FUN_bf6490(arg2, rv0);
    FUN_bf6490(arg1, rv1);
}
