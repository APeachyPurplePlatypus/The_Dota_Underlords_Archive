// src: FUN_890690; RTTI CScreenSpaceEffectManager vtable slot 6
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CScreenSpaceEffectManager;
class CScreenSpaceEffectManager {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void* VFunc_2(void*, void*, void*);
    virtual void VFunc_3();
    virtual void VFunc_4();
    virtual void* VFunc_5(void*);
    void* VFunc_6(void* arg1, void* arg2, void* arg3);
};
void* CScreenSpaceEffectManager::VFunc_6(void* arg1, void* arg2, void* arg3) {
    void* rv0 = this->VFunc_2(arg1, arg2, arg3);
    if (rv0 != 0) {
        return this->VFunc_5(rv0);
    }
    return rv0;
}
