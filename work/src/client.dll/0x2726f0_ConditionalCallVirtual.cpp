// src: FUN_2726f0; owning class unknown (inventory tag CEnvCubemapFogSystem)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CTargetObj1;
class CTargetObj1 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void* VFunc_1(CTargetObj1*, void*, void*);
};
extern char g_Global_ad62b10;
extern "C" __declspec(dllimport) void V_stricmp_fast(void*, void*);
void ConditionalCallVirtual(void* arg0, CTargetObj1* arg1, void* arg2, void* arg3) {
    void* rv0 = arg1->VFunc_1(arg1, arg2, arg3);
    if (rv0 == &g_Global_ad62b10) {
        return;
    }
    V_stricmp_fast(rv0, &g_Global_ad62b10);
}
