// Atexit destructor (.text$yd) of the int-keyed CUtlMap of the sound emitter system (server.dll:0x11fa590). The map is purged
// by CSoundEmitterSystem vtable slot 3 (server.dll:0x952120, body as in 0x952120_CSoundEmitterSystem_VFunc_3.cpp), so
// CUtlRBTree::Purge has two callers in the unit and stays out of line in the destructor.
// Recipe: tier1 container, 14.29.30148 valve /Ob3 /fp:fast.
#include "../../include/source2/tier1/utlmap.h"

class CSoundEmitterSystem {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    void VFunc_3(void* arg1);
};

class CTargetObj1;
class CTargetObj2;
class CTargetObj1 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual void VFunc_4();
    virtual void VFunc_5();
    virtual void VFunc_6();
    virtual void VFunc_7();
    virtual void VFunc_8();
    virtual void VFunc_9();
    virtual void VFunc_10();
    virtual void VFunc_11();
    virtual void VFunc_12();
    virtual void VFunc_13();
    virtual void VFunc_14();
    virtual void VFunc_15();
    virtual void VFunc_16();
    virtual void* VFunc_17(void*);
};
class CTargetObj2 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual void VFunc_4();
    virtual void VFunc_5();
    virtual void VFunc_6();
    virtual void VFunc_7();
    virtual void VFunc_8();
    virtual void VFunc_9();
    virtual void VFunc_10();
    virtual void VFunc_11();
    virtual void VFunc_12();
    virtual void VFunc_13();
    virtual void VFunc_14();
    virtual void VFunc_15();
    virtual void VFunc_16();
    virtual void VFunc_17();
    virtual void VFunc_18();
    virtual void VFunc_19(void*);
};
extern CTargetObj1* g_Global_1254548;
extern CTargetObj2* g_Global_1253d78;

static CUtlMap<int, int, unsigned short> s_mapSoundEmitterEntries; // src: server.dll:0x11fa590, destructor 0xc45490 (name guess)

void CSoundEmitterSystem::VFunc_3(void* arg1) {
    g_Global_1253d78->VFunc_19(g_Global_1254548->VFunc_17(arg1));
    s_mapSoundEmitterEntries.Purge();
}
