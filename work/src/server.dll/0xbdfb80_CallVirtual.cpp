// src: FUN_bdfb80; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class CTargetObj1 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1(void*);
};
extern "C" __declspec(dllimport) CTargetObj1* KeyValuesSystem(void*, void*);
void CallVirtual(void* arg0, void* arg1) {
    KeyValuesSystem(arg0, arg1)->VFunc_1(arg0);
}
